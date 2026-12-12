/**
 * @file dao_runtime_api.h
 * @brief Deterministic C-ABI Interface Control Document (ICD) for Dispatcher AO Enclave Runtime
 * @version 0.3.0-icd-enclave
 * @author Jesse Caine Brocius (Nascent Labs & Technologies, LLC)
 * @copyright Copyright (c) 2026 Nascent Labs & Technologies, LLC. All Rights Reserved.
 *
 * PROPRIETARY & RESTRICTED RIGHTS NOTICE (DFARS 252.227-7013 / 252.227-7014 / 252.227-7017)
 * Technical Data and Computer Software delivered under Limited / Restricted Rights.
 * See docs/DFARS_DATA_RIGHTS.md for granular component assertions.
 */

#ifndef DAO_RUNTIME_API_H
#define DAO_RUNTIME_API_H

/* Requires C99 or later for standard fixed-width integer types. */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Symbol Export & Calling Convention Macros
 * ========================================================================= */
#if defined(_WIN32) || defined(__CYGWIN__)
  #ifdef DAO_RUNTIME_BUILD_DLL
    #define DAO_API __declspec(dllexport)
  #else
    #define DAO_API __declspec(dllimport)
  #endif
  #define DAO_CALL __cdecl
#elif defined(__GNUC__) && (__GNUC__ >= 4)
  #define DAO_API __attribute__((visibility("default")))
  #define DAO_CALL
#else
  #define DAO_API
  #define DAO_CALL
#endif

/* =========================================================================
 * ABI Version & Deterministic Constants
 * ========================================================================= */
#define DAO_ICD_VERSION_MAJOR 0u
#define DAO_ICD_VERSION_MINOR 3u
#define DAO_ICD_VERSION_PATCH 0u

#define DAO_MAX_NODES         150u
#define DAO_HASH_BYTES        32u
#define DAO_TELEMETRY_BYTES   80u

/* =========================================================================
 * Deterministic Status Codes
 * ========================================================================= */
typedef enum dao_status_t {
    DAO_OK                     =  0,
    DAO_ERR_NULL_POINTER       = -1,
    DAO_ERR_INVALID_ARGUMENT   = -2,
    DAO_ERR_BUFFER_TOO_SMALL   = -3,
    DAO_ERR_CAPACITY_EXCEEDED  = -4,
    DAO_ERR_EPOCH_MISMATCH     = -5,
    DAO_ERR_INVARIANT_VIOLATED = -6,
    DAO_ERR_ATTESTATION_FAILED = -7,
    DAO_ERR_ENCLAVE_HALTED     = -8
} dao_status_t;

/* =========================================================================
 * Opaque Enclave Handle & POD Data Structures
 * ========================================================================= */
typedef struct dao_enclave_ctx dao_enclave_ctx_t;

/**
 * @brief Node state descriptor (cache-line aligned POD, zero pointers).
 */
typedef struct dao_node_state_t {
    uint32_t node_id;
    uint32_t capability_mask;
    uint64_t last_epoch_tick;
    int32_t  thermal_headroom_c;
    uint32_t load_factor_ppm;      /* 0 to 1,000,000 parts-per-million */
    uint8_t  active_flag;
    uint8_t  reserved[7];
} dao_node_state_t;

/**
 * @brief Dispatch event frame ingested across the C-ABI boundary.
 */
typedef struct dao_dispatch_event_t {
    uint64_t event_id;
    uint64_t epoch_timestamp_us;
    uint32_t required_capability;
    uint32_t priority_weight;
    uint32_t estimated_duration_s;
    uint32_t assigned_node_id;     /* Output populated by kernel on commit */
    uint8_t  causal_sha256[DAO_HASH_BYTES];
} dao_dispatch_event_t;

/**
 * @brief Cryptographic attestation & ledger state snapshot.
 */
typedef struct dao_enclave_telemetry_t {
    uint64_t current_epoch;
    uint32_t active_node_count;
    uint32_t pending_event_count;
    uint8_t  state_root_sha256[DAO_HASH_BYTES];
    uint8_t  prev_root_sha256[DAO_HASH_BYTES];
} dao_enclave_telemetry_t;

#if defined(__cplusplus) && __cplusplus >= 201103L
static_assert(sizeof(dao_enclave_telemetry_t) == DAO_TELEMETRY_BYTES,
              "dao_enclave_telemetry_t size must match DAO_TELEMETRY_BYTES");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(dao_enclave_telemetry_t) == DAO_TELEMETRY_BYTES,
               "dao_enclave_telemetry_t size must match DAO_TELEMETRY_BYTES");
#endif

/* =========================================================================
 * Enclave Lifecycle & Deterministic Execution Entry Points
 * ========================================================================= */

/**
 * @brief Returns the required caller-allocated arena size (in bytes) for an
 *        enclave instance supporting up to @p max_nodes. Enables zero-malloc
 *        static memory provisioning in no_std / embedded hosts.
 */
DAO_API size_t DAO_CALL dao_enclave_required_arena_bytes(uint32_t max_nodes);

/**
 * @brief Initializes a deterministic Dispatcher AO enclave inside a caller-owned
 *        memory buffer.
 *
 * @param arena_buf    Caller-owned aligned memory buffer.
 * @param arena_bytes  Size of @p arena_buf in bytes.
 * @param max_nodes    Maximum node capacity (1 .. DAO_MAX_NODES).
 * @param out_ctx      Receives initialized opaque context pointer.
 */
DAO_API dao_status_t DAO_CALL dao_enclave_init(
    void*               arena_buf,
    size_t              arena_bytes,
    uint32_t            max_nodes,
    dao_enclave_ctx_t** out_ctx
);

/**
 * @brief Registers or updates a technician/asset node state inside the enclave.
 */
DAO_API dao_status_t DAO_CALL dao_enclave_upsert_node(
    dao_enclave_ctx_t*      ctx,
    const dao_node_state_t* state
);

/**
 * @brief Evaluates and commits a dispatch event against active node invariants.
 *        Populates @c event->assigned_node_id and advances the SHA-256 state root.
 */
DAO_API dao_status_t DAO_CALL dao_enclave_schedule_event(
    dao_enclave_ctx_t*    ctx,
    dao_dispatch_event_t* event
);

/**
 * @brief Advances the deterministic epoch clock and verifies conservation invariants.
 */
DAO_API dao_status_t DAO_CALL dao_enclave_step_epoch(
    dao_enclave_ctx_t* ctx,
    uint64_t           next_epoch_tick
);

/**
 * @brief Exports the current cryptographic state root and enclave counters.
 */
DAO_API dao_status_t DAO_CALL dao_enclave_get_telemetry(
    const dao_enclave_ctx_t* ctx,
    dao_enclave_telemetry_t* out_telemetry
);

/**
 * @brief Zeroizes sensitive enclave state within the caller-owned arena.
 */
DAO_API dao_status_t DAO_CALL dao_enclave_zeroize(
    dao_enclave_ctx_t* ctx
);

#ifdef __cplusplus
}
#endif

#endif /* DAO_RUNTIME_API_H */
