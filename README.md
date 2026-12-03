<div align="center">

# Kaustubh Upadhyay

**C++ systems engineer, moving towards ML infrastructure, GPU kernels and robot autonomy.**

<sub>By day I write distributed, multithreaded C++ that coordinates fleets of warehouse robots. Next, I want to work where systems meet ML: serving models fast, writing the kernels underneath, and planning for many robots at once.</sub>

<!-- FLEET:START -->
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/KaustubhUp025/KaustubhUp025/main/assets/fleet-dark.svg?v=1959227890">
  <img width="100%" alt="Six warehouse robots following collision-free routes planned by a C++ space-time A* planner" src="https://raw.githubusercontent.com/KaustubhUp025/KaustubhUp025/main/assets/fleet-light.svg?v=1959227890">
</picture>
<p align="center"><sub>Last dispatch: <a href="https://github.com/KaustubhUp025">@KaustubhUp025</a> sent a robot to <b>H4</b></sub></p>
<!-- FLEET:END -->

**Dispatch a robot.** Pick a goal and my C++ planner will route your <b>orange</b> robot through the fleet:<br>
<a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CA1&body=Just%20press%20%2A%2ACreate%2A%2A%20%28or%20%2A%2ASubmit%20new%20issue%2A%2A%29.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><code>A1</code></a> <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CE7&body=Just%20press%20%2A%2ACreate%2A%2A%20%28or%20%2A%2ASubmit%20new%20issue%2A%2A%29.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><code>E7</code></a> <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CH4&body=Just%20press%20%2A%2ACreate%2A%2A%20%28or%20%2A%2ASubmit%20new%20issue%2A%2A%29.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><code>H4</code></a> <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CM10&body=Just%20press%20%2A%2ACreate%2A%2A%20%28or%20%2A%2ASubmit%20new%20issue%2A%2A%29.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><code>M10</code></a> <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7CP1&body=Just%20press%20%2A%2ACreate%2A%2A%20%28or%20%2A%2ASubmit%20new%20issue%2A%2A%29.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><code>P1</code></a> <a href="https://github.com/KaustubhUp025/KaustubhUp025/issues/new?title=fleet%7Cgoal%7Crandom&body=Just%20press%20%2A%2ACreate%2A%2A%20%28or%20%2A%2ASubmit%20new%20issue%2A%2A%29.%20A%20GitHub%20Action%20will%20plan%20a%20collision-free%20route%20for%20your%20robot%2C%20update%20my%20profile%2C%20and%20reply%20here%20in%20about%20a%20minute.%0A%0AWant%20a%20different%20spot%3F%20Change%20the%20end%20of%20the%20title%20to%20any%20cell%20from%20A1%20to%20P10."><code>🎲 random</code></a>

<sub>Each click opens a pre-filled issue → a GitHub Action runs <a href="https://github.com/KaustubhUp025/KaustubhUp025/blob/main/fleet/planner.cpp">space-time A*</a> (~250 lines of C++) → this picture is redrawn. It also re-plans every night.</sub>

</div>

### Where I'm heading

```mermaid
flowchart LR
    now["<b>Now</b><br/>Distributed C++ fleet management<br/>for warehouse robots"]
    infer["<b>ML inference systems</b><br/>batching · KV cache · scheduling"]
    gpu["<b>GPU kernels</b><br/>CUDA · Triton · profiling"]
    robo["<b>Robot autonomy</b><br/>multi-agent planning · simulation"]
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
