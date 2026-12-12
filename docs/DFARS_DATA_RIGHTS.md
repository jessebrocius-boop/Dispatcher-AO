# DFARS 252.227-7017 Identification and Assertion of Use, Release, or Disclosure Restrictions

**Offeror / Contractor:** Nascent Labs & Technologies, LLC (DBA UNI Studios)  
**Principal Investigator / Architect:** Jesse Caine Brocius (ORCID: `0009-0005-1466-0282`)  
**Repository Baseline:** `Dispatcher-AO` (`v0.3.0-icd-enclave`)  
**Patent Reference:** U.S. Non-Provisional Utility Patent Application No. `19/467,882`  

Pursuant to **DFARS 252.227-7017**, the Offeror asserts that the Technical Data and Computer Software components listed below were developed **exclusively at private expense** prior to and independent of any Government contract or Other Transaction Authority (OTA) agreement (10 U.S.C. § 4022), and are furnished with **Limited Rights** (Technical Data) or **Restricted Rights** (Noncommercial Computer Software):

| Technical Data or Computer Software to be Furnished With Restrictions | Basis for Assertion | Asserted Rights Category | Name of Person Asserting Restrictions |
| :--- | :--- | :--- | :--- |
| **AOLS Deterministic Scheduler Kernel** (`src/scheduler_kernel.cpp`, `include/scheduler.hpp`) | Developed exclusively at private expense by Nascent Labs & Technologies, LLC | Restricted Rights (DFARS 252.227-7014) | Nascent Labs & Technologies, LLC |
| **Harmonic & Acoustic Modulation Engine** (`include/ao_modulation.hpp`, `tests/test_modulation.cpp`) | Developed exclusively at private expense; covered under U.S. Patent App. `19/467,882` | Restricted Rights (DFARS 252.227-7014) | Nascent Labs & Technologies, LLC |
| **C-ABI Enclave Interface Control Document** (`include/dao_runtime_api.h`) | Developed exclusively at private expense as proprietary host-enclave FFI specification | Limited Rights / Restricted Rights (DFARS 252.227-7013 / -7014) | Nascent Labs & Technologies, LLC |
| **Event Contract & Epoch-Sentry Schema** (`docs/Event_Contract_Schema.md`) | Developed exclusively at private expense; formal state-machine invariants | Limited Rights (DFARS 252.227-7013) | Nascent Labs & Technologies, LLC |
| **Starch Middleware Ingestion Adapters** (ServiceTitan v2 / external telemetry normalization) | Developed exclusively at private expense prior to solicitation | Restricted Rights (DFARS 252.227-7014) | Nascent Labs & Technologies, LLC |

---

### Government Purpose Interface Boundary
* **Permitted Integration:** Prime contractors and Government integration teams may link against the public C-ABI entry points declared in `include/dao_runtime_api.h` (`dao_enclave_init`, `dao_enclave_schedule_event`, `dao_enclave_step_epoch`, `dao_enclave_get_telemetry`) solely for evaluation, simulation, or authorized deployment under an executed OTA / procurement contract.
* **Prohibited Actions:** Reverse engineering, decompilation, disassembly, or extraction of underlying scheduling heuristics, modulation weights, or proprietary state-transition logic outside the published C-ABI boundary is strictly prohibited without prior written license from **Nascent Labs & Technologies, LLC**.
