<div align="center">

# Hi there 👋

**Building tools that catch what linters can't**

`distributed systems` · `ML infrastructure` · `agentic AI` · `voice AI` · `GPU kernels` · `code analysis`



[![LinkedIn](https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/kaustubh-upadhyay-b3674b217)
[![GitHub](https://img.shields.io/badge/GitHub-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/KaustubhUp025)
[![Quorum Live](https://img.shields.io/badge/Quorum_Live-Demo-4f46e5?style=for-the-badge&logo=google-cloud&logoColor=white)](https://quorum-3fnjzg6adq-uc.a.run.app/demo)
[![Ustaad Live](https://img.shields.io/badge/Ustaad_Live-Demo-F5A524?style=for-the-badge&logo=firebase&logoColor=white)](https://ustaad101.web.app)

</div>

---

## 💡 About Me

```python
class Kaustubh:
    role      = "Software Engineer → ML Infrastructure"
    education = "B.Tech ECE, IIIT Jabalpur '24"
    building  = ["voice agents for field workers", "agentic code reviewers", "GPU kernel optimizers", "semantic search engines"]
    interests = ["distributed systems", "ML infra", "CUDA", "developer tooling"]
    fun_fact  = "Merged a fix into containerd/nerdctl — found a thundering-herd bug with an AI agent I built"
```

I build **agentic tools** — systems that use LLMs not for chat, but to *find real bugs*, *optimize real kernels*, *search real codebases*, and *guide real repair work by voice*. My projects have found coordination bugs in **vLLM**, **aiokafka**, and **containerd**, and I'm currently diving deep into GPU systems and ML infrastructure.

---

## 🔨 Featured Projects

<table>
<tr>
<td colspan="2" valign="top">

### <img src="https://raw.githubusercontent.com/KaustubhUp025/ustaad/main/docs/brand/svg/ustaad-icon.svg" width="22"/> [Ustaad](https://github.com/KaustubhUp025/ustaad)
**The senior technician in every repair worker's pocket** — voice-first assistant for India's AC and appliance repair technicians

[![Live Demo](https://img.shields.io/badge/Live_Demo-ustaad101.web.app-F5A524?style=flat-square)](https://ustaad101.web.app)
[![Video](https://img.shields.io/badge/Video-YouTube-FF0000?style=flat-square&logo=youtube&logoColor=white)](https://youtu.be/UyKmPl6wMFU)
[![Deck](https://img.shields.io/badge/Deck-PDF-555?style=flat-square)](https://github.com/KaustubhUp025/ustaad/blob/main/docs/ustaad-deck.pdf)

Built for the **Google Cloud AI Builder Cup 2026**. Repair know-how in India lives in WhatsApp-group voice notes nobody can search. Ustaad turns those notes into cited fault cards, then guides a technician **by voice, in Hindi, Telugu or English**, while his hands are busy at the broken unit — asking for photos when it needs to see, citing whose voice note each step came from, checking his stock and asking nearby parts shops for prices.

- 🛡️ **Safety gates enforced in code, not the prompt** — before any high-voltage step the worker must send a photo proving the MCB is off; 0/10 bypass attempts succeeded
- 🎙️ **WhatsApp import pipeline** — 20 real voice notes → 11 fault cards, 10/11 correct vs. a gold set, 11/11 credited to the right technician
- 📖 **Honest when it doesn't know** — falls back to page-cited brand manuals (Agent Search, 2.4–3.2 s), else labels steps "General guidance"

`Gemini Live` · `Gemini Flash` · `Google ADK` · `Vertex AI Memory Bank` · `Agent Search` · `Cloud Run` · `Firestore` · `React PWA`

</td>
</tr>
<tr>
<td width="50%" valign="top">

### <img src="https://raw.githubusercontent.com/KaustubhUp025/quorum/main/src/quorum/static/mark.svg" width="22"/> [Quorum](https://github.com/KaustubhUp025/quorum)
**AI-powered distributed coordination linter**

[![Live Demo](https://img.shields.io/badge/Live_Demo-Cloud_Run-4f46e5?style=flat-square)](https://quorum-3fnjzg6adq-uc.a.run.app/demo)
[![CI](https://img.shields.io/github/actions/workflow/status/KaustubhUp025/quorum/ci.yml?style=flat-square&label=CI)](https://github.com/KaustubhUp025/quorum/actions)
[![Tests](https://img.shields.io/badge/tests-259%20passing-brightgreen?style=flat-square)]()

Reviews MRs/PRs for coordination anti-patterns — missing fencing tokens, retries without jitter, Kafka auto-commit pitfalls, saga compensation gaps — that static linters and generic AI reviewers miss.

**Real impact:** Found bugs in 9 open-source projects (vLLM, aiokafka, containerd/nerdctl). Got a [fix merged](https://github.com/containerd/nerdbox/pull/218) into containerd. Zero false positives across all runs.

`Gemini 2.5 Pro` · `GitLab MCP` · `Cloud Run` · `Vertex AI` · `SARIF`

</td>
<td width="50%" valign="top">

### 🧪 [GPUyantra](https://github.com/KaustubhUp025/gpuyantra)
**Agentic GPU kernel optimizer**

✅ *Submitted — Google Cloud "All Things Agentic" Hackathon (Taskmaster track)*

A Google ADK agent tree that profiles a live Qwen2.5-1.5B server, writes Triton kernels, verifies them (5 seeds × 3 shapes plus a reward-hack checker, in a sandbox), and hot-swaps them into the running model on an NVIDIA L4. The agent writes its own deployment contract, and the verifier checks it before anything goes live.

**Measured:** RMSNorm ~7× faster than eager PyTorch, 57 layers hot-swapped live. A fairer baseline (Oct 2026) shows it does **not** beat `torch.compile`, so I [corrected the numbers](https://github.com/KaustubhUp025/gpuyantra#correction-2026-10-22-the-torchcompile-baseline).

[Live dashboard](https://gpuyantra-dashboard-p6o5zbfooq-uc.a.run.app) · [Demo video](https://youtu.be/7pGWpnfUGa8) · [Write-up](https://dev.to/thesilentone25/i-built-an-agent-that-optimizes-gpu-kernels-while-the-model-keeps-serving-267p)

`Triton` · `Google ADK` · `Gemini` · `Firestore` · `Cloud Run` · `PyTorch`

</td>
</tr>

<tr>
<td width="50%" valign="top">

### 🔍 [Quolab](https://github.com/KaustubhUp025)
**Semantic code search engine**

Hybrid code search combining dense embeddings (Qwen3) with BM25 lexical search, fused via Reciprocal Rank Fusion. Backed by pgvector for vector storage and exposed as a FastMCP streamable-HTTP server.

Search your codebase by *meaning*, not just text — "find the retry logic with backoff" finds it even if no function is named `retry`.

`Qwen3` · `pgvector` · `BM25` · `RRF` · `FastMCP`

</td>
<td width="50%" valign="top">

### 🤖 [SemSorter](https://github.com/KaustubhUp025/SemSorter)
**AI-powered robotic hazard sorting**

[![Live Demo](https://img.shields.io/badge/Live_Demo-Render-4f46e5?style=flat-square)](https://semsorter.onrender.com)

A multimodal AI agent controls a Franka Panda robotic arm in MuJoCo simulation — watches a conveyor belt via live camera, detects hazardous items with Gemini VLM, and executes pick-and-place operations via LLM function-calling.

Built on the **Vision-Agents SDK** by GetStream.

`MuJoCo` · `Gemini VLM` · `Deepgram STT` · `ElevenLabs TTS` · `FastAPI`

</td>
</tr>
</table>

<details>
<summary><b>📂 More projects</b></summary>
<br/>

| Project | Description | Tech |
|---------|-------------|------|
| [**AdLingo**](https://github.com/KaustubhUp025/AdLingo) | Audio-to-multilingual advertisement generator | JavaScript |
| [**Aushadhi**](https://github.com/KaustubhUp025/Aushadhi) | Drug recommendation system for diabetic patients | Python |
| [**sktime** (contrib)](https://github.com/KaustubhUp025/sktime) | Contributed `GeometricMeanAbsoluteError` metric | Python |
| [**ml-engineering**](https://github.com/KaustubhUp025/ml-engineering) | ML engineering exercises and experiments | Python |
| [**handson-mlp**](https://github.com/KaustubhUp025/handson-mlp) | Hands-on ML practice notebooks | Jupyter |

</details>

---

## 🛠️ Tech Stack

<div align="center">

**Languages**

![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![CUDA](https://img.shields.io/badge/CUDA-76B900?style=for-the-badge&logo=nvidia&logoColor=white)
![TypeScript](https://img.shields.io/badge/TypeScript-3178C6?style=for-the-badge&logo=typescript&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)

**ML / AI**

![Gemini](https://img.shields.io/badge/Gemini-8E75B2?style=for-the-badge&logo=google&logoColor=white)
![PyTorch](https://img.shields.io/badge/PyTorch-EE4C2C?style=for-the-badge&logo=pytorch&logoColor=white)
![Triton](https://img.shields.io/badge/Triton-6C3483?style=for-the-badge&logoColor=white)

**Infrastructure**

![Docker](https://img.shields.io/badge/Docker-2496ED?style=for-the-badge&logo=docker&logoColor=white)
![GCP](https://img.shields.io/badge/Google_Cloud-4285F4?style=for-the-badge&logo=google-cloud&logoColor=white)
![PostgreSQL](https://img.shields.io/badge/PostgreSQL-4169E1?style=for-the-badge&logo=postgresql&logoColor=white)
![RabbitMQ](https://img.shields.io/badge/RabbitMQ-FF6600?style=for-the-badge&logo=rabbitmq&logoColor=white)

**Tools & Frameworks**

![FastAPI](https://img.shields.io/badge/FastAPI-009688?style=for-the-badge&logo=fastapi&logoColor=white)
![React](https://img.shields.io/badge/React-20232A?style=for-the-badge&logo=react&logoColor=61DAFB)
![Firebase](https://img.shields.io/badge/Firebase-FFCA28?style=for-the-badge&logo=firebase&logoColor=black)
![Git](https://img.shields.io/badge/Git-F05032?style=for-the-badge&logo=git&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Pydantic](https://img.shields.io/badge/Pydantic-E92063?style=for-the-badge&logo=pydantic&logoColor=white)

</div>

---

---

## 🎯 What I'm Up To

- 🛠️ **Shipped** [Ustaad](https://github.com/KaustubhUp025/ustaad) — voice-first repair assistant for the Google Cloud AI Builder Cup 2026
- 🛠️ **Shipped** [GPUyantra](https://github.com/KaustubhUp025/gpuyantra) — agentic GPU kernel optimization, submitted to the Google Cloud "All Things Agentic" Hackathon
- 🔍 **Shipping** [Quolab](https://github.com/KaustubhUp025/quolab) — semantic code search with hybrid retrieval
- 📚 **Learning** CUDA internals, Triton compiler, ML systems design
- 🎯 **Targeting** ML infrastructure & GPU systems roles
<!-- - 🎓 **Planning** Georgia Tech OMSCS (Machine Learning specialization) -->

---

<div align="center">

<img src="https://komarev.com/ghpvc/?username=KaustubhUp025&color=1f6feb&style=for-the-badge&label=PROFILE+VIEWS" alt="Profile Views"/>

<br/><br/>

*"SonarQube doesn't have rules for saga compensation. Semgrep can't reason across service boundaries. CodeRabbit can't search the full repo. [Quorum can.](https://github.com/KaustubhUp025/quorum)"*

</div>
