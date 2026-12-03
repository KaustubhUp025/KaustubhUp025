<div align="center">

# Kaustubh Upadhyay

**C++ systems engineer, moving towards ML infrastructure, GPU kernels and robot autonomy.**

By day I write distributed, multithreaded C++ that coordinates fleets of warehouse robots.<br>Next: where systems meet ML. Serving models fast, writing the kernels underneath, planning for many robots at once.

<!-- FLEET:START -->
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/KaustubhUp025/KaustubhUp025/main/assets/fleet-dark.svg?v=1796282896">
  <img width="100%" alt="Ten warehouse robots following collision-free routes planned by a C++ space-time A* planner" src="https://raw.githubusercontent.com/KaustubhUp025/KaustubhUp025/main/assets/fleet-light.svg?v=1796282896">
</picture>
<p align="center">Last dispatch: <a href="https://github.com/KaustubhUp025">@KaustubhUp025</a> sent a robot to <b>M10</b></p>
<!-- FLEET:END -->

### 🕹️ Dispatch a robot

Pick a goal. My C++ planner routes your <b>orange</b> robot through the other nine, and they yield to each other.

<a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CA1&body=Just%20press%20%2A%2ACreate%2A%2A.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><b>A1</b></a> &nbsp;·&nbsp; <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CE7&body=Just%20press%20%2A%2ACreate%2A%2A.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><b>E7</b></a> &nbsp;·&nbsp; <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CH4&body=Just%20press%20%2A%2ACreate%2A%2A.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><b>H4</b></a> &nbsp;·&nbsp; <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CM10&body=Just%20press%20%2A%2ACreate%2A%2A.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><b>M10</b></a> &nbsp;·&nbsp; <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CP1&body=Just%20press%20%2A%2ACreate%2A%2A.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><b>P1</b></a> &nbsp;·&nbsp; <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7Crandom&body=Just%20press%20%2A%2ACreate%2A%2A.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><b>🎲 random</b></a>

Each click opens a pre-filled issue. A GitHub Action runs the <a href="https://github.com/KaustubhUp025/KaustubhUp025/blob/main/fleet/planner.cpp">planner</a>, redraws the map, and replies to you.

</div>

### Where I'm heading

```mermaid
flowchart LR
    now["<b>Now</b><br/>C++ robot fleets"]
    infer["<b>ML inference</b><br/>batching · KV cache"]
    gpu["<b>GPU kernels</b><br/>CUDA · Triton"]
    robo["<b>Autonomy</b><br/>multi-agent planning"]
    now --> infer
    now --> gpu
    now --> robo
```

<details>
<summary><b>Selected work</b></summary>
<br>

- **[GPUyantra](https://github.com/KaustubhUp025/gpuyantra)**: an agent that writes, verifies and hot-swaps Triton kernels into a live model server.
- **[Quorum](https://github.com/KaustubhUp025/quorum)**: an AI reviewer for distributed-coordination bugs; led to a [fix merged into containerd](https://github.com/containerd/nerdbox/pull/218).
- **[SemSorter](https://github.com/KaustubhUp025/SemSorter)**: a simulated sorting robot driven by a vision-language model and voice.
- **[Ustaad](https://github.com/KaustubhUp025/ustaad)**: a voice-first assistant that guides repair technicians in Hindi, Telugu and English.

</details>

<p align="center">
<a href="https://www.linkedin.com/in/kaustubh-upadhyay-b3674b217">LinkedIn</a> ·
<a href="https://github.com/KaustubhUp025?tab=repositories">All repositories</a>
</p>
