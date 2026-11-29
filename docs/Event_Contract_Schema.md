# Dispatcher Event Contract Schema (Consolidated v1.0.0)

**DISPATCHER AO // NASCENT LABS AND TECHNOLOGIES**

| Metadata Field | Specification Value |
| :--- | :--- |
| **Document ID** | DOC-SPEC-003 (Consolidated Edition) |
| **Schema Version** | v1.0.0 |
| **Architecture Version** | v0.3.0-matrix-hardened |
| **Effective Date** | 2026-11-29 |
| **Authoritative Owner** | Nascent Labs and Technologies, LLC |
| **Governance & Regulatory Baseline** | Minimal Computational Eloquence (MCE) // FDA 21 CFR Part 11 // IEC 62443 // GAMP 5 Cat 4/5 |

## Table of Contents

1. [Purpose and Scope](#1-purpose-and-scope)
2. [Architectural Boundaries and Publication Guarantees](#2-architectural-boundaries-and-publication-guarantees)
   - [2.1 Publication Guarantee](#21-publication-guarantee)
3. [Canonical Event Envelope](#3-canonical-event-envelope)
   - [3.1 Timestamp Rules](#31-timestamp-rules)
   - [3.2 Serialization](#32-serialization)
   - [3.3 Metadata Schema Table](#33-metadata-schema-table)
   - [3.4 Reconciled Timing Model (v0.3.0)](#34-reconciled-timing-model-v030)
     - [3.4.1 The Three Independent Clocks](#341-the-three-independent-clocks)
     - [3.4.2 Resolution of Timing Invariants & Four-Tier Logical Ordering](#342-resolution-of-timing-invariants--four-tier-logical-ordering)
     - [3.4.3 Summary of v0.2.0 to v0.3.0 Timing Changes](#343-summary-of-v020-to-v030-timing-changes)
4. [Normative Event Registry](#4-normative-event-registry)
5. [Event Payload Contracts](#5-event-payload-contracts)
   - [5.1 TOKEN_STATUS_CHANGED](#51-token_status_changed)
   - [5.2 POST_SOLVE_ATTESTATION_FAILURE](#52-post_solve_attestation_failure)
   - [5.3 EXPIRED_PHASE_COMPLETION_ATTESTATION](#53-expired_phase_completion_attestation)
   - [5.4 ROUTE_COMMITMENT_CANCELLED](#54-route_commitment_cancelled)
   - [5.5 WORK_ORDER_STATE_CHANGED](#55-work_order_state_changed)
   - [5.6 SLA_IMPACT_ASSESSED](#56-sla_impact_assessed)
   - [5.7 RESOLVE_REQUESTED](#57-resolve_requested)
   - [5.8 CLOCK_CONTRACT_VIOLATION](#58-clock_contract_violation)
   - [5.9 POLICY_THRESHOLD_CHANGED](#59-policy_threshold_changed)
   - [5.10 TRADE_REGISTRY_VERSION_CHANGED](#510-trade_registry_version_changed)
   - [5.11 LEDGER_INTEGRITY_VIOLATION](#511-ledger_integrity_violation)
   - [5.12 LEDGER_VERIFICATION_COMPLETED](#512-ledger_verification_completed)
   - [5.13 LEDGER_ANCHOR_STATUS_CHANGED](#513-ledger_anchor_status_changed)
   - [5.14 MANUAL_INJECTION_ACCEPTED](#514-manual_injection_accepted)
   - [5.15 MANUAL_INJECTION_REJECTED](#515-manual_injection_rejected)
   - [5.16 CONTRACT_VIOLATION_DETECTED](#516-contract_violation_detected)
   - [5.17 INCIDENT_STATE_CHANGED](#517-incident_state_changed)
   - [5.18 LEDGER_EXPORT_EXECUTED](#518-ledger_export_executed)
6. [Event Delivery and Idempotency](#6-event-delivery-and-idempotency)
   - [6.1 Delivery Semantics](#61-delivery-semantics)
   - [6.2 Consumer Deduplication](#62-consumer-deduplication)
   - [6.3 Idempotency-Key Rules](#63-idempotency-key-rules)
   - [6.4 Retry Policy](#64-retry-policy)
7. [Ordering and Concurrency](#7-ordering-and-concurrency)
   - [7.1 Aggregate Ordering](#71-aggregate-ordering)
   - [7.2 Stale Events](#72-stale-events)
   - [7.3 Concurrent Events](#73-concurrent-events)
   - [7.4 State Ownership](#74-state-ownership)
8. [Forensic Persistence and Chain of Custody](#8-forensic-persistence-and-chain-of-custody)
   - [8.1 Required Persistence](#81-required-persistence)
   - [8.2 Hash-Chaining Contract](#82-hash-chaining-contract)
   - [8.3 Ledger Receipt](#83-ledger-receipt)
   - [8.4 Persistence Failure](#84-persistence-failure)
   - [8.5 External Anchoring](#85-external-anchoring)
   - [8.6 Forensic Ledger Reader and 21 CFR 11.10(b) Export Contract](#86-forensic-ledger-reader-and-21-cfr-1110b-export-contract)
9. [Schema Versioning and Compatibility](#9-schema-versioning-and-compatibility)
   - [9.1 Version Format](#91-version-format)
   - [9.2 Compatibility Rules](#92-compatibility-rules)
   - [9.3 Deprecation](#93-deprecation)
10. [Security and Authorization](#10-security-and-authorization)
11. [Failure and Recovery Matrix](#11-failure-and-recovery-matrix)
12. [Acceptance Tests](#12-acceptance-tests)
    - [12.1 Acceptance Test Matrix Overview](#121-acceptance-test-matrix-overview)
    - [12.2 Detailed Test Vectors (EVT-001 through EVT-018)](#122-detailed-test-vectors-evt-001-through-evt-018)
    - [12.3 Automated Conformance Execution Rules](#123-automated-conformance-execution-rules)
    - [12.4 Extended Acceptance Tests: EVT-019 through EVT-029 (Compound-Fault, Adversarial & Part 11 Vectors)](#124-extended-acceptance-tests-evt-019-through-evt-029-compound-fault-adversarial--part-11-vectors)
13. [Traceability to Companion Contracts](#13-traceability-to-companion-contracts)
    - [13.1 Normative Acceptance Criteria Cross-Reference Matrix](#131-normative-acceptance-criteria-cross-reference-matrix)
    - [13.2 Conflict Resolution Protocol](#132-conflict-resolution-protocol)
    - [13.3 FDA 21 CFR Part 11 Traceability Matrix](#133-fda-21-cfr-part-11-traceability-matrix)
14. [Canonical Conformance Statement](#14-canonical-conformance-statement)

---

## 1. Purpose and Scope

* **Role:** Defines the normative event interface between Dispatcher AO core services, external infrastructure, optimization components, execution services, and forensic storage.
* **Core Paradigm:** Governed by Minimal Computational Eloquence (MCE), enforcing deterministic state resolution across simultaneous operational, physical, and regulatory constraints.
* **Key Invariant (Facts, Not Authority):** An event communicates an authorized fact or decision that has already been validated and committed by an authoritative aggregate owner; it does not independently create authority that the originating service does not possess. Events MUST NOT authorize bypassing the Aurora Gate, credential state machine, dispatch execution taxonomy, or physical infrastructure constraints.

## 2. Architectural Boundaries and Publication Guarantees

* **Separation of Concerns:** Apache Kafka handles operational event transport under at-least-once delivery semantics, but is explicitly not the source of truth for work-order state, credential validity, or legal forensic history. Authoritative state changes MUST be validated and committed through designated domain aggregate owners.
* **5-Stage Durable Publication Workflow:**
  1. Authoritative service validates the proposed aggregate state transition against governing invariants.
  2. State change and outbound event-publication record are durably committed in a single atomic database transaction (or ACID transactional outbox).
  3. Outbox worker asynchronously publishes the canonical event to Kafka operational topics.
  4. Write-Once, Read-Many (WORM) Forensic Ledger Writer persists the immutable forensic record.
  5. Operational delivery (Kafka ACK) and forensic persistence outcomes (WORM ledger receipt) are tracked and audited independently.

### 2.1 Publication Guarantee

* **Transactional Atomicity (Dual-Commit / Outbox Invariant):** An authoritative service MUST commit its local aggregate state change and the outbound event publication record within a single atomic database transaction (or an ACID-compliant transactional outbox table). An event MUST NOT be released to the message broker without a successful, durable local state commit.
* **At-Least-Once Operational Delivery:** Kafka serves as the operational distribution bus under strict at-least-once delivery semantics. Consumers MUST implement idempotent deduplication to handle duplicate deliveries gracefully.
* **Dual-Path Decoupling:** Event emission to Kafka and write operations to the WORM forensic ledger MUST be executed as independent delivery and persistence pipelines:
  1. Authoritative state transition validation and local transactional outbox commit.
  2. Asynchronous publication to operational messaging topics (Kafka).
  3. Direct ingestion and write-receipt confirmation via the WORM Forensic Ledger Writer.
* **No Presumption of Persistence:** Operational transport delivery (e.g., Kafka broker acknowledgment / ACK) does not constitute durable forensic custody. Downstream compliance workflows MUST NOT treat operational delivery as legal or regulatory proof of record retention until the explicit WORM ledger receipt is issued.
* **Fail-Closed Transport Boundaries:** If the message bus is unreachable, the outbox worker MUST back off and retry without dropping records or invalidating already-committed local aggregate states. If the WORM ledger writer fails, the event MUST transition to a pending forensic recovery queue while triggering appropriate fail-closed operational holds.

## 3. Canonical Event Envelope

Every event emitted across Dispatcher AO service boundaries MUST conform to a standardized canonical envelope that encapsulates routing metadata, cryptographic integrity references, temporal provenance, aggregate versioning, and a strongly typed domain payload.

### 3.1 Timestamp Rules

* **Canonical Representation:** All serialized timestamps (`occurred_at`, `recorded_at`) MUST strictly adhere to ISO 8601 extended UTC representation (`YYYY-MM-DDTHH:MM:SS.sssZ`). Emitting local, unverified, or non-UTC offsets is strictly prohibited.
* **Provenance Classification:** Every timestamp must carry explicit, verifiable provenance metadata:
  * `CLUSTER_TRUSTED`: Sourced directly from a synchronized, validated cluster clock within acceptable drift limits (≤ 250 ms).
  * `FALLBACK_DERIVED`: Computed via monotonic elapsed duration anchored to the last durably persisted trusted basis when cluster synchronization fails.
  * `UNTRUSTED`: Generated without verified clock health or valid synchronization.
* **Compliance Authority Boundary:** Timestamps marked `UNTRUSTED` MUST NEVER authorize compliance-sensitive state transitions, work-order dispatches, or credential overrides. If trusted time is unavailable, services MUST enter degraded-safe operation rather than issue unverified authorizations.
* **Deterministic Causality & Ordering:** Arrival order at the broker (Kafka) MUST NOT be interpreted as causal order. Cross-service deterministic ordering MUST evaluate the four-tier logical ordering tuple defined in `System_Constraints_Interface.md`:
  ```text
  Ordering Key = (logical_time, source_priority, node_id, source_sequence)
  ```
  Where logical times are equal, `CLUSTER_TRUSTED` events strictly rank ahead of `FALLBACK_DERIVED` events.
* **Immutability Under Recovery:** Historical timestamps, source sequence numbers, and recorded provenance values MUST NEVER be retroactively rewritten, backdated, or forward-dated during recovery or chain reconciliation.

### 3.2 Serialization

* **Canonical Wire Encoding:** Implementations MUST select and enforce one canonical wire encoding for each deployed interface across Dispatcher AO core boundaries.
* **Human-Readable vs. Production Encodings:** While JSON is utilized in normative documentation for readability and inspection, production implementations MAY use an approved schema-backed binary serialization framework (such as Apache Avro or Protocol Buffers) to enforce deterministic wire-level performance and schema validation.
* **Semantic Preservation Invariant:** Regardless of the wire format selected, the serialization implementation MUST strictly preserve:
  * Exact field names, nullable semantics, and structural hierarchies.
  * 64-bit integer precision and numeric values without floating-point truncation or conversion artifacts.
  * ISO 8601 UTC timestamp semantics and explicit provenance metadata tags.
  * Envelope, header, and payload byte-level integrity required for canonical hash computation and forensic chain verification.

### 3.3 Metadata Schema Table

| Field | Type | Constraint / Provenance Rule |
| :--- | :--- | :--- |
| `event_id` | UUID | Globally unique immutable identifier (UUIDv4 or UUIDv7) assigned at creation. |
| `event_type` | String | Must match an authoritative event name in the Section 4 Normative Event Registry. |
| `schema_version` | String | Semantic version (`MAJOR.MINOR.PATCH`) of the event contract schema (`1.0.0`). |
| `source_service` | String | Canonical identifier of the authoritative service owning the state transition. |
| `source_node_id` | String | Deterministic identifier of the originating compute node (Tier 3 ordering key). |
| `correlation_id` | UUID | End-to-end workflow or request trace identifier propagated across service boundaries. |
| `causation_id` | UUID or null | `event_id` or command identifier that directly triggered this event. |
| `occurred_at` | UTC timestamp | ISO 8601 extended UTC (`YYYY-MM-DDTHH:MM:SS.sssZ`) when the domain fact occurred. |
| `recorded_at` | UTC timestamp | ISO 8601 extended UTC timestamp when committed to the transactional outbox. |
| `timestamp_provenance` | Enum | `CLUSTER_TRUSTED` (≤ 250 ms drift), `FALLBACK_DERIVED`, or `UNTRUSTED`. `UNTRUSTED` MUST NEVER authorize compliance-sensitive transitions. |
| `logical_time` | Integer | Lamport or vector clock value (Tier 1 deterministic ordering key). |
| `source_priority` | Integer | Static node priority rank (Tier 2 deterministic ordering key). |
| `source_sequence` | Integer | Strictly monotonic per-node sequence counter (Tier 4 deterministic ordering key). |
| `aggregate_type` | String | Domain entity category (e.g., `WORK_ORDER`, `CREDENTIAL`, `ROUTE`, `LEDGER`). |
| `aggregate_id` | String | Unique identifier of the target state aggregate. |
| `aggregate_version` | Integer | Strictly monotonic version counter per `aggregate_id` used to reject stale events. |
| `idempotency_key` | String | Deterministic deduplication key scoped to the state transition (`(consumer_id, event_id)`). |
| `policy_version` | String | Active governance policy version evaluated at the time of transition. |
| `integrity_reference` | String | SHA-256 canonical envelope digest used for WORM hash-chaining and 21 CFR 11.70 binding. |
| `payload` | Object | Strongly typed event-specific body governed by Section 5 contracts. |

### 3.4 Reconciled Timing Model (v0.3.0)

The v0.3.0 timing architecture separates kernel execution compute, claim-arbitration TTL, and physical-clock trust classification into three independent clocks, eliminating physical-clock tiebreakers in favor of pure four-tier logical ordering.

#### 3.4.1 The Three Independent Clocks

| Clock | Scope | Bound | Relationship to Other Clocks |
| :--- | :--- | :--- | :--- |
| **`C_compute`** | Edge ingest to AOLK evaluation to actuation-release decision | ≤ 500 ms (p95); hard cap 800 ms | Must complete within `C_claim` window (`C_compute` ⊂ `C_claim`) |
| **`C_claim`** | Distributed job-claim token validity | 800 ms TTL | Upper bound: claim must be arbitrated before expiry; `C_claim = C_compute + 300 ms` arbitration slack |
| **`C_trust`** | Cluster clock drift tolerance for `CLUSTER_TRUSTED` | ≤ 250 ms drift | Governs whether a timestamp may be used for authorization eligibility; never a tiebreak precision |

#### 3.4.2 Resolution of Timing Invariants & Four-Tier Logical Ordering

* **500 ms vs. 800 ms:** The 800 ms TTL is a claim-validity window, not an execution budget. The kernel decides within 500 ms (`C_compute`); the claim token remains valid for up to 800 ms to cover the round-trip to the field controller and back.
* **250 ms Drift vs. Logical Ordering Tiers:** Physical clocks never order events. Event ordering is resolved strictly across four logical tiers:
  1. **Tier 1** — `logical_time` (Lamport/vector clock)
  2. **Tier 2** — `source_priority` (static node priority tier)
  3. **Tier 3** — `node_id` (deterministic node identifier)
  4. **Tier 4** — `source_sequence` (per-node monotonic counter)
  Physical-clock drift (≤ 250 ms) determines `CLUSTER_TRUSTED` vs. `FALLBACK_DERIVED` vs. `UNTRUSTED` eligibility only. If two events tie across all four logical tiers, they are marked `CONCURRENT` (EVT-012) and, per EVT-027, any dependent actuation is refused until reconciled.
* **WORM on the Critical Path (Actuate-Then-Anchor-With-Compensation):** WORM receipt does not synchronously gate actuation-release for real-time control:
  * **Actuation-release path:** `C_compute` (≤ 500 ms), fail-closed if authority or credential is invalid.
  * **WORM anchoring:** Asynchronous with a bounded durability window (≤ 2 s p99).
  * **Fail-closed hold & compensation:** If the WORM write fails before the next safe checkpoint, EVT-007 fail-closed hold engages (halting future actuation). For a single in-flight actuation already released, a compensating interlock and `INCIDENT_STATE_CHANGED` record are emitted (EVT-026).

#### 3.4.3 Summary of v0.2.0 to v0.3.0 Timing Changes

| v0.2.0 Claim | v0.3.0 Resolution |
| :--- | :--- |
| Sub-500 ms execution (unscoped) | `C_compute` ≤ 500 ms p95; `C_claim` TTL 800 ms; nested and consistent |
| Microsecond NTP tiebreakers | Retracted — physical clocks classify trust only; four logical tiers order events |
| WORM relationship to actuation | Explicitly asynchronous with bounded window + fail-closed hold on future actuation (EVT-007) + compensation (EVT-026) |
| 250 ms drift vs. microsecond precision | Reconciled: drift is an eligibility threshold, not a precision claim |
| Zero data loss | Scoped to zero acknowledged loss; ring-buffer overflow policy explicit (EVT-022) |

## 4. Normative Event Registry

The specification mandates 18 normative event types managed exclusively by designated authoritative producers across the Dispatcher AO ecosystem:

| Event Type | Authoritative Producer | Primary Governance Function |
| :--- | :--- | :--- |
| `TOKEN_STATUS_CHANGED` | Credential State Service | Tracks credential status transitions (`VALID`, `UNVERIFIABLE`, `EXPIRED`). |
| `POST_SOLVE_ATTESTATION_FAILURE` | Aurora Gate | Blocks dispatch upon post-solve credential check failure; returns work to `UNASSIGNED`. |
| `EXPIRED_PHASE_COMPLETION_ATTESTATION` | Execution Service | Records completion of a protected operational phase under the `EXPIRED` protocol. |
| `ROUTE_COMMITMENT_CANCELLED` | Dispatch State Service | Cancels authorized route commitments and initiates work-order recycling. |
| `WORK_ORDER_STATE_CHANGED` | Work-Order State Service | Governs core lifecycle states (`UNASSIGNED`, `COMMITTED`, `FROZEN`). |
| `SLA_IMPACT_ASSESSED` | Jeopardy Manager | Evaluates SLA breach probabilities against Operations Policy Engine thresholds. |
| `RESOLVE_REQUESTED` | Jeopardy Manager | Requests bounded route re-solve subject to a mandatory 10-minute debounce window. |
| `CLOCK_CONTRACT_VIOLATION` | Time Synchronization Monitor | Records drift ceiling breaches (> 250 ms), NTP rollbacks, or non-UTC emissions. |
| `POLICY_THRESHOLD_CHANGED` | Operations Policy Engine | Publishes versioned governance and SLA breach threshold updates. |
| `TRADE_REGISTRY_VERSION_CHANGED` | Trade Registry Service | Updates authoritative trade-domain phase boundaries (e.g., LOTO, refrigerant cycles). |
| `LEDGER_INTEGRITY_VIOLATION` | Ledger Chain Verifier | Triggers Tier 1 Incident Response and chain quarantine upon SHA-256 mismatch. |
| `LEDGER_VERIFICATION_COMPLETED` | Ledger Chain Verifier | Attests successful periodic or pre-export SHA-256 hash-chain audit. |
| `LEDGER_ANCHOR_STATUS_CHANGED` | Ledger Anchoring Service | Tracks WORM storage write receipts and external Merkle anchor confirmations. |
| `MANUAL_INJECTION_ACCEPTED` | Aurora Gate / Operator Console | Records two-factor e-signed manual override injection per 21 CFR 11.50/11.200. |
| `MANUAL_INJECTION_REJECTED` | Aurora Gate / Operator Console | Rejects unauthorized, conflicting, or unsigned manual override attempts. |
| `CONTRACT_VIOLATION_DETECTED` | Edge Ingestion / Schema Gate | Quarantines malformed schemas or physically implausible field telemetry (EVT-023). |
| `INCIDENT_STATE_CHANGED` | Incident Governance Service | Tracks Tier 1/Tier 2 safety incidents, fail-closed holds, and compensating interlocks. |
| `LEDGER_EXPORT_EXECUTED` | Forensic Ledger Reader (FLR) | Self-ledgers every 21 CFR 11.10(b) human-readable and electronic inspection export. |

## 5. Event Payload Contracts

Each normative event type defines a strongly typed payload contract and mandatory behavioral invariants enforced at serialization and state-transition boundaries.

### 5.1 TOKEN_STATUS_CHANGED

**Purpose:** Record a credential state transition and provide downstream consumers with authoritative status evidence.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `credential_id` | String | Credential identifier. |
| `technician_id` | String | Associated technician identifier. |
| `previous_status` | Enum or null | Prior status. |
| `current_status` | Enum | `VALID`, `UNVERIFIABLE`, or `EXPIRED`. |
| `last_successful_verification_at` | UTC timestamp or null | Time of last successful provider verification. |
| `cached_expiry` | UTC timestamp or null | Credential expiry evidence. |
| `status_reason` | String | Registered transition reason. |
| `provider_id` | String | Credential provider identifier. |
| `verification_reference` | String or null | Provider response or verification record reference. |

1. Only the Credential State Service may authoritatively publish this event.
2. A transition MUST be validated against the credential state machine before publication.
3. Repeated observations of an unchanged status MUST NOT be represented as new state transitions.
4. Consumers MUST use `aggregate_version` to reject stale updates.
5. A status event MUST NOT independently authorize a route commitment; the Aurora Gate remains authoritative for eligibility.
6. A consumer receiving an older aggregate version MUST NOT overwrite newer credential state.

### 5.2 POST_SOLVE_ATTESTATION_FAILURE

**Purpose:** Record a failed live credential check between route generation and dispatch authorization.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `route_id` | String | Affected route. |
| `technician_id` | String | Assigned technician. |
| `work_order_ids` | Array of strings | Affected work orders. |
| `credential_id` | String | Credential that failed attestation. |
| `observed_status` | Enum | Credential state observed during attestation. |
| `attestation_time` | UTC timestamp | Attestation evaluation time. |
| `failure_reason` | String | Registered failure code. |
| `route_version` | Integer | Route version evaluated. |
| `policy_version` | String | Applicable compliance policy version. |

1. The route MUST NOT transition to `DISPATCHED` after a failed required attestation.
2. Route commitment cancellation and affected work-order transitions MUST be committed through their authoritative state owners.
3. Affected eligible work orders MUST return to `UNASSIGNED`.
4. The Greedy Injector Queue MUST receive a durable, deduplicable re-entry record.
5. `TOKEN_STATUS_CHANGED` MUST be emitted when the credential state itself changes. It MUST NOT be fabricated merely because a route attestation failed.
6. The Jeopardy Manager MUST receive the failure or a durable notification referencing it for SLA assessment.
7. A global re-solve MUST occur only under authorized policy and circuit-breaker rules.

### 5.3 EXPIRED_PHASE_COMPLETION_ATTESTATION

**Purpose:** Record completion of a protected operational phase after a credential enters `EXPIRED`.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `work_order_id` | String | Affected work order. |
| `technician_id` | String | Technician performing the work. |
| `credential_id` | String | Expired credential. |
| `phase_id` | String | Registry-defined operational phase. |
| `trade_domain` | String | Applicable trade domain. |
| `registry_version` | String | Approved phase-registry version. |
| `phase_started_at` | UTC timestamp | Phase start time. |
| `phase_completed_at` | UTC timestamp | Phase completion time. |
| `completion_evidence_ref` | String | Reference to completion evidence. |
| `recredentialing_required` | Boolean | Whether successful re-credentialing is required before new dispatch. |
| `review_status` | Enum | `PENDING`, `ACCEPTED`, or `REJECTED`. |

1. The event MUST be emitted only after the authoritative Execution Service records phase completion.
2. The event MUST reference the registry version used to determine the phase boundary.
3. It MUST NOT be interpreted as proof that the expired credential was valid.
4. It MUST NOT restore dispatch eligibility.
5. Post-completion review MUST be tracked independently from the event's publication status.
6. The technician MUST remain ineligible for new assignments until the required credential checks pass.

### 5.4 ROUTE_COMMITMENT_CANCELLED

**Purpose:** Record the cancellation of an authorized route commitment and initiate recovery or re-queueing of affected work items.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `route_id` | String | Identifier of the cancelled route. |
| `route_version` | Integer | Version of the route at time of cancellation. |
| `cancellation_reason` | String | Registered cancellation reason code. |
| `triggering_event_id` | UUID | Identifier of the event or command that caused cancellation. |
| `affected_work_order_ids` | Array of strings | List of work order IDs released by the cancellation. |
| `affected_technician_ids` | Array of strings | Assigned technician IDs affected by the cancellation. |
| `recycle_batch_id` | String | Batch identifier for re-queued work orders. |

1. The cancellation MUST be committed by the authoritative Dispatch State Service.
2. Duplicate cancellation commands MUST NOT produce duplicate state transitions.
3. A cancellation MUST identify the specific event or command that caused it (`triggering_event_id`).
4. Work-order recycling MUST be separately verified against current work-order aggregate versions before re-injection into planning queues.

### 5.5 WORK_ORDER_STATE_CHANGED

**Purpose:** Record an authorized lifecycle transition for a work order (`UNASSIGNED`, `COMMITTED`, `FROZEN`) and communicate state changes across optimization, dispatch, and execution boundaries.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `work_order_id` | String | Unique work order identifier. |
| `previous_state` | Enum or null | Prior lifecycle state (`UNASSIGNED`, `COMMITTED`, `FROZEN`, or `null`). |
| `current_state` | Enum | Authoritative state after transition (`UNASSIGNED`, `COMMITTED`, or `FROZEN`). |
| `transition_reason` | String | Registered reason code for the transition. |
| `transition_authority` | String | Authoritative service or role approving the transition. |
| `route_id` | String or null | Associated route identifier, where applicable. |
| `technician_id` | String or null | Assigned technician identifier, where applicable. |
| `execution_phase_id` | String or null | Active operational phase identifier, where applicable. |

1. Only the authoritative Work-Order State Service may commit the transition and emit this event.
2. Invalid or non-conforming state transitions MUST be rejected before persistence.
3. Work items in `FROZEN` state MUST NOT be reverted to `UNASSIGNED` solely due to technician credential status changes while inside an active protected trade phase.
4. Consumers MUST enforce strict monotonic `aggregate_version` checks; out-of-order or gapped updates MUST be deferred or rejected (EVT-011).

### 5.6 SLA_IMPACT_ASSESSED

**Purpose:** Record deterministic SLA breach risk evaluation performed by the Jeopardy Manager using versioned thresholds supplied by the Operations Policy Engine.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `assessment_id` | UUID | Unique SLA assessment identifier. |
| `work_order_ids` | Array of strings | Work orders evaluated for SLA exposure. |
| `breach_probability_bps` | Integer | Calculated breach probability in basis points (0–10000). |
| `threshold_version` | String | Version of the Operations Policy Engine threshold applied. |
| `threshold_breached` | Boolean | Whether the policy threshold was exceeded. |
| `recommended_action` | Enum | `NONE`, `MONITOR`, `LOCAL_REPAIR`, or `REQUEST_RESOLVE`. |

1. Only the Jeopardy Manager may authoritatively emit this event.
2. Evaluations MUST reference an active threshold issued by `OPERATIONS_POLICY_ENGINE`; optimization-defined thresholds are prohibited (AC-SLA-003).
3. If cross-service event ordering is indeterminate, the assessment MUST record concurrent markers without fabricating causal sequence (EVT-012).

### 5.7 RESOLVE_REQUESTED

**Purpose:** Request a bounded route optimization re-solve when SLA breach risk exceeds policy limits, subject to mandatory debounce and circuit-breaker controls.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `resolve_request_id` | UUID | Unique identifier for the re-solve request. |
| `scope_zone_id` | String | Target dispatch region or scheduling partition. |
| `trigger_assessment_id` | UUID | Reference to the triggering `SLA_IMPACT_ASSESSED` event. |
| `debounce_window_sec` | Integer | Enforced cooldown period (minimum 600 seconds / 10 minutes). |
| `last_resolve_at` | UTC timestamp or null | Timestamp of most recent completed re-solve in `scope_zone_id`. |

1. A global or zone-wide re-solve MUST NOT be triggered more frequently than once per 10-minute (600 s) debounce window unless overridden by an authorized Tier-1 emergency command.
2. `FROZEN` work orders MUST be excluded from mutation during any re-solve cycle.

### 5.8 CLOCK_CONTRACT_VIOLATION

**Purpose:** Record any breach of the Time Synchronization Contract (AC-TIME-001 through AC-TIME-010), including drift ceiling exceedance (> 250 ms) or backward wall-clock jumps.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `affected_node_id` | String | Node experiencing clock synchronization or monotonicity fault. |
| `violation_type` | Enum | `DRIFT_EXCEEDED`, `CLOCK_ROLLBACK`, `NON_UTC_FORMAT`, or `BASIS_INVALIDATED`. |
| `observed_offset_ms` | Integer | Measured clock offset or step delta in milliseconds. |
| `prior_provenance` | Enum | Clock provenance prior to fault. |
| `enforced_provenance` | Enum | Demoted provenance state (`FALLBACK_DERIVED` or `UNTRUSTED`). |

1. Upon detection of a wall-clock rollback (EVT-021), the monotonic anchor basis MUST NOT be rebased backward; affected timestamps MUST be demoted to `FALLBACK_DERIVED` or `UNTRUSTED`.
2. If participating nodes exceed the 250 ms `C_trust` bound during logical tie resolution (EVT-027), dependent actuation MUST be blocked fail-closed until clock health is reconciled.

### 5.9 POLICY_THRESHOLD_CHANGED

**Purpose:** Publish an authorized, versioned update to SLA breach thresholds, debounce parameters, or compliance policy rules.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `policy_domain` | String | Governance domain (e.g., `SLA_BREACH`, `ATTESTATION_GATE`). |
| `previous_policy_version` | String or null | Superseded policy version identifier. |
| `new_policy_version` | String | Newly active monotonic policy version identifier. |
| `parameter_digest` | String | SHA-256 digest of the canonical policy rule set. |
| `effective_at` | UTC timestamp | Authoritative activation timestamp. |

1. Only `OPERATIONS_POLICY_ENGINE` may publish this event (AC-SLA-001).
2. Consumers MUST reject stale or lower-versioned policy updates via `aggregate_version` (EVT-009).

### 5.10 TRADE_REGISTRY_VERSION_CHANGED

**Purpose:** Communicate approved updates to external trade-domain operational phase boundaries (Electrical LOTO, HVAC refrigerant cycles, Plumbing pressure tests, Inspection checkpoints).

| Field | Type | Definition |
| :--- | :--- | :--- |
| `trade_domain` | String | Target trade domain identifier. |
| `registry_version` | String | Approved registry version identifier. |
| `dag_topology_hash` | String | SHA-256 digest of the topologically verified phase prerequisite DAG. |
| `approved_by` | String | Authorized compliance officer or governance authority. |

1. Phase definitions MUST be validated as a strict Directed Acyclic Graph (DAG) prior to activation.
2. If an active work order references a missing or unapproved trade phase definition, transitions MUST block fail-closed into `FROZEN` or hold state (EVT-010, AC-TRADE-001).

### 5.11 LEDGER_INTEGRITY_VIOLATION

**Purpose:** Alert governance and incident systems immediately when SHA-256 hash-chain verification detects tampering, missing sequence gaps, or corrupted canonical envelopes.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `ledger_partition_id` | String | Affected WORM ledger partition or stream identifier. |
| `corrupted_sequence_index` | Integer | First ledger sequence index exhibiting hash mismatch or gap. |
| `expected_hash` | String | Expected SHA-256 chain hash computed from predecessor link. |
| `observed_hash` | String | Actual SHA-256 hash stored on disk or returned by reader. |
| `quarantine_enforced` | Boolean | Must be `true`; confirms write-quarantine activation. |

1. Detection of any chain hash mismatch MUST immediately trigger write quarantine on the affected ledger segment and escalate a Tier-1 incident (EVT-008, EVT-024).
2. Corrupted records MUST NEVER be silently overwritten or truncated.

### 5.12 LEDGER_VERIFICATION_COMPLETED

**Purpose:** Record successful cryptographic audit of a contiguous sequence range in the WORM forensic ledger.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `verification_id` | UUID | Unique audit run identifier. |
| `sequence_start` | Integer | First verified ledger index. |
| `sequence_end` | Integer | Last verified ledger index. |
| `terminal_chain_hash` | String | Verified SHA-256 hash at `sequence_end`. |
| `records_verified_count` | Integer | Total contiguous records validated. |

1. Must only be emitted after bit-exact recomputation of every envelope hash across `[sequence_start, sequence_end]` succeeds with zero gaps.

### 5.13 LEDGER_ANCHOR_STATUS_CHANGED

**Purpose:** Track WORM storage persistence receipts and external cryptographic anchoring status for compliance custody verification.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `batch_anchor_id` | UUID | Unique identifier for the anchored record batch. |
| `sequence_range_start` | Integer | Starting ledger sequence index in batch. |
| `sequence_range_end` | Integer | Ending ledger sequence index in batch. |
| `anchor_status` | Enum | `WORM_COMMITTED`, `EXTERNALLY_ANCHORED`, `WRITE_FAILED`, or `ANCHOR_DELAYED`. |
| `merkle_root_sha256` | String | SHA-256 Merkle root of the anchored batch. |
| `external_receipt_ref` | String or null | External timestamp authority or anchor proof reference. |

1. If `anchor_status` transitions to `WRITE_FAILED` (EVT-007), fail-closed operational holds MUST engage immediately to prevent unanchored future actuations.

### 5.14 MANUAL_INJECTION_ACCEPTED

**Purpose:** Record an authorized, two-factor electronically signed manual command or override injection compliant with FDA 21 CFR 11.50, 11.70, and 11.200.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `injection_id` | UUID | Unique identifier for the manual injection operation. |
| `operator_id` | String | Unique authenticated operator credential ID (21 CFR 11.100). |
| `operator_printed_name` | String | Full human-readable name of the signer (21 CFR 11.50). |
| `signature_meaning` | String | Explicit meaning of signature (e.g., `APPROVAL`, `EMERGENCY_OVERRIDE`). |
| `signed_at` | UTC timestamp | ISO 8601 UTC timestamp of two-component authentication. |
| `target_aggregate_id` | String | Target entity bound to the electronic signature (21 CFR 11.70). |
| `command_payload_hash` | String | SHA-256 digest of the injected command parameters. |

1. Duplicate submissions carrying the identical `idempotency_key` and identical payload MUST execute once and return the committed result (EVT-004).
2. The electronic signature MUST be cryptographically bound to `target_aggregate_id` and `integrity_reference` so it cannot be excised or transferred (21 CFR 11.70).

### 5.15 MANUAL_INJECTION_REJECTED

**Purpose:** Record the immediate fail-closed rejection of a manual injection lacking valid two-factor e-signature binding, carrying conflicting payloads on a reused idempotency key, or violating gate invariants.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `attempted_injection_id` | UUID | Identifier of the rejected request. |
| `claimed_operator_id` | String or null | Operator identity presented, if any. |
| `rejection_reason` | Enum | `MISSING_ESIGNATURE`, `IDEMPOTENCY_PAYLOAD_CONFLICT`, `UNAUTHORIZED_ROLE`, or `UNTRUSTED_CLOCK`. |
| `target_aggregate_id` | String | Target entity of the rejected override. |

1. Any manual injection lacking valid Part 11 e-signature binding (EVT-028) or reusing an `idempotency_key` with a modified payload (EVT-005) MUST be rejected with zero state transition and ledgered for audit.

### 5.16 CONTRACT_VIOLATION_DETECTED

**Purpose:** Record schema deserialization failures, unsupported major versions, or physically implausible field telemetry frames quarantined at the edge ingestion gate.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `violation_id` | UUID | Unique quarantine record identifier. |
| `violation_category` | Enum | `SCHEMA_PARSE_ERROR`, `UNSUPPORTED_MAJOR_VERSION`, `SEMANTIC_SANITY_FAULT`, or `BUFFER_OVERFLOW_GAP`. |
| `source_endpoint` | String | Originating service, field bus (Modbus/BACnet), or topic. |
| `raw_frame_sha256` | String | SHA-256 digest of the quarantined raw ingress payload. |
| `diagnostic_detail` | String | Human-readable description of the violated invariant (e.g., `TEMP_BELOW_ABSOLUTE_ZERO`). |

1. Frames failing schema validation (EVT-013) or physical semantic sanity bounds (EVT-023) MUST be quarantined immediately without triggering downstream domain mutations or actuation.

### 5.17 INCIDENT_STATE_CHANGED

**Purpose:** Track lifecycle transitions of Tier-1 and Tier-2 operational safety incidents, fail-closed holds, compensating interlocks, and formal operator reconciliations.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `incident_id` | UUID | Unique safety or compliance incident identifier. |
| `severity_tier` | Enum | `TIER_1_CRITICAL` or `TIER_2_DEGRADED`. |
| `previous_incident_state` | Enum or null | Prior incident state. |
| `current_incident_state` | Enum | `OPEN`, `HOLD_ACTIVE`, `COMPENSATING_INTERLOCK_ISSUED`, `RECONCILED`, or `CLOSED`. |
| `triggering_event_id` | UUID | Event ID that initiated the incident or state transition. |
| `compensation_action_ref` | String or null | Reference to compensating interlock command if physical actuation was already in flight (EVT-026). |

1. Tier-1 incidents MUST NOT transition to `CLOSED` without an electronically signed reconciliation record confirming root-cause resolution and ledger continuity.

### 5.18 LEDGER_EXPORT_EXECUTED

**Purpose:** Record an invocation of the Forensic Ledger Reader (FLR) generating human-readable and electronic inspection copies under FDA 21 CFR 11.10(b), establishing a self-ledgered audit trail of record access and cryptographic verification.

| Field | Type | Definition |
| :--- | :--- | :--- |
| `export_id` | UUID | Unique identifier for the export execution. |
| `operator_id` | String | Authenticated identity of the operator or inspector initiating the export. |
| `signature_manifestation` | Object | Operator e-signature record (printed name, UTC timestamp, and meaning) per 21 CFR 11.50. |
| `sequence_start` | Integer | Inclusive starting ledger sequence index of the exported range. |
| `sequence_end` | Integer | Inclusive ending ledger sequence index of the exported range. |
| `query_filter_hash` | String | SHA-256 digest of the canonical query bounds and filter parameters. |
| `chain_verification_status` | Enum | `VERIFIED`, `GAP_DETECTED`, or `INTEGRITY_MISMATCH`. |
| `electronic_output_sha256` | String | SHA-256 digest of the exported canonical binary/JSON stream. |
| `human_readable_output_sha256` | String | SHA-256 digest of the rendered PDF/A-1b inspection report. |
| `exported_at` | UTC timestamp | ISO 8601 UTC timestamp when export generation completed. |

1. Only the Forensic Ledger Reader (FLR) service may authoritatively emit this event.
2. The FLR MUST complete the read-only SHA-256 hash-chain verification pass across `[sequence_start, sequence_end]` and verify external anchor receipts before emitting output files or this event.
3. If `chain_verification_status` is not `VERIFIED`, the FLR MUST emit `LEDGER_INTEGRITY_VIOLATION` alongside this record and conspicuously watermark the exported inspection artifacts.
4. This event MUST be persisted directly to the WORM forensic ledger to maintain an unbroken chain of custody for regulatory inspections (EVT-029).

## 6. Event Delivery and Idempotency

### 6.1 Delivery Semantics

* Operational transport over Apache Kafka operates strictly under **at-least-once delivery semantics**. Producers MUST NOT assume exactly-once network delivery, and consumers MUST tolerate duplicate frame arrivals without state corruption.

### 6.2 Consumer Deduplication

* Every stateful consumer MUST maintain an ACID-persisted deduplication ledger keyed by the composite tuple `(consumer_id, event_id)` committed within the same local transaction as the consumer's domain state mutation.

### 6.3 Idempotency-Key Rules

* Commands and state-mutating injections MUST supply a deterministic `idempotency_key`.
* Re-submission of an identical `idempotency_key` with a byte-identical canonical payload MUST return the original committed outcome as an idempotent no-op (EVT-001, EVT-004).
* Re-submission of an existing `idempotency_key` with a differing payload MUST be immediately rejected with `MANUAL_INJECTION_REJECTED` or `CONTRACT_VIOLATION_DETECTED` (EVT-005).

### 6.4 Retry Policy

* Transactional outbox workers and consumer retry loops MUST implement bounded exponential backoff with deterministic jitter.
* Transient broker outages MUST NOT drop committed outbox entries or alter original `occurred_at`, `logical_time`, or `source_sequence` values (EVT-006).

## 7. Ordering and Concurrency

### 7.1 Aggregate Ordering

* Every aggregate instance maintains a strictly monotonic integer `aggregate_version` starting at 1 and incrementing by exactly 1 per committed transition.
* Consumers MUST apply transitions sequentially by `aggregate_version`. Any event arriving with `version > expected_version` MUST be buffered or deferred until missing predecessor versions arrive.

### 7.2 Stale Events

* Any event received with `aggregate_version <= current_committed_version` MUST be discarded as stale without overwriting current state or emitting duplicate side effects (EVT-009, EVT-011).

### 7.3 Concurrent Events

* Cross-service causal ordering is evaluated strictly using the four-tier tuple `(logical_time, source_priority, node_id, source_sequence)`.
* If two events tie across all four logical tiers or lack sufficient causal evidence, they MUST be marked `CONCURRENT` (EVT-012) and any dependent physical actuation MUST be refused fail-closed until reconciled (EVT-027).

### 7.4 State Ownership

* **Work-Order State Service:** Sole owner of work-order lifecycle states (`UNASSIGNED`, `COMMITTED`, `FROZEN`).
* **Credential State Service:** Sole owner of technician credential states (`VALID`, `UNVERIFIABLE`, `EXPIRED`).
* **Dispatch State Service:** Sole owner of route commitments and cancellations.
* **Aurora Gate:** Sole pre-dispatch compliance and eligibility authority.
* **Operations Policy Engine:** Sole owner of SLA breach thresholds and governance policy versions.

## 8. Forensic Persistence and Chain of Custody

### 8.1 Required Persistence

* All 18 normative event types MUST be persisted in canonical serialized form to immutable Write-Once, Read-Many (WORM) forensic storage.

### 8.2 Hash-Chaining Contract

* Every record committed to the WORM ledger is cryptographically chained using SHA-256 over the canonical binary envelope and predecessor digest:
  ```text
  record_n_hash = SHA256(canonical_envelope_bytes(record_n) || record_(n-1)_hash)
  ```

### 8.3 Ledger Receipt

* Forensic custody is established only upon issuance of a signed WORM Ledger Receipt containing the sequence index, `record_n_hash`, and storage commit timestamp. Kafka broker ACKs are never accepted as proof of retention.

### 8.4 Persistence Failure

* If the WORM ledger writer fails or storage becomes unreachable, the event is routed to a durable forensic recovery queue, `LEDGER_ANCHOR_STATUS_CHANGED (WRITE_FAILED)` is emitted, and fail-closed holds halt subsequent actuations (EVT-007, EVT-019).

### 8.5 External Anchoring

* Periodic SHA-256 Merkle roots across ledger sequence ranges are anchored externally to provide independent tamper-evidence beyond local storage boundaries.

### 8.6 Forensic Ledger Reader and 21 CFR 11.10(b) Export Contract

To satisfy FDA 21 CFR 11.10(b) requirements to generate accurate and complete copies of records in both human-readable and electronic form suitable for inspection, review, and copying, v0.3.0 defines the Forensic Ledger Reader (FLR):

1. **Read-Only Cryptographic Verification Pass:** Before exporting any sequence range, the FLR recomputes the SHA-256 chain across every canonical binary envelope and verifies external anchor receipts (EVT-012 / EVT-014).
2. **Deterministic Dual-Format Emission:** Outputs both the canonical binary/JSON electronic stream and a deterministically rendered human-readable PDF/A-1b inspection report displaying full event envelopes, `timestamp_provenance`, operator e-signature manifestations (21 CFR 11.50), and chain verification status.
3. **Self-Ledgered Export Audit Trail (EVT-029):** Every FLR export execution emits a mandatory `LEDGER_EXPORT_EXECUTED` event (Section 5.18) back into the WORM ledger, recording inspector/operator identity, query bounds, output SHA-256 digest, and UTC timestamp.

## 9. Schema Versioning and Compatibility

### 9.1 Version Format

* All schemas adhere strictly to Semantic Versioning 2.0.0 (`MAJOR.MINOR.PATCH`).

### 9.2 Compatibility Rules

* **PATCH:** Clarifications or documentation fixes with zero wire-format impact.
* **MINOR:** Backward-compatible additions of optional nullable fields; existing consumers ignore unknown optional fields without failure.
* **MAJOR:** Breaking structural, semantic, or enum changes. Events carrying an unsupported `MAJOR` version MUST be rejected at wire deserialization and quarantined as `CONTRACT_VIOLATION_DETECTED` (EVT-013).

### 9.3 Deprecation

* Deprecated fields or event types MUST remain supported for at least one full `MINOR` release cycle with explicit governance notice before removal in a subsequent `MAJOR` version.

## 10. Security and Authorization

* **Transport & Identity Authentication:** All service-to-broker and inter-zone conduits MUST enforce mutual TLS (mTLS 1.3) or SASL/SCRAM with fine-grained RBAC ACLs. A valid schema does not imply producer authorization.
* **Hardware Root of Trust & Enclave Signatures:** Edge enclaves and high-security compliance boundaries MUST sign event integrity references using keys protected by TPM 2.0 or Hardware Security Modules (HSMs) aligned to IEC 62443 Zones 0–3 segmentation.
* **Two-Component Electronic Signatures:** Manual overrides and regulatory approvals require two-component authentication (unique ID + password/token) bound cryptographically to the record per 21 CFR 11.50, 11.70, and 11.200(a).

## 11. Failure and Recovery Matrix

| Failure Mode | Immediate Fail-Closed Containment | Deterministic Recovery Condition |
| :--- | :--- | :--- |
| **Kafka Broker Unreachable** | Local ACID outbox retains records; edge ingress buffers to 50-item ring + SQLite WAL (EVT-006, EVT-022). | Outbox worker drains backlog idempotently in sequence order upon broker reconnection. |
| **WORM Ledger Write Failure** | Fail-closed hold halts future actuation (EVT-007); compensating interlock emitted for in-flight actuation (EVT-026). | Standby writer validates SHA-256 chain continuity (EVT-024) and flushes recovery queue before releasing hold. |
| **Cluster Clock Drift > 250 ms or NTP Rollback** | Node demotes timestamps to `FALLBACK_DERIVED` or `UNTRUSTED`; compliance transitions blocked (EVT-021, EVT-027). | Synchronization restored within ≤ 250 ms; reconciliation record emitted without rewriting history (AC-TIME-009). |
| **WAN Split-Brain Partition** | Claim arbitration resolved by 4-tier logical key; losing node enters `DEGRADED_SAFE` with actuation blocked (EVT-020). | Partition heals; losing node reconciles state via `aggregate_version` and WORM anchor. |
| **SHA-256 Chain Mismatch** | `LEDGER_INTEGRITY_VIOLATION` emitted; affected ledger partition write-quarantined; Tier-1 incident opened (EVT-008). | Forensic restoration from verified external anchor snapshot and signed Tier-1 incident sign-off. |

## 12. Acceptance Tests

### 12.1 Acceptance Test Matrix Overview

Conformance to this contract is enforced by a 29-vector automated test suite (`EVT-001` through `EVT-029`) executed in CI/CD pipelines. Failure of any single vector blocks binary promotion and deployment.

### 12.2 Detailed Test Vectors (EVT-001 through EVT-018)

| Vector | Normative Event / Domain | Fault / Edge Scenario | Deterministic Kernel Outcome |
| :--- | :--- | :--- | :--- |
| **EVT-001** | `TOKEN_STATUS_CHANGED` | Duplicate message delivery | Idempotent no-op; `aggregate_version` unchanged |
| **EVT-002** | `POST_SOLVE_ATTESTATION_FAILURE` | Credential expires pre-dispatch | Dispatch blocked; work returned to `UNASSIGNED`; recovery queued |
| **EVT-003** | `EXPIRED_PHASE_COMPLETION` | Credential expires mid-protected phase | Protected phase allowed to complete; new routes blocked |
| **EVT-004** | `MANUAL_INJECTION_ACCEPTED` | Duplicate manual injection key + identical payload | Single logical execution; returns committed result |
| **EVT-005** | `MANUAL_INJECTION_REJECTED` | Same idempotency key, conflicting payload | Immediate rejection; audit trace emitted |
| **EVT-006** | `WORK_ORDER_STATE_CHANGED` | Kafka broker down post-local commit | Held in ACID outbox; retried on recovery with zero duplicate effects |
| **EVT-007** | `LEDGER_ANCHOR_STATUS_CHANGED` | WORM storage write failure | Evidence queued for recovery; fail-closed hold halts future actuation |
| **EVT-008** | `LEDGER_INTEGRITY_VIOLATION` | SHA-256 chain hash mismatch | Violation emitted; write quarantine triggered; Tier-1 escalation |
| **EVT-009** | `POLICY_THRESHOLD_CHANGED` | Stale policy threshold event arrives late | Rejected/discarded; newer policy version protected |
| **EVT-010** | `TRADE_REGISTRY_VERSION_CHANGED` | Missing or unapproved trade phase definition | Unsafe phase transitions blocked fail-closed |
| **EVT-011** | `WORK_ORDER_STATE_CHANGED` | Out-of-order or gapped aggregate events | Stale/gapped state blocked from overwriting committed aggregate |
| **EVT-012** | `SLA_IMPACT_ASSESSED` | Indeterminate cross-service event order | Marked `CONCURRENT`; no false causal sequence fabricated |
| **EVT-013** | `CONTRACT_VIOLATION_DETECTED` | Malformed payload or unsupported major schema | Quarantined at ingestion gate; zero domain state mutation |
| **EVT-014** | `LEDGER_ANCHOR_STATUS_CHANGED` | Kafka ACK received without WORM receipt | Compliance retention withheld until explicit WORM receipt lands |
| **EVT-015** | `RESOLVE_REQUESTED` | Rapid repeated SLA breach alerts within 10 min | Debounced; duplicate global re-solve suppressed within 600 s window |
| **EVT-016** | `ROUTE_COMMITMENT_CANCELLED` | Duplicate route cancellation command | Idempotent; work orders recycled once after version check |
| **EVT-017** | `LEDGER_VERIFICATION_COMPLETED` | End-to-end binary vs. JSON hash comparison | Byte-exact canonical digest equivalence verified |
| **EVT-018** | `CLOCK_CONTRACT_VIOLATION` | Event emitted with `UNTRUSTED` timestamp | Compliance transition refused; service enters degraded-safe mode |

### 12.3 Automated Conformance Execution Rules

* All 29 vectors (`EVT-001` through `EVT-029`) MUST execute deterministically inside an automated fault-injection harness on every release candidate build.
* Any non-deterministic race, unhandled exception, or invariant breach automatically fails the CI/CD promotion gate.

### 12.4 Extended Acceptance Tests: EVT-019 through EVT-029 (Compound-Fault, Adversarial & Part 11 Vectors)

All vectors in `EVT-019` through `EVT-029` are promotion-blocking in CI/CD pipelines alongside `EVT-001` through `EVT-018`.

| Test Vector | Normative Event / Domain | Fault / Edge Scenario | Deterministic Kernel Outcome |
| :--- | :--- | :--- | :--- |
| **EVT-019** | `DUAL_PERSISTENCE_FAILURE` | Broker down (EVT-006 class) and WORM write failure (EVT-007 class) simultaneously | Fail-closed hold; actuation release blocked; local WAL retains frame; Tier-1 escalation emitted; no partial commit acknowledged |
| **EVT-020** | `SPLIT_BRAIN_CLAIM` | Two edge nodes both assert `CLUSTER_TRUSTED` during WAN partition; both attempt job-claim | Single claim wins by ordering tuple; loser transitions `DEGRADED_SAFE`; actuation on losing node blocked pending reconciliation; duplicate actuation prevented by `idempotency_key` |
| **EVT-021** | `CLOCK_ROLLBACK` | Wall clock jumps backward after NTP resync while `FALLBACK_DERIVED` monotonic anchor active | Monotonic basis never rebased backward; rollback event itself ledgered; any event carrying rolled-back wall time demoted to `FALLBACK_DERIVED` |
| **EVT-022** | `BUFFER_OVERFLOW_POLICY` | Ingress rate exceeds 50-item ring buffer during broker blackout | Policy-enforced overflow: either drop-oldest-with-gap-marker (lossy, ledgered) or backpressure signal to field controller; never silent drop; overflow event emitted |
| **EVT-023** | `SEMANTIC_INGRESS_FAULT` | Modbus/BACnet frame parses to schema-valid but physically implausible value (e.g., temp -300 °C) | Semantic sanity gate rejects; quarantined as `CONTRACT_VIOLATION` (EVT-013 class); no actuation; audit trace emitted |
| **EVT-024** | `WORM_WRITER_HA_FAILOVER` | Primary WORM ledger writer dies mid-commit; standby takes over | In-flight commit either fully lands or fully aborts (no torn record); standby validates SHA-256 chain continuity before accepting writes; gap triggers chain-quarantine if continuity unproven |
| **EVT-025** | `EDGE_NODE_FAILOVER` | Active edge node crashes; standby promoted | Standby resumes from last ACID outbox + WORM anchor; unacknowledged frames replayed idempotently; `aggregate_version` monotonicity preserved |
| **EVT-026** | `ACTUATION_AUTHORITY_REVOKED` | Actuation released, then upstream authority (credential/policy) revoked before physical confirmation | Compensating interlock emitted; if physically irreversible, `INCIDENT_STATE_CHANGED` opened + forensic record anchored; no silent rollback claim |
| **EVT-027** | `NTP_TIEBREAK_INCONSISTENT` | Ordering tuple requires tiebreak, but participating nodes exceed 250 ms drift bound | Tiebreak refused; events marked concurrent (EVT-012 class); no false causal order; escalation emitted to reconcile clock health before any dependent actuation |
| **EVT-028** | `MANUAL_OVERRIDE_ESIGNATURE` | Human `MANUAL_INJECTION_ACCEPTED` lacking valid Part 11 e-signature binding | Rejected at credential gate; e-sig absence ledgered; no state transition; aligns to 21 CFR 11.50–11.100 |
| **EVT-029** | `LEDGER_EXPORT_EXECUTED` | Forensic Ledger Reader invoked for 21 CFR 11.10(b) inspection copy generation | SHA-256 chain verified prior to export; human-readable and electronic copies generated deterministically; export action self-ledgered with output digest |

## 13. Traceability to Companion Contracts

### 13.1 Normative Acceptance Criteria Cross-Reference Matrix

| Companion Contract | Criteria / Interface Scope | Bound Event Contract Sections & Vectors |
| :--- | :--- | :--- |
| `System_Constraints_Interface.md` | `AC-TIME-001` through `AC-TIME-010` | Sections 3.1, 3.4, 5.8, 7.3 // `EVT-012, EVT-018, EVT-020, EVT-021, EVT-027` |
| `System_Constraints_Interface.md` | `AC-SLA-001` through `AC-SLA-003` | Sections 5.6, 5.7, 5.9, 7.4 // `EVT-009, EVT-015` |
| `System_Constraints_Interface.md` | `AC-TRADE-001` through `AC-TRADE-004` | Sections 5.3, 5.5, 5.10 // `EVT-003, EVT-010` |
| `System_Constraints_Interface.md` | `AC-LEDGER-001` and Custody Contracts | Sections 2.1, 5.11–5.13, 5.18, 8.1–8.6 // `EVT-007, EVT-008, EVT-014, EVT-019, EVT-024, EVT-029` |
| `ICD-DAO-SUB-001` (`dao_runtime_api.h`) | 16 MB Zero-Heap Enclave & SPSC Telemetry Ring | Sections 3.2, 3.4.1, 5.16, 10 // `EVT-013, EVT-022, EVT-023` |

### 13.2 Conflict Resolution Protocol

In the event of any textual ambiguity across companion specifications, precedence is resolved strictly in the following hierarchy: (1) Physical and cryptographic fail-closed safety invariants; (2) `System_Constraints_Interface.md` normative acceptance criteria; (3) This Event Contract Schema (`DOC-SPEC-003`); (4) Service-specific implementation guides. Any unresolved conflict MUST halt state progression and trigger `INCIDENT_STATE_CHANGED` until adjudicated by architecture governance.

### 13.3 FDA 21 CFR Part 11 Traceability Matrix

Maps each applicable FDA 21 CFR Part 11 clause and adjacent IEC 62443 control to the required Dispatcher AO control, implementing component, and verifying EVT conformance vector (forming the GAMP 5 Category 4/5 validation spine).

| CFR 11 Clause | Requirement | Dispatcher AO Control | Component | Verifying EVT |
| :--- | :--- | :--- | :--- | :--- |
| **11.10(a)** | Validation of systems | CI-bound conformance matrix gates all promotion | EVT-001–029 CI pipeline | All vectors (EVT-001–029) |
| **11.10(b)** | Accurate, complete copies (human-readable + electronic) | WORM ledger export path with canonical serialization and self-ledgered audit trail | Forensic Ledger Reader (FLR) + envelope schema | EVT-017, EVT-024, EVT-029 |
| **11.10(c)** | Record protection / retention | Immutable WORM custody receipt; Kafka ACK not treated as proof | WORM Forensic Ledger Writer | EVT-007, EVT-008, EVT-014, EVT-019 |
| **11.10(d)** | Access limited to authorized individuals | Credential state machine + Aurora Gate | Credential SM / Aurora Gate | EVT-002, EVT-003, EVT-028 |
| **11.10(e)** | Secure, computer-generated, time-stamped audit trails; cannot obscure prior records | SHA-256 hash-chaining; append-only; quarantine on mutation | WORM ledger + chain verifier | EVT-008, EVT-011, EVT-021 |
| **11.10(f)** | Operational checks enforced in sequence | Prerequisite DAG guards | AOLK DAG guard | EVT-010, EVT-003 |
| **11.10(g)** | Authority checks | Core Authority Invariant; token TTL claim arbitration | AOLS claim arbiter | EVT-020, EVT-026 |
| **11.10(h)** | Device/input checks | Semantic sanity gate on field ingress | Edge ingestion validator | EVT-023, EVT-013 |
| **11.10(i)** | Training documentation | Process SOP dependency (outside kernel binary scope) | QMS Validation SOP Package | Procedural Validation Gate |
| **11.10(j)** | Written policies for e-signature accountability | Process SOP dependency (outside kernel binary scope) | QMS Validation SOP Package | Procedural Validation Gate |
| **11.10(k)** | Documentation control | Schema-versioned envelopes; `policy_version` pinning | Envelope + policy registry | EVT-009, EVT-013 |
| **11.50** | Signature manifestation (name, date/time, meaning) | E-signature binding on manual injection | Credential SM (e-sig mode) | EVT-028 |
| **11.70** | Signature/record linking (cannot be excised/copied) | E-sig cryptographically bound to `aggregate_id` + `integrity_reference` | WORM ledger binding | EVT-028, EVT-008 |
| **11.100** | Unique signature per individual | Per-operator credential identity | Credential SM | EVT-028 |
| **11.200(a)** | Two-component e-sig (ID + password) at signing | Two-factor gate on manual injection | Credential SM | EVT-028 |
| **11.300** | Identity/password controls (uniqueness, revocation, lockout) | `TOKEN_STATUS_CHANGED` lifecycle | Credential SM | EVT-001, EVT-002 |
| **IEC 62443** | Adjacent OT security: Network segmentation, zone/conduit isolation | Zones 0–3 opto-isolated/VLAN segmentation, default-deny enclave, TPM 2.0 keys | Edge Enclave + mTLS 1.3 Conduit | EVT-020, EVT-023 |

## 14. Canonical Conformance Statement

An implementation, edge runtime enclave, or service integration is conformant with the **Dispatcher Event Contract Schema (DOC-SPEC-003, Schema v1.0.0, Architecture Baseline v0.3.0)** if and only if:

1. It enforces the Minimal Computational Eloquence (MCE) authority boundary, emitting only validated facts committed via atomic local state and transactional outbox durability (Section 2.1).
2. Every emitted event strictly populates the Canonical Event Envelope (Section 3.3), adheres to ISO 8601 UTC representation, enforces explicit timestamp provenance (`CLUSTER_TRUSTED`, `FALLBACK_DERIVED`, `UNTRUSTED`), and resolves cross-service ordering strictly via the four-tier logical ordering tuple without physical-clock tiebreakers (Section 3.4).
3. It implements all applicable Normative Event Payload Contracts (Sections 5.1 through 5.18) with exact wire-level semantic preservation and strict `aggregate_version` monotonicity.
4. It decouples operational Kafka delivery from immutable WORM forensic persistence, maintains unbroken SHA-256 hash-chaining, and supports self-ledgered dual-format inspection export via the Forensic Ledger Reader (Section 8.6).
5. It passes 100% of the 29 automated promotion-blocking acceptance vectors (`EVT-001` through `EVT-029`) without exception (Section 12).

---

© 2026 Nascent Labs and Technologies, LLC. All rights reserved. Form, Fit, and Function (FFF) Interface Specification aligned to `ICD-DAO-SUB-001`.
