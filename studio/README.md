# FaultQ Studio (Frontend — Milestone M4 / Week 11)

Interactive web application built with **Vite + React + TypeScript + Plotly/ECharts + Three.js**:

- **Live Progressive Monte Carlo:** Real-time threshold curves ($\text{LER}$ vs $p$) with Wilson confidence intervals streamed from `faultq.server` over WebSockets at ~12–15 FPS.
- **3D Failure Autopsy Inspector:** Click any point on a threshold curve to inspect captured logical-failure shots in spacetime $(x, y, t)$ — toggling layers for syndrome defects, injected physical errors, Union-Find clusters, and MWPM matching paths.
- **Interactive Noise & Hardware Controls:** Sliders for depolarizing rate $p$, Z-bias $\eta$, erasure fraction, interactive qubit dropout map, and physical cycle budget (1 µs / 100 µs / 1 ms).
- **Zero-Install WASM Demo:** Optional Emscripten build targeting GitHub Pages (`pedrolk647.github.io/FaultQ`).
