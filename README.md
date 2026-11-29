# Dispatcher AO — Asynchronous Orchestration & Telemetry Kernel
**Organization:** Nascent Labs & Technologies  
**Version:** 0.2.0-matrix-integrated  
**Build Baseline:** MCE / C++17 Core Engine  

---

## 1. Overview

Dispatcher AO is a high-assurance asynchronous orchestration kernel designed for real-time telemetry processing, deterministic state modulation, and fine-grained scheduling.

Key architecture components:
- **Scheduler Kernel (`src/scheduler_kernel.cpp`):** Core scheduling loop.
- **Modulation Headers (`include/ao_modulation.hpp`):** Telemetry modulation matrices.

---

## 2. Repository Structure & Core Modules

```
Dispatcher-AO/
├── include/              # Public headers
│   ├── ao_modulation.hpp # Dispatcher modulation algorithms
│   └── scheduler.hpp     # Task scheduling declarations
├── src/                  # Implementation
│   └── scheduler_kernel.cpp
├── tests/                # Test suites
│   └── test_modulation.cpp # Standalone unit verification suite for matrix bounds
├── docs/
│   ├── Event_Contract_Schema.md
│   ├── index.html
│   └── section3_appendix.md  # Software-level validation & compiler verification notes
├── build.bat             # Automated MSVC x64 environment discovery & build script
├── .gitignore            # Binary and transient build artifact exclusion rules
├── MANIFEST.sha256       # Cryptographic hashes for deterministic builds
└── README.md             # Project documentation (this file)
```

---

## 3. Minimal Computational Eloquence (MCE) Invariants

Every telemetry vector processed by `ao_modulation` and `AolsKernel` must satisfy three mathematical and operational invariants before state transitions are committed:

| Invariant Identifier | Mathematical Formulation | Operational Enforcement | Verification Status |
| --- | --- | --- | --- |
| **I-01: Geometric Spectral Progression** | $f_n = f_0 \cdot 2^{n/6}$ | Exact 1/6-octave harmonic stepping from $55\text{ Hz}$ to $880\text{ Hz}$ across 25 discrete control layers. | **PASS** (`test_modulation.cpp`) |
| **I-02: Impedance Ratio Continuity** | $\Delta \left( \frac{Z_{\text{inst}}}{Z_{\text{avg}}} \right) \in C^0$ | Smooth, non-singular impedance scaling across adjacent harmonic layers without step discontinuities. | **PASS** (`test_modulation.cpp`) |
| **I-03: Bounded Output Stability** | $\lim_{\Phi \to 0^+} \vert\text{out}(\Phi)\vert \le A$ | Strict magnitude bounding under vanishing phase angle ($\Phi \to 0$); eliminates floating-point runaway. | **PASS** (`scheduler_kernel.cpp`) |

---

## 4. Cryptographic IP & Artifact Verification (`v0.2.0-matrix-integrated`)

To ensure deterministic reproducibility and audit trail integrity across local and remote environments, core source artifacts are anchored via SHA-256 digests:

| Artifact Path | Role | SHA-256 Cryptographic Digest |
| --- | --- | --- |
| `src/scheduler_kernel.cpp` | AOLS Kernel Core | `447450171EF376CFC9D5961AF4FE5B20459116DB824317BB4395B1211A7D99C3` |
| `include/ao_modulation.hpp` | Modulation Matrix Header | `DED4A39ADAD182AA3DBDE3A7CD0E130C96336EC1287B5DF20CA53B4656C95A16` |

### Documentation & Specifications

- [Dispatcher Event Contract Schema (Consolidated v1.0.0)](docs/Event_Contract_Schema.md)
- [docs/index.html](docs/index.html)

### Verifying Hashes Locally (PowerShell)
```powershell
Get-FileHash -Algorithm SHA256 -Path "src\scheduler_kernel.cpp", "include\ao_modulation.hpp" | Format-Table -AutoSize
```

---

## 5. Build & Verification Instructions (Windows / MSVC X64)

### Prerequisites
* **Compiler:** Microsoft Visual Studio 2022 Build Tools (`cl.exe` X64) with C++17 and OpenMP support.
* **Quick Install via Winget (if not present):**
```powershell
winget install --id Microsoft.VisualStudio.2022.BuildTools -e --scope user --override "--add Microsoft.VisualStudio.Workload.VCTools --includeRecommended --passive"
```

### Automated Build & Kernel Execution
The repository includes `build.bat`, which automatically locates `vcvarsall.bat` across standard 64-bit and 32-bit Visual Studio installation paths, initializes the `x64` toolchain environment, compiles the kernel with `/O2 /std:c++17 /openmp:experimental /EHsc`, and executes the binary:
```powershell
cd C:\Users\jesse\.gemini\antigravity\scratch\dispatcher_ao
.\build.bat
```

#### Expected Console Output
```
[ENV] Initializing MSVC environment via: C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat
[BUILD] Initializing Dispatcher AO MSVC build sequence...
[SUCCESS] Build completed. Running executable...
[AOLS Kernel] Initializing full MCE modulation matrix integration...
[SUCCESS] Full modulation matrix validation passed across 5 frequency bands.
```

### Running the Standalone Unit Test Suite
To compile and execute the standalone modulation unit test suite (`tests/test_modulation.cpp`):
```powershell
cl /O2 /std:c++17 /openmp:experimental /EHsc /I include tests\test_modulation.cpp /Fe:test_mod.exe
.\test_mod.exe
```

---

## 6. License & Intellectual Property Notice
