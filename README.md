# Dispatcher AO — Asynchronous Orchestration & Telemetry Kernel
**Organization:** Nascent Labs & Technologies  
**Version:** v0.3.0-icd-enclave<br>
**Build Baseline:** MCE / C++17 Core Engine & C11 Enclave ABI

---

## 1. Overview

Dispatcher AO is a high-assurance asynchronous orchestration kernel designed for real-time telemetry processing, deterministic state modulation, and fine-grained scheduling.

Key architecture components:
- **Scheduler Kernel (`src/scheduler_kernel.cpp`):** Core scheduling loop.
- **Modulation Headers (`include/ao_modulation.hpp`):** Telemetry modulation matrices.
- **Runtime API (`include/dao_runtime_api.h`):** Zero-allocation C-ABI enclave interface, 80-byte `DAO_TELEMETRY_BYTES` contract.

---

## 2. Repository Structure & Core Modules

```
Dispatcher-AO/
├── include/              # Public headers
│   ├── ao_modulation.hpp # Dispatcher modulation algorithms
│   ├── dao_runtime_api.h # Zero-allocation C-ABI enclave interface
│   └── scheduler.hpp     # Task scheduling declarations
├── src/                  # Implementation
│   └── scheduler_kernel.cpp
├── tests/                # Test suites
│   └── test_modulation.cpp # Standalone unit verification suite for matrix bounds
├── docs/
│   ├── DFARS_DATA_RIGHTS.md
│   ├── Event_Contract_Schema.md
│   ├── index.html
│   └── section3_appendix.md  # Software-level validation & compiler verification notes
├── LICENSE               # Proprietary evaluation-only license and rights notice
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

## 4. Cryptographic IP & Artifact Verification (`v0.3.0-icd-enclave`)

To ensure deterministic reproducibility and audit trail integrity across local and remote environments, core source artifacts are anchored via SHA-256 digests:

| Artifact Path | Role | SHA-256 Cryptographic Digest |
| --- | --- | --- |
| `src/scheduler_kernel.cpp` | AOLS Kernel Core | `447450171EF376CFC9D5961AF4FE5B20459116DB824317BB4395B1211A7D99C3` |
| `include/ao_modulation.hpp` | Modulation Matrix Header | `DED4A39ADAD182AA3DBDE3A7CD0E130C96336EC1287B5DF20CA53B4656C95A16` |
| `include/dao_runtime_api.h` | C-ABI Enclave Runtime Interface | `CB90EB3C8A8A1587A7BA798F45D56DD181FABDBA0A14DD9F6F788505948857D4` |
| `docs/Event_Contract_Schema.md` | Event Contract & Epoch-Sentry Schema | `663AAB673E1EE7429EF3411E7CA38F2D2ED9E27B7C3CB466CBBF1FF4BA0CFB85` |
| `docs/DFARS_DATA_RIGHTS.md` | DFARS Data Rights Assertions | `86946DBE101D042656F14813519A4C484196E0317691DE6926523BCD6B69A7E6` |
| `LICENSE` | Proprietary Evaluation License | `9EE0266807493D875F7F7C0DEB54B97AFEC924C764B5DE16C148812F0C9D23AC` |

### Documentation & Specifications

- [Dispatcher Event Contract Schema (Consolidated v1.0.0)](docs/Event_Contract_Schema.md)
- [DFARS Data Rights Assertions](docs/DFARS_DATA_RIGHTS.md)
- [docs/index.html](docs/index.html)

### Verifying Hashes Locally (PowerShell)
```powershell
Get-FileHash -Algorithm SHA256 -Path "src\scheduler_kernel.cpp", "include\ao_modulation.hpp", "include\dao_runtime_api.h", "docs\Event_Contract_Schema.md", "docs\DFARS_DATA_RIGHTS.md", "LICENSE" | Format-Table -AutoSize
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

Dispatcher AO is proprietary software developed exclusively at private expense by Nascent Labs & Technologies, LLC. It is available for evaluation and inspection only under the terms of [LICENSE](LICENSE). U.S. Government use is subject to Restricted Rights under DFARS 252.227-7014 / 252.227-7017, as detailed in [docs/DFARS_DATA_RIGHTS.md](docs/DFARS_DATA_RIGHTS.md).
