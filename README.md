# Stochastic Modelling Engine

## Overview

This project implements a **high-performance stochastic simulation framework** in C++ designed to model complex dynamical systems under uncertainty.

The core objective is to simulate **non-deterministic processes** through numerical methods, enabling the study of emergent behaviors driven by randomness, instability, and nonlinear interactions.

Such approaches are widely used in:
- quantitative finance (Monte Carlo pricing, risk modelling)
- fluid dynamics and turbulence modelling
- statistical physics and complex systems  

---

## Key Features

- Numerical simulation of stochastic processes  
- Modular architecture for extending models  
- Hybrid deterministic + stochastic dynamics  
- High-performance C++ implementation  
- Visual output generation (simulation rendering / video pipeline)  

---

## Mathematical Context

The project relies on numerical approximations of:

- **Stochastic Differential Equations (SDEs)**  
- Time discretization schemes (Euler / higher-order methods)  
- Probabilistic state evolution  

These models are commonly used to represent systems where randomness is intrinsic, such as:
- asset price dynamics  
- turbulent flows  
- interacting particle systems  

---

## Architecture


Simulation pipeline:

1. Initialization of system parameters  
2. Iterative time-stepping  
3. Stochastic perturbation injection  
4. State update and recording  
5. Output generation (frames / data / video)  
---
## Build & Run

## Build & Run

```bash
mkdir build
cd build
cmake ..
make
./<executable>
```

---

## Use Cases (Finance-Oriented Perspective)

This type of engine can be extended toward:

- Monte Carlo simulation frameworks  
- Path-dependent derivative pricing  
- Risk scenario generation (VaR / stress testing)  
- Market microstructure modelling  
- Stochastic volatility models  

---

## Why C++

This project uses C++ to ensure:

- performance control  
- memory efficiency  
- deterministic execution  
- scalability for large simulations  

---

## Limitations

- No GPU acceleration  
- No parallelization (yet)  
- No calibration pipeline  
- Output pipeline may require external tools (e.g. video encoding)  

---

## Future Work

- Parallel Monte Carlo simulation  
- Calibration to real-world datasets  
- Python bindings for analysis  
- GPU acceleration (CUDA / OpenMP)  
- Extension to financial models (Black-Scholes, Heston, etc.)  

---

## Author

Esteban Moreno
