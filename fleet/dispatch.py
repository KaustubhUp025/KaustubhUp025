#!/usr/bin/env python3
"""Run by .github/workflows/fleet.yml: validates a visitor's dispatch, re-plans the fleet,
and rewrites the README block between the FLEET markers.

Untrusted input (the issue title and author) arrives only through environment variables,
is matched against a strict pattern, and is never passed to a shell.
"""
import json
import os
import re
import subprocess
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PLANNER = ROOT / "build" / "planner"
STATE = ROOT / "fleet" / "state.json"
README = ROOT / "README.md"
REPO = os.environ.get("GITHUB_REPOSITORY", "KaustubhUp025/KaustubhUp025")
RAW = f"https://raw.githubusercontent.com/{REPO}/main/assets"

TITLE_RE = re.compile(r"fleet\|goal\|([A-P](?:10|[1-9])|random)")
LOGIN_RE = re.compile(r"[A-Za-z0-9](?:[A-Za-z0-9-]{0,38})")
PER_USER_COOLDOWN_S = 10 * 60
MAX_PER_HOUR = 30


def output(**kv):
    with open(os.environ.get("GITHUB_OUTPUT", os.devnull), "a") as f:
        for k, v in kv.items():
            f.write(f"{k}={v}\n")


def reject(reason):
    Path("comment.md").write_text(f"🤖 Dispatch not accepted: {reason}\n")
    output(accepted="false")
    print("rejected:", reason)
    return 0


def main():
    event = os.environ.get("EVENT_NAME", "workflow_dispatch")
    state = json.loads(STATE.read_text()) if STATE.exists() else {"recent": []}
    now = int(time.time())
    user = None
    # Nightly re-plans keep the last visitor's goal so the map matches the caption.
    goal = state["recent"][0]["goal"] if state["recent"] else "random"

    if event == "issues":
        title = os.environ.get("ISSUE_TITLE", "").strip()
        user = os.environ.get("ISSUE_USER", "")
        m = TITLE_RE.fullmatch(title)
        if not m or not LOGIN_RE.fullmatch(user):
            return reject("the title must look like `fleet|goal|H4` (columns A–P, rows 1–10) or `fleet|goal|random`.")
        goal = m.group(1)
        recent = state["recent"]
        if any(r["user"] == user and now - r["at"] < PER_USER_COOLDOWN_S for r in recent):
            return reject("one dispatch per person every 10 minutes. Try again in a bit!")
        if sum(now - r["at"] < 3600 for r in recent) >= MAX_PER_HOUR:
            return reject("the fleet is busy right now. Please try again in an hour.")

    seed = int(os.environ.get("GITHUB_RUN_ID", now)) % 2_147_483_647
    stamp = datetime.now(timezone.utc).strftime("%Y-%m-%d")
    run = subprocess.run(
        [str(PLANNER), "--seed", str(seed), "--goal", goal, "--stamp", stamp,
         "--light", str(ROOT / "assets/fleet-light.svg"), "--dark", str(ROOT / "assets/fleet-dark.svg")],
        capture_output=True, text=True, check=True)
    stats = json.loads(run.stdout)

    if user:
        state["recent"] = ([{"user": user, "goal": stats["goal"], "at": now, "ms": stats["plan_ms"]}]
                           + state["recent"])[:20]
    STATE.write_text(json.dumps(state, indent=1) + "\n")

    last = state["recent"][0] if state["recent"] else None
    if last:
        others = []
        for r in state["recent"][1:]:
            if r["user"] != last["user"] and r["user"] not in others:
                others.append(r["user"])
        line = (f'Last dispatch: <a href="https://github.com/{last["user"]}">@{last["user"]}</a> sent a robot to '
                f'<b>{last["goal"]}</b>')
        if others:
            line += " · before that: " + ", ".join(f"@{u}" for u in others[:4])
    else:
        line = "No dispatches yet. Be the first!"
    block = f"""<!-- FLEET:START -->
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="{RAW}/fleet-dark.svg?v={seed}">
  <img width="100%" alt="Ten warehouse robots following collision-free routes planned by a C++ space-time A* planner" src="{RAW}/fleet-light.svg?v={seed}">
</picture>
<p align="center">{line}</p>
<!-- FLEET:END -->"""
    text = README.read_text()
    new = re.sub(r"<!-- FLEET:START -->.*?<!-- FLEET:END -->", lambda _: block, text, flags=re.S)
    README.write_text(new)

    Path("comment.md").write_text(
        f"🤖 Dispatched! Your robot (the orange one with the outline) is heading to **{stats['goal']}**"
        + (f" (the nearest aisle cell to {stats['requested']})" if stats["goal"] != stats["requested"] else "")
        + f".\n\n| robots | makespan | moves | waits | collisions | planning time |\n|---|---|---|---|---|---|\n"
        f"| {stats['robots']} | {stats['makespan']} steps | {stats['moves']} | {stats['waits']} | "
        f"{stats['collisions']} | {stats['plan_ms']} ms |\n\n"
        f"It's live on [the profile](https://github.com/{REPO.split('/')[0]}) in a minute or so "
        f"(GitHub caches images briefly). Planner source: [`fleet/planner.cpp`](https://github.com/{REPO}/blob/main/fleet/planner.cpp).\n")
    output(accepted="true", commit_msg=f"fleet: {'@' + user + ' → ' + stats['goal'] if user else 'nightly re-plan'}")
    print(json.dumps(stats))
    return 0


if __name__ == "__main__":
    sys.exit(main())
