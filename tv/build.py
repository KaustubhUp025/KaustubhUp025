#!/usr/bin/env python3
"""Builds the project TV for the profile README.

Reads tv/channels.json and writes:
  assets/tv/onair-{light,dark}.svg   the TV that flips through every channel (profile)
  assets/tv/ch{N}-{light,dark}.svg   the TV tuned to one channel (channel pages)
  assets/tv/btn-*.svg                remote buttons
  tv/{N}.md                          one page per channel, with prev/next buttons

Everything is SVG with CSS keyframes (no JS), so GitHub renders and animates it in <img>.
Run: python3 tv/build.py
"""
import html
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "assets" / "tv"
REPO = "https://github.com/KaustubhUp025/KaustubhUp025"
RAW = "https://raw.githubusercontent.com/KaustubhUp025/KaustubhUp025/main/assets/tv"

W, H = 900, 600
SX, SY, SW, SH = 88, 126, 568, 378      # screen, in TV coordinates
SLOT = 5.5                              # seconds per channel when auto-flipping
SANS = "ui-sans-serif,-apple-system,'Segoe UI',Helvetica,Arial,sans-serif"
MONO = "ui-monospace,SFMono-Regular,Menlo,Consolas,monospace"

THEMES = {
    # Retro cream set for light mode, charcoal set for dark mode. The screen is dark in both.
    "light": dict(body1="#efe9dc", body2="#d9d1c0", edge="#b9b09c", bezel="#2b2b2b", panel="#e4dccb",
                  slot="#a89f8b", knob1="#f7f3ea", knob2="#c9c0ac", tick="#5c5546", text="#5c5546",
                  shadow="#000", shadow_op=".18", btn="#f6f8fa", btn_edge="#d0d7de", btn_text="#1f2328"),
    "dark": dict(body1="#2a2f37", body2="#171a1f", edge="#3d444d", bezel="#050608", panel="#1f242b",
                 slot="#0d1014", knob1="#4a525d", knob2="#22272e", tick="#c9d1d9", text="#9198a1",
                 shadow="#000", shadow_op=".55", btn="#21262d", btn_edge="#3d444d", btn_text="#e6edf3"),
}
esc = html.escape


# ---------------------------------------------------------------- per-project art
# Each returns (css, svg) drawn in a 215x170 box; class names are prefixed per channel.

def art_steps(p, a):
    stones = [(18, 150), (62, 128), (102, 100), (140, 70), (176, 44)]
    css = (f"@keyframes {p}s{{0%,8%{{fill-opacity:.15;transform:scale(.8)}}20%,70%{{fill-opacity:1;transform:scale(1)}}"
           f"90%,100%{{fill-opacity:.15;transform:scale(.8)}}}}"
           f".{p}s{{animation:{p}s 4s ease-in-out infinite;transform-box:fill-box;transform-origin:center}}"
           f"@keyframes {p}t{{0%,60%{{transform:scale(.7) rotate(0)}}80%{{transform:scale(1.15) rotate(20deg)}}100%{{transform:scale(.7) rotate(0)}}}}"
           f".{p}t{{animation:{p}t 4s ease-in-out infinite;transform-box:fill-box;transform-origin:center}}")
    d = "M18 150 C 60 140, 70 110, 102 100 S 150 60, 200 20"
    s = f'<path d="{d}" fill="none" stroke="{a}" stroke-opacity=".25" stroke-width="2" stroke-dasharray="4 6"/>'
    for k, (x, y) in enumerate(stones):
        s += (f'<ellipse class="{p}s" style="animation-delay:{k*0.45:.2f}s" cx="{x}" cy="{y}" rx="13" ry="8" '
              f'fill="{a}"/>')
    star = "M0,-14 L4,-4 L14,-4 L6,3 L9,13 L0,7 L-9,13 L-6,3 L-14,-4 L-4,-4 Z"
    s += f'<g transform="translate(200 20)"><path class="{p}t" d="{star}" fill="#ffd866"/></g>'
    s += (f'<g transform="translate(8 18)"><rect width="104" height="40" rx="12" fill="#ffffff" fill-opacity=".08" '
          f'stroke="{a}" stroke-opacity=".5"/><path d="M24 40 l-6 12 l16 -12" fill="#ffffff" fill-opacity=".08"/>'
          f'<text x="52" y="26" text-anchor="middle" font-family="{SANS}" font-size="15" fill="#e6edf3">your words</text></g>')
    return css, s


def art_voice(p, a):
    css = (f"@keyframes {p}w{{0%,100%{{transform:scaleY(.25)}}50%{{transform:scaleY(1)}}}}"
           f".{p}w{{animation:{p}w 1.1s ease-in-out infinite;transform-box:fill-box;transform-origin:center}}"
           f"@keyframes {p}m{{0%,100%{{r:22;opacity:.5}}50%{{r:30;opacity:0}}}}"
           f".{p}m{{animation:{p}m 1.6s ease-out infinite}}")
    s = (f'<circle class="{p}m" cx="26" cy="46" r="22" fill="none" stroke="{a}" stroke-width="2"/>'
         f'<circle cx="26" cy="46" r="20" fill="{a}"/>'
         f'<rect x="20" y="33" width="12" height="18" rx="6" fill="#1a1205"/>'
         f'<path d="M15 47 a11 11 0 0 0 22 0 M26 58 v5" fill="none" stroke="#1a1205" stroke-width="2.5" stroke-linecap="round"/>')
    for k in range(14):
        h = [18, 30, 44, 26, 52, 38, 22, 46, 34, 56, 28, 40, 20, 32][k]
        s += (f'<rect class="{p}w" style="animation-delay:{(k*0.13)%1.1:.2f}s" x="{62+k*10}" y="{46-h/2}" width="6" '
              f'height="{h}" rx="3" fill="{a}"/>')
    s += (f'<g transform="translate(14 96)"><rect width="196" height="66" rx="10" fill="#ffffff" fill-opacity=".07" '
          f'stroke="#ffffff" stroke-opacity=".15"/>'
          f'<text x="14" y="26" font-family="{MONO}" font-size="15" font-weight="700" fill="{a}">E6 · Voltas AC</text>'
          f'<text x="14" y="50" font-family="{SANS}" font-size="14" fill="#7ee787">✓ MCB off: photo verified</text></g>')
    return css, s


def art_diff(p, a):
    css = (f"@keyframes {p}scan{{0%{{transform:translateY(0)}}100%{{transform:translateY(126px)}}}}"
           f".{p}scan{{animation:{p}scan 3s linear infinite}}"
           f"@keyframes {p}flag{{0%,40%{{opacity:.35}}55%,100%{{opacity:1}}}}"
           f".{p}flag{{animation:{p}flag 3s linear infinite}}")
    s = '<rect x="0" y="10" width="215" height="150" rx="10" fill="#ffffff" fill-opacity=".05" stroke="#ffffff" stroke-opacity=".14"/>'
    widths = [120, 150, 96, 170, 132, 84, 110]
    for k, w in enumerate(widths):
        y = 28 + k * 18
        if k == 3:
            s += (f'<g class="{p}flag"><rect x="6" y="{y-8}" width="203" height="16" rx="3" fill="#f85149" fill-opacity=".22"/>'
                  f'<circle cx="196" cy="{y}" r="7" fill="#f85149"/><text x="196" y="{y+4}" text-anchor="middle" '
                  f'font-family="{SANS}" font-size="11" font-weight="800" fill="#fff">!</text></g>')
        col = "#3fb950" if k == 5 else "#ffffff"
        s += f'<rect x="{30}" y="{y-3}" width="{w-30}" height="6" rx="3" fill="{col}" fill-opacity="{".7" if k == 5 else ".28"}"/>'
        s += f'<text x="14" y="{y+4}" font-family="{MONO}" font-size="10" fill="#ffffff" fill-opacity=".35">{k+1}</text>'
    s += f'<rect class="{p}scan" x="6" y="18" width="203" height="3" rx="1.5" fill="{a}" fill-opacity=".8"/>'
    s += (f'<g transform="translate(150 -6)" fill="none" stroke="{a}" stroke-width="2">'
          f'<circle cx="14" cy="14" r="9"/><circle cx="26" cy="14" r="9"/><circle cx="20" cy="24" r="9"/></g>')
    return css, s


def art_kernels(p, a):
    n, cols, size, gap = 57, 10, 15, 5
    dur = 5.0
    css = (f"@keyframes {p}k{{0%,4%{{fill:#ffffff;fill-opacity:.1}}9%{{fill:#ffffff;fill-opacity:1}}"
           f"16%,88%{{fill:{a};fill-opacity:.9}}96%,100%{{fill:#ffffff;fill-opacity:.1}}}}"
           f".{p}k{{animation:{p}k {dur}s ease-out infinite;fill:#ffffff;fill-opacity:.1}}")
    s = ""
    for k in range(n):
        x, y = (k % cols) * (size + gap), (k // cols) * (size + gap)
        s += (f'<rect class="{p}k" style="animation-delay:{k*0.03:.2f}s" x="{x+6}" y="{y+8}" width="{size}" height="{size}" rx="3"/>')
    s += (f'<text x="6" y="146" font-family="{MONO}" font-size="14" fill="#e6edf3">57/57 layers on Triton</text>')

    return css, s


def art_search(p, a):
    css = (f"@keyframes {p}l{{0%,100%{{transform:translate(0px,0px)}}33%{{transform:translate(0px,38px)}}"
           f"66%{{transform:translate(0px,76px)}}}}.{p}l{{animation:{p}l 4.5s ease-in-out infinite}}"
           f"@keyframes {p}c{{0%,100%{{opacity:1}}50%{{opacity:0}}}}.{p}c{{animation:{p}c 1s steps(1) infinite}}")
    s = (f'<rect x="0" y="0" width="215" height="34" rx="17" fill="#ffffff" fill-opacity=".08" stroke="{a}" stroke-opacity=".6"/>'
         f'<text x="16" y="22" font-family="{MONO}" font-size="14" fill="#e6edf3">where do we retry?</text>'
         f'<rect class="{p}c" x="178" y="10" width="2" height="15" fill="{a}"/>')
    for k, (name, sim) in enumerate([("producer.py", .92), ("worker/retry.go", .81), ("client.ts", .64)]):
        y = 50 + k * 38
        s += (f'<rect x="0" y="{y}" width="215" height="30" rx="8" fill="#ffffff" fill-opacity=".05"/>'
              f'<text x="12" y="{y+20}" font-family="{MONO}" font-size="13" fill="#e6edf3">{name}</text>'
              f'<rect x="150" y="{y+12}" width="54" height="6" rx="3" fill="#ffffff" fill-opacity=".12"/>'
              f'<rect x="150" y="{y+12}" width="{54*sim:.0f}" height="6" rx="3" fill="{a}"/>')
    s += (f'<g class="{p}l"><circle cx="128" cy="65" r="17" fill="{a}" fill-opacity=".12" stroke="{a}" stroke-width="3"/>'
          f'<path d="M140 77 l12 12" stroke="{a}" stroke-width="5" stroke-linecap="round"/></g>')
    return css, s


def art_arm(p, a):
    css = (f"@keyframes {p}belt{{to{{stroke-dashoffset:-24}}}}.{p}belt{{animation:{p}belt .6s linear infinite}}"
           f"@keyframes {p}up{{0%,100%{{transform:rotate(-38deg)}}45%,55%{{transform:rotate(18deg)}}}}"
           f".{p}up{{animation:{p}up 3.2s ease-in-out infinite;transform-origin:150px 128px}}"
           f"@keyframes {p}fo{{0%,100%{{transform:rotate(70deg)}}45%,55%{{transform:rotate(20deg)}}}}"
           f".{p}fo{{animation:{p}fo 3.2s ease-in-out infinite;transform-origin:150px 64px}}"
           f"@keyframes {p}box{{0%{{transform:translateX(-30px)}}100%{{transform:translateX(130px)}}}}"
           f".{p}box{{animation:{p}box 3.2s linear infinite}}")
    s = (f'<line class="{p}belt" x1="0" y1="150" x2="120" y2="150" stroke="#ffffff" stroke-opacity=".35" '
         f'stroke-width="10" stroke-dasharray="12 12"/>'
         f'<rect x="0" y="144" width="120" height="12" rx="6" fill="none" stroke="#ffffff" stroke-opacity=".3"/>')
    for k, col in enumerate(["#f85149", "#7ee787", "#e3b341"]):
        s += (f'<rect class="{p}box" style="animation-delay:{-k*1.07:.2f}s" x="0" y="126" width="16" height="16" '
              f'rx="3" fill="{col}"/>')
    # arm: base, upper arm and forearm (forearm nested so it follows the upper arm)
    s += (f'<rect x="136" y="128" width="28" height="28" rx="6" fill="#30363d" stroke="{a}" stroke-opacity=".6"/>'
          f'<g class="{p}up"><rect x="144" y="64" width="12" height="66" rx="6" fill="{a}"/>'
          f'<circle cx="150" cy="128" r="9" fill="#e6edf3"/>'
          f'<g class="{p}fo"><rect x="144" y="64" width="12" height="54" rx="6" fill="{a}" fill-opacity=".85"/>'
          f'<circle cx="150" cy="64" r="7" fill="#e6edf3"/>'
          f'<path d="M142 116 v12 M158 116 v12" stroke="#e6edf3" stroke-width="3" stroke-linecap="round"/></g></g>')
    for k, (lbl, col) in enumerate([("FLAM", "#f85149"), ("CHEM", "#e3b341")]):
        x, y = 172, 18 + k * 52
        s += (f'<rect x="{x}" y="{y}" width="42" height="38" rx="5" fill="{col}" fill-opacity=".18" stroke="{col}"/>'
              f'<text x="{x+21}" y="{y+24}" text-anchor="middle" font-family="{MONO}" font-size="11" '
              f'font-weight="700" fill="{col}">{lbl}</text>')
    return css, s


ARTS = {"steps": art_steps, "voice": art_voice, "diff": art_diff, "kernels": art_kernels,
        "search": art_search, "arm": art_arm}


# ---------------------------------------------------------------- screen content

def chip_w(t):
    return int(len(t) * 8.4 + 24)


def channel(i, c):
    """Returns (css, svg) for channel i's screen content, in screen coordinates."""
    p = f"c{i}"
    a = c["accent"]
    css, art = ARTS[c["art"]](p, a)
    s = (f'<text x="24" y="38" font-family="{MONO}" font-size="18" font-weight="700" fill="#7cff9b" '
         f'filter="url(#osd)">CH {i+1:02d}</text>'
         f'<text x="544" y="38" text-anchor="end" font-family="{MONO}" font-size="15" fill="#9fb0c0">{esc(c["tag"])}</text>'
         f'<text x="24" y="92" font-family="{SANS}" font-size="38" font-weight="800" fill="#ffffff" '
         f'letter-spacing="-.5">{esc(c["name"])}</text>'
         f'<rect x="26" y="102" width="44" height="4" rx="2" fill="{a}"/>')
    for k, line in enumerate(c["pitch"]):
        s += f'<text x="24" y="{132+k*22}" font-family="{SANS}" font-size="17" fill="#c9d4df">{esc(line)}</text>'
    for k, (v, lbl) in enumerate(c["metrics"]):
        y = 204 + k * 50
        s += (f'<text x="24" y="{y}" font-family="{SANS}" font-size="23" font-weight="800" fill="{a}">{esc(v)}</text>'
              f'<text x="24" y="{y+21}" font-family="{SANS}" font-size="15" fill="#9fb0c0">{esc(lbl)}</text>')
    x = 24
    for t in c["stack"]:
        w = chip_w(t)
        s += (f'<rect x="{x}" y="336" width="{w}" height="28" rx="14" fill="{a}" fill-opacity=".12" stroke="{a}" '
              f'stroke-opacity=".55"/><text x="{x+w/2}" y="355" text-anchor="middle" font-family="{SANS}" '
              f'font-size="15" fill="#e6edf3">{esc(t)}</text>')
        x += w + 8
    s += f'<g transform="translate(330 178)">{art}</g>'
    return css, s


# ---------------------------------------------------------------- the set

def tv(theme, channels, tuned=None):
    """tuned=None: flip through all channels. tuned=i: stay on channel i."""
    t = THEMES[theme]
    n = len(channels)
    D = SLOT * n
    css = [f"text{{font-family:{SANS}}}",
           ".n{animation:jit .16s steps(1) infinite}",
           "@keyframes jit{0%{transform:translate(0,0)}25%{transform:translate(-37px,-21px)}"
           "50%{transform:translate(-11px,-43px)}75%{transform:translate(-29px,-7px)}}",
           ".sl{animation:roll 7s linear infinite}@keyframes roll{from{transform:translateY(-60px)}to{transform:translateY(440px)}}",
           "@media (prefers-reduced-motion:reduce){*{animation:none!important}}"]
    content = []
    for i, c in enumerate(channels):
        if tuned is not None and i != tuned:
            continue
        ccss, csvg = channel(i, c)
        css.append(ccss)
        if tuned is None:
            pct = lambda s: f"{100*s/D:.3f}%"
            a0, a1 = i * SLOT + 0.30, i * SLOT + 0.55
            b0, b1 = (i + 1) * SLOT - 0.08, (i + 1) * SLOT
            css.append(f"@keyframes v{i}{{0%{{opacity:0}}{pct(a0)}{{opacity:0}}{pct(a1)}{{opacity:1}}"
                       f"{pct(b0)}{{opacity:1}}{pct(b1)}{{opacity:0}}100%{{opacity:0}}}}"
                       f".v{i}{{animation:v{i} {D}s linear infinite;opacity:{1 if i == 0 else 0}}}")
            content.append((i, f'<g class="v{i}">{csvg}</g>'))
        else:
            content.append((i, f'<g class="v{i}">{csvg}</g>'))

    if tuned is None:
        frames = ["0%{opacity:.95}", f"{100*0.4/D:.3f}%{{opacity:0}}"]
        flash = ["0%{opacity:.35}", f"{100*0.12/D:.3f}%{{opacity:0}}"]
        for i in range(1, n):
            s0 = i * SLOT
            frames += [f"{100*(s0-0.02)/D:.3f}%{{opacity:0}}", f"{100*s0/D:.3f}%{{opacity:.95}}",
                       f"{100*(s0+0.32)/D:.3f}%{{opacity:.9}}", f"{100*(s0+0.55)/D:.3f}%{{opacity:0}}"]
            flash += [f"{100*(s0-0.01)/D:.3f}%{{opacity:0}}", f"{100*(s0+0.03)/D:.3f}%{{opacity:.45}}",
                      f"{100*(s0+0.15)/D:.3f}%{{opacity:0}}"]
        frames += [f"{100*(D-0.02)/D:.3f}%{{opacity:0}}", "100%{opacity:.95}"]
        flash.append("100%{opacity:.35}")
        css.append(f"@keyframes st{{{''.join(frames)}}}.st{{animation:st {D}s linear infinite}}")
        css.append(f"@keyframes fl{{{''.join(flash)}}}.fl{{animation:fl {D}s linear infinite}}")
    else:  # tune-in: one burst of static when the page opens
        css.append("@keyframes st{0%,35%{opacity:.95}100%{opacity:0}}.st{animation:st 1.1s ease-out forwards}")
        css.append("@keyframes fl{0%{opacity:.4}100%{opacity:0}}.fl{animation:fl .5s ease-out forwards}")

    # Channel number on the side panel display.
    led = ""
    for i, _ in content:
        led += (f'<text class="v{i}" x="766" y="182" text-anchor="middle" font-family="{MONO}" font-size="26" '
                f'font-weight="700" fill="#ff5a4e" filter="url(#ledglow)">CH {i+1:02d}</text>')

    o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" role="img" '
         f'aria-label="Retro TV showing my projects: {esc(", ".join(c["name"] for c in channels))}">']
    o.append(f"<style>{''.join(css)}</style>")
    o.append(f"""<defs>
<linearGradient id="body" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="{t['body1']}"/><stop offset="1" stop-color="{t['body2']}"/></linearGradient>
<radialGradient id="glass" cx=".5" cy=".45" r=".75"><stop offset="0" stop-color="#132131"/><stop offset=".7" stop-color="#070d15"/><stop offset="1" stop-color="#020407"/></radialGradient>
<radialGradient id="vig" cx=".5" cy=".5" r=".72"><stop offset=".62" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity=".75"/></radialGradient>
<linearGradient id="shine" x1="0" y1="0" x2="1" y2="1"><stop offset="0" stop-color="#fff" stop-opacity=".16"/><stop offset=".45" stop-color="#fff" stop-opacity="0"/></linearGradient>
<radialGradient id="knob" cx=".35" cy=".3" r=".8"><stop offset="0" stop-color="{t['knob1']}"/><stop offset="1" stop-color="{t['knob2']}"/></radialGradient>
<pattern id="scan" width="4" height="4" patternUnits="userSpaceOnUse"><rect width="4" height="2" fill="#000" fill-opacity=".28"/></pattern>
<clipPath id="scr"><rect x="{SX}" y="{SY}" width="{SW}" height="{SH}" rx="38"/></clipPath>
<filter id="noise" x="0" y="0" width="100%" height="100%"><feTurbulence type="fractalNoise" baseFrequency=".85" numOctaves="2" seed="7"/><feColorMatrix type="matrix" values="0 0 0 0 .85  0 0 0 0 .85  0 0 0 0 .9  1.6 1.6 1.6 0 -1.7"/></filter>
<filter id="bloom" x="-5%" y="-5%" width="110%" height="110%"><feGaussianBlur stdDeviation="2.2" result="b"/><feColorMatrix in="b" type="matrix" values="1 0 0 0 0  0 1 0 0 0  0 0 1 0 0  0 0 0 .55 0" result="g"/><feMerge><feMergeNode in="g"/><feMergeNode in="SourceGraphic"/></feMerge></filter>
<filter id="osd"><feGaussianBlur stdDeviation="1.5" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter>
<filter id="ledglow" x="-20%" y="-40%" width="140%" height="180%"><feGaussianBlur stdDeviation="2.5" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter>
<filter id="drop" x="-10%" y="-10%" width="120%" height="130%"><feDropShadow dx="0" dy="14" stdDeviation="14" flood-color="{t['shadow']}" flood-opacity="{t['shadow_op']}"/></filter>
</defs>""")
    # antenna
    o.append(f'<g stroke="{t["edge"]}" stroke-width="4" stroke-linecap="round"><line x1="330" y1="84" x2="250" y2="16"/>'
             f'<line x1="350" y1="84" x2="440" y2="22"/></g><circle cx="250" cy="16" r="6" fill="{t["tick"]}"/>'
             f'<circle cx="440" cy="22" r="6" fill="{t["tick"]}"/>'
             f'<ellipse cx="340" cy="84" rx="38" ry="12" fill="{t["body2"]}" stroke="{t["edge"]}"/>')
    # feet + body
    o.append(f'<path d="M120 548 h100 l-12 26 h-76 z M680 548 h100 l-12 26 h-76 z" fill="{t["body2"]}" stroke="{t["edge"]}"/>')
    o.append(f'<rect x="40" y="86" width="820" height="468" rx="42" fill="url(#body)" stroke="{t["edge"]}" '
             f'stroke-width="2" filter="url(#drop)"/>'
             f'<rect x="50" y="96" width="800" height="448" rx="34" fill="none" stroke="#fff" stroke-opacity=".12"/>')
    # bezel + screen
    o.append(f'<rect x="70" y="108" width="604" height="414" rx="50" fill="{t["bezel"]}"/>'
             f'<rect x="{SX}" y="{SY}" width="{SW}" height="{SH}" rx="38" fill="url(#glass)"/>')
    o.append(f'<g clip-path="url(#scr)"><g transform="translate({SX} {SY})" filter="url(#bloom)">'
             + "".join(s for _, s in content) + "</g>"
             f'<rect x="{SX}" y="{SY}" width="{SW}" height="{SH}" fill="url(#scan)"/>'
             f'<g class="sl"><rect x="{SX}" y="{SY}" width="{SW}" height="40" fill="#fff" fill-opacity=".035"/></g>'
             f'<g class="st"><g class="n"><rect x="{SX}" y="{SY}" width="{SW+60}" height="{SH+60}" filter="url(#noise)"/></g>'
             f'<rect x="{SX}" y="{SY+150}" width="{SW}" height="26" fill="#fff" fill-opacity=".18"/></g>'
             f'<rect class="fl" x="{SX}" y="{SY}" width="{SW}" height="{SH}" fill="#fff" opacity="0"/>'
             f'<rect x="{SX}" y="{SY}" width="{SW}" height="{SH}" fill="url(#vig)"/>'
             f'<path d="M{SX+20} {SY+30} q {SW*0.35} -40 {SW*0.62} -18 l -30 90 q -200 -10 -{SW*0.5} 40 z" fill="url(#shine)"/>'
             "</g>")
    o.append(f'<rect x="{SX}" y="{SY}" width="{SW}" height="{SH}" rx="38" fill="none" stroke="#000" stroke-opacity=".6" stroke-width="3"/>')
    # side panel
    o.append(f'<rect x="696" y="120" width="140" height="400" rx="18" fill="{t["panel"]}" stroke="{t["edge"]}"/>'
             f'<rect x="710" y="140" width="112" height="58" rx="8" fill="#1a0705" stroke="#000" stroke-opacity=".4"/>{led}')
    for cx, cy, r, ang in [(766, 262, 32, -40), (766, 344, 24, 25)]:
        o.append(f'<circle cx="{cx}" cy="{cy}" r="{r+6}" fill="#000" fill-opacity=".12"/>'
                 f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="url(#knob)" stroke="{t["edge"]}"/>'
                 f'<line x1="{cx}" y1="{cy}" x2="{cx}" y2="{cy-r+6}" stroke="{t["tick"]}" stroke-width="4" '
                 f'stroke-linecap="round" transform="rotate({ang} {cx} {cy})"/>')
    o.append(f'<text x="766" y="226" text-anchor="middle" font-family="{MONO}" font-size="11" fill="{t["text"]}" '
             f'letter-spacing="2">CHANNEL</text>')
    for k in range(6):
        o.append(f'<rect x="716" y="{392+k*14}" width="100" height="6" rx="3" fill="{t["slot"]}"/>')
    o.append(f'<circle cx="724" cy="496" r="5" fill="#ff3b30" filter="url(#ledglow)"/>'
             f'<text x="738" y="500" font-family="{MONO}" font-size="11" fill="{t["text"]}" letter-spacing="2">POWER</text>')
    o.append("</svg>")
    return "\n".join(o)


def button(label, theme):
    t = THEMES[theme]
    w = 132
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="44" viewBox="0 0 {w} 44">'
            f'<rect x="1" y="1" width="{w-2}" height="42" rx="21" fill="{t["btn"]}" stroke="{t["btn_edge"]}" stroke-width="1.5"/>'
            f'<text x="{w/2}" y="28" text-anchor="middle" font-family="{SANS}" font-size="16" font-weight="700" '
            f'fill="{t["btn_text"]}">{label}</text></svg>')


def pic(name, alt, width=None):
    w = f' width="{width}"' if width else ""
    return (f'<picture><source media="(prefers-color-scheme: dark)" srcset="{RAW}/{name}-dark.svg">'
            f'<img{w} alt="{esc(alt)}" src="{RAW}/{name}-light.svg"></picture>')


def remote(prev_n, next_n, channels, current=None):
    page = lambda n: f"{REPO}/blob/main/tv/{n}.md"
    row = (f'<a href="{page(prev_n)}">{pic("btn-prev", "Previous channel")}</a>&nbsp;&nbsp;'
           f'<a href="{page(next_n)}">{pic("btn-next", "Next channel")}</a>')
    chips = " &nbsp;·&nbsp; ".join(
        (f"<b>{k+1} {esc(c['name'])}</b>" if k == current else f'<a href="{page(k+1)}">{k+1} {esc(c["name"])}</a>')
        for k, c in enumerate(channels))
    return f'<p align="center">{row}</p>\n<p align="center">{chips}</p>'


def main():
    channels = json.loads((ROOT / "tv" / "channels.json").read_text())
    n = len(channels)
    OUT.mkdir(parents=True, exist_ok=True)
    for theme in THEMES:
        (OUT / f"onair-{theme}.svg").write_text(tv(theme, channels))
        for i in range(n):
            (OUT / f"ch{i+1}-{theme}.svg").write_text(tv(theme, channels, tuned=i))
        (OUT / f"btn-prev-{theme}.svg").write_text(button("◀  PREV", theme))
        (OUT / f"btn-next-{theme}.svg").write_text(button("NEXT  ▶", theme))
    for i, c in enumerate(channels):
        prev_n, next_n = (i - 1) % n + 1, (i + 1) % n + 1
        links = " &nbsp;·&nbsp; ".join(f'<a href="{u}"><b>{esc(k)}</b></a>' for k, u in c["links"].items())
        md = f"""<div align="center">

<a href="https://github.com/KaustubhUp025">← back to profile</a>

{pic(f"ch{i+1}", f"Channel {i+1}: {c['name']}", width="100%")}

{remote(prev_n, next_n, channels, current=i)}

### {esc(c['name'])}

{esc(' '.join(c['pitch']), quote=False)}

{links}

</div>
"""
        (ROOT / "tv" / f"{i+1}.md").write_text(md)
    # Snippet for the profile README.
    snippet = (f'<!-- TV:START -->\n<div align="center">\n\n'
               f'<a href="{REPO}/blob/main/tv/1.md">{pic("onair", "Retro TV flipping through my projects", width="100%")}</a>\n\n'
               f'{remote(n, 1, channels)}\n\n</div>\n<!-- TV:END -->')
    print(snippet)  # paste between the TV markers in README.md
    for f in sorted(OUT.glob("*.svg")):
        print(f"{f.stat().st_size:>8}  {f.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
