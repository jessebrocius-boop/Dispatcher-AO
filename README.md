# Dispatcher AO — Asynchronous Orchestration & Telemetry Kernel
### Ontological Bridge Protocol (OBP): Deterministic Execution & Enclave Governance

**Organization:** Nascent Labs & Technologies, LLC  
**Version:** `v0.3.0-icd-enclave`  
**Build Baseline:** MCE / C++17 Core Engine & C11 Enclave ABI

---

## 1. Operational Posture & Overview

Dispatcher AO implements the **Ontological Bridge Protocol (OBP)**—a high-assurance, zero-allocation asynchronous orchestration kernel and C-ABI enclave boundary designed for real-time telemetry processing, deterministic state modulation, and fine-grained scheduling.

It is **not** a claim of autonomous enterprise certification, UL hardware listing, or unverified AGI governance. It is a compiled runtime boundary enforcing one operational invariant:

> **No dispatch command or telemetry state transition crosses from proposal space to consequence space without satisfying deterministic MCE invariants inside the enclave boundary.**

### Key Architecture Components
- **Scheduler Kernel (`src/scheduler_kernel.cpp`):** Core scheduling loop and bounded execution enforcement.
- **Modulation Headers (`include/ao_modulation.hpp`):** Deterministic telemetry modulation matrices.
- **Runtime API (`include/dao_runtime_api.h`):** Zero-allocation C-ABI enclave interface (`80-byte DAO_TELEMETRY_BYTES` contract).

---

## 2. Status & Boundary Matrix

| Component | Current State | Enforcement Boundary |
| :--- | :--- | :--- |
| **AOLS Core Kernel & C-ABI (`dao_runtime_api.h`)** | Compiled & Tagged (`v0.3.0-icd-enclave`) | C11 / C++17 zero-allocation enclave boundary |
| **Modulation Matrix & Bounds (`ao_modulation.hpp`)** | Verified (`test_modulation.cpp`) | Compile-time & runtime invariant check |
| **Operations Hub UI (`docs/index.html`)** | Active Interface | Local visualization & telemetry surface |
| **Starch Middleware (ServiceTitan v2)** | Separate Integration Track | Pre-dispatch API payload boundary |
| **Aurora Smart Breaker (`19/467,882`)** | Separate Hardware Track (EVT) | Physical galvanic isolation (>2.5 kV) & EAL6+ signing |
| **FWMP / Full Mesh Settlement** | Architecture / Roadmap | Not enforced in this repository |

### What This Repository Exposes
- Compiled C++17 core kernel (`scheduler_kernel.cpp`) and C11 enclave ABI (`dao_runtime_api.h`)
- Standalone unit verification suite (`tests/test_modulation.cpp`)
- SHA-256 artifact digests (`MANIFEST.sha256`), Event Contract Schema, and DFARS Data Rights assertions

### What This Repository Does Not Expose
- Production customer credentials or live field-service tenant data
- Hardware schematics, PCB layouts, or firmware for the Aurora Smart Breaker or Lumen-Cage
- Theoretical physics preprints (maintained separately on Zenodo)

### External Language Boundary
- **Use:** Ontological Bridge Protocol (OBP), deterministic orchestration kernel, zero-allocation C-ABI enclave boundary, bounded telemetry modulation.
- **Do not use:** Fully autonomous enterprise deployment, UL-certified hardware control, or production aerospace/grid certification.

---

## 3. Repository Structure & Core Modules
```
Dispatcher-AO/
├── include/                  # Public headers
│   ├── ao_modulation.hpp     # Dispatcher modulation algorithms
│   ├── dao_runtime_api.h     # Zero-allocation C-ABI enclave interface
│   └── scheduler.hpp         # Task scheduling declarations
├── src/                      # Implementation
│   └── scheduler_kernel.cpp
├── tests/                    # Test suites
│   └── test_modulation.cpp   # Standalone unit verification suite for matrix bounds
├── docs/
│   ├── DFARS_DATA_RIGHTS.md
│   ├── Event_Contract_Schema.md
│   ├── index.html
│   └── section3_appendix.md  # Software-level validation & compiler verification notes
├── LICENSE                   # Proprietary evaluation-only license and rights notice
├── build.bat                 # Builds and runs the MSVC x64 kernel and modulation test
├── .gitignore                # Binary and transient build artifact exclusion rules
├── MANIFEST.sha256           # Cryptographic hashes for deterministic builds
└── README.md                 # Project documentation (this file)

```

---

## 4. Minimal Computational Eloquence (MCE) Invariants

Every telemetry vector processed by `ao_modulation` and `AolsKernel` must satisfy three mathematical and operational invariants before state transitions are committed:

| Invariant Identifier | Mathematical Formulation | Operational Enforcement | Verification Status |
| :--- | :--- | :--- | :--- |
| **I-01: Geometric Spectral Progression** | $f_n = f_0 \cdot 2^{n/6}$ | Exact 1/6-octave harmonic stepping from $55\text{ Hz}$ to $880\text{ Hz}$ across 25 discrete control layers (5 frequency bands). | **PASS** (`test_modulation.cpp`) |
| **I-02: Impedance Ratio Continuity** | $\Delta \left( \frac{Z_{\text{inst}}}{Z_{\text{avg}}} \right) \in C^0$ | Smooth, non-singular impedance scaling across adjacent harmonic layers without step discontinuities. | **PASS** (`test_modulation.cpp`) |
| **I-03: Bounded Output Stability** | $\lim_{\Phi \to 0^+} \vert\text{out}(\Phi)\vert \le A$ | Strict magnitude bounding under vanishing phase angle ($\Phi \to 0$); eliminates floating-point runaway. | **PASS** (`scheduler_kernel.cpp`) |

---

## 5. Cryptographic IP & Artifact Verification (`v0.3.0-icd-enclave`)

To ensure deterministic reproducibility and audit trail integrity across local and remote environments, core source artifacts are anchored via SHA-256 digests:

| Artifact Path | Role | SHA-256 Cryptographic Digest |
| :--- | :--- | :--- |
| `src/scheduler_kernel.cpp` | AOLS Kernel Core | `447450171EF376CFC9D5961AF4FE5B20459116DB824317BB4395B1211A7D99C3` |
| `include/ao_modulation.hpp` | Modulation Matrix Header | `DED4A39ADAD182AA3DBDE3A7CD0E130C96336EC1287B5DF20CA53B4656C95A16` |
| `include/dao_runtime_api.h` | C-ABI Enclave Runtime Interface | `CB90EB3C8A8A1587A7BA798F45D56DD181FABDBA0A14DD9F6F788505948857D4` |
| `docs/Event_Contract_Schema.md` | Event Contract & Epoch-Sentry Schema | `663AAB673E1EE7429EF3411E7CA38F2D2ED9E27B7C3CB466CBBF1FF4BA0CFB85` |
| `docs/DFARS_DATA_RIGHTS.md` | DFARS Data Rights Assertions | `86946DBE101D042656F14813519A4C484196E0317691DE6926523BCD6B69A7E6` |
| `LICENSE` | Proprietary Evaluation License | `9EE0266807493D875F7F7C0DEB54B97AFEC924C764B5DE16C148812F0C9D23AC` |

### Documentation & Specifications
- [Dispatcher Event Contract Schema (Consolidated v1.0.0)](docs/Event_Contract_Schema.md)
- [DFARS Data Rights Assertions](docs/DFARS_DATA_RIGHTS.md)
- [Operations Hub UI](docs/index.html)

### Verifying Hashes Locally (PowerShell)
```powershell
Get-FileHash -Algorithm SHA256 -Path "src\scheduler_kernel.cpp", "include\ao_modulation.hpp", "include\dao_runtime_api.h", "docs\Event_Contract_Schema.md", "docs\DFARS_DATA_RIGHTS.md", "LICENSE" | Format-Table -AutoSize