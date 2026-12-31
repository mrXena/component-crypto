# component-crypto

<p align="left">
  <a href="https://github.com/mrXena/component-crypto/stargazers"><img src="https://img.shields.io/github/stars/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Stars" alt="GitHub stars"></a>
  <a href="https://github.com/mrXena/component-crypto/network/members"><img src="https://img.shields.io/github/forks/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Forks" alt="GitHub forks"></a>
  <a href="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml"><img src="https://img.shields.io/github/actions/workflow/status/mrXena/component-crypto/ci.yml?branch=main&style=flat-square&label=CI" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-Apache--2.0-blue?style=flat-square" alt="License"></a>
  <img src="https://img.shields.io/badge/Language-C99-00599C?style=flat-square" alt="Language">
  <img src="https://img.shields.io/badge/Python-3.11+-3776AB?style=flat-square&logo=python&logoColor=white" alt="Python">
</p>

[简体中文](README.md) | English

**component-crypto** is an optional pure-software cryptography component for [mrX](https://github.com/mrXena/mrX). It has no platform hardware dependencies and provides SHA-256, HMAC-SHA-256, NIST P-256 (secp256r1) curve operations, and ECDSA P-256 verification.

## Architecture Overview

```text
  +-------------------------------------------------------------------+
  |           Your Application (<mrX/components/crypto/...>)          |
  +---------------------------------+---------------------------------+
                                    | Include submodule headers
                                    v
  +-------------------------------------------------------------------+
  |             component-crypto (installed to components/)           |
  |  +-----------------------------+-------------------------------+  |
  |  | sha/                        | ecc/                          |  |
  |  | HMAC-SHA-256 -> SHA-256     | ECDSA P-256 verify -> P-256   |  |
  |  +-----------------------------+-------------------------------+  |
  +-------------------------------------------------------------------+
                                    ^
                                    | Enable via Kconfig (mr_config.h)
  +-------------------------------------------------------------------+
  |          Pure C99 (no hardware dependency, no global state)       |
  +-------------------------------------------------------------------+
```

## Key Features

- **Fine-Grained Kconfig Selection**: All algorithms default to off so you can compile only what you need (e.g., SHA-256 alone).
- **Pure Software & Portable**: Zero hardware or OS dependencies; runs identically on MCUs and PC hosts (`platform-windows`).
- **Hashing & MAC**: One-shot and streaming (`init` / `update` / `final`) SHA-256 and HMAC-SHA-256 APIs.
- **ECC & Signature Verification**: NIST P-256 scalar modular arithmetic, point validation, scalar multiplication, point addition, and raw `r/s` ECDSA P-256 verification.

## Directory Structure

```text
component-crypto/
├── include/Kconfig  # Feature switches
├── include/sha/     # SHA-256 and HMAC-SHA-256 headers
├── include/ecc/     # P-256 and ECDSA P-256 headers
├── src/sha/         # Hash and MAC implementations
├── src/ecc/         # Curve arithmetic and verification implementations
├── documents/       # Documentation index
├── tests/vectors.c  # Standard test vectors
├── ci/run.py        # Local verification runner
└── package.toml     # Install manifest (package crypto)
```

## Quick Start

- **Prerequisites**: Python 3.11+, Git, and an initialized `mrX` workspace.
- **Working directory**: Run steps 1–3 from the **`mrX/` root directory**.

### 1. Install Host Tool Dependencies

```bash
python -m pip install -r scripts/requirements.txt
```

### 2. Install the Crypto Package

```bash
python scripts package install https://github.com/mrXena/component-crypto.git --ref main
```

> For reproducible team projects, declare it in `packages.toml` (replace `main` with a verified commit SHA) and run `python scripts package sync`:
>
> ```toml
> [packages]
> crypto = { git = "https://github.com/mrXena/component-crypto.git", ref = "main" }
> ```

### 3. Enable Algorithms in Kconfig

```bash
python scripts kconfig
```

Under `Crypto: Cryptographic algorithms`, enable `Use crypto`, then select the algorithms you need (all default to `n`):

| Option | Type | Default | Description |
|:---|:---|:---|:---|
| `MR_USE_COMPONENT_CRYPTO` | bool | n | Crypto master switch |
| `MR_USE_COMPONENT_CRYPTO_SHA256` | bool | n | Enable SHA-256 digest computation |
| `MR_USE_COMPONENT_CRYPTO_HMAC_SHA256` | bool | n | Enable HMAC-SHA-256 (auto-selects SHA-256) |
| `MR_USE_COMPONENT_CRYPTO_P256` | bool | n | Enable NIST P-256 (secp256r1) primitives |
| `MR_USE_COMPONENT_CRYPTO_ECDSA_P256` | bool | n | Enable ECDSA P-256 verification (auto-selects P-256) |

### 4. Add to Your Build

- **CMake**: `mrX::mrx` automatically collects sources under `components/crypto/`.
- **Manual / IDE**: Recursively add `.c` files under `components/crypto/` and ensure `<mrX>/include` is in your include paths.

### 5. Call from Your Application

Component headers are not included automatically by `<mrX.h>`; include the submodule headers you need explicitly.

**SHA-256**:

```c
#include <mrX/components/crypto/sha/mr_sha256.h>

/* Output buffer: 32 bytes */
mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];

/* Option 1: One-shot */
mr_sha256(msg, msg_size, digest);

/* Option 2: Streaming (for large buffers or chunked data) */
mr_sha256_t sha_ctx;
mr_sha256_init(&sha_ctx);
mr_sha256_update(&sha_ctx, header, header_size);
mr_sha256_update(&sha_ctx, payload, payload_size);
/* Writes digest and zeros context */
mr_sha256_final(&sha_ctx, digest);
```

**HMAC-SHA-256**:

```c
#include <mrX/components/crypto/sha/mr_hmac_sha256.h>

/* Authentication tag buffer: 32 bytes */
mr_uint8_t auth[MR_SHA256_DIGEST_SIZE];

/* Option 1: One-shot */
mr_hmac_sha256(key, key_size, msg, msg_size, auth);

/* Option 2: Streaming */
mr_hmac_sha256_t hmac_ctx;
mr_hmac_sha256_init(&hmac_ctx, key, key_size);
mr_hmac_sha256_update(&hmac_ctx, header, header_size);
mr_hmac_sha256_update(&hmac_ctx, payload, payload_size);
/* Writes tag and zeros context */
mr_hmac_sha256_final(&hmac_ctx, auth);
```

**ECDSA P-256 verification** (takes a precomputed 32-byte digest; returns `MR_TRUE` if valid):

```c
#include <mrX/components/crypto/sha/mr_sha256.h>
#include <mrX/components/crypto/ecc/mr_ecdsa_p256.h>

mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];
/* Large workspace: prefer static allocation */
static mr_ecdsa_p256_t ecdsa;
/* 32B x, 32B y (raw big-endian, no 0x04 prefix) */
mr_p256_public_key_t public_key = { /* ... */ };
/* 32B r, 32B s (fixed-width big-endian) */
mr_ecdsa_p256_signature_t signature = { /* ... */ };

/* 1. Compute the 32-byte SHA-256 digest of the message */
mr_sha256(message, message_size, digest);

/* 2. Verify raw r/s signature against the public key and digest */
if (!mr_ecdsa_p256_verify(&ecdsa, &public_key, digest, &signature)) {
    /* Invalid public key, out-of-range r/s, or signature mismatch */
}
```

## API Reference

| Group | API | Description |
|:---|:---|:---|
| SHA-256 | `mr_sha256_init(sha256)` | Initialize streaming SHA-256 context |
| SHA-256 | `mr_sha256_update(sha256, data, size)` | Feed input bytes |
| SHA-256 | `mr_sha256_final(sha256, digest)` | Output 32-byte digest and zero context |
| SHA-256 | `mr_sha256(data, size, digest)` | One-shot SHA-256 |
| HMAC-SHA-256 | `mr_hmac_sha256_init(hmac, key, key_size)` | Initialize HMAC context with key |
| HMAC-SHA-256 | `mr_hmac_sha256_update(hmac, data, size)` | Feed message bytes |
| HMAC-SHA-256 | `mr_hmac_sha256_final(hmac, auth)` | Output 32-byte MAC and zero context |
| HMAC-SHA-256 | `mr_hmac_sha256(key, key_size, data, size, auth)` | One-shot HMAC-SHA-256 |
| P-256 | `mr_p256_value_from_be(value, bytes)` | Load 256-bit value from 32-byte big-endian input |
| P-256 | `mr_p256_scalar_valid(scalar)` | Check scalar is in `[1, n-1]` |
| P-256 | `mr_p256_scalar_reduce(scalar)` | Reduce scalar modulo curve order `n` |
| P-256 | `mr_p256_scalar_inv(p256, out, scalar)` | Modular inverse of scalar |
| P-256 | `mr_p256_scalar_mul(p256, out, a, b)` | Modular product of scalars |
| P-256 | `mr_p256_point_from_public(point, public_key)` | Load public key coordinates into affine point |
| P-256 | `mr_p256_point_valid(p256, point)` | Verify point is on P-256 and not at infinity |
| P-256 | `mr_p256_point_mul_generator(p256, out, scalar)` | Compute `scalar * G` |
| P-256 | `mr_p256_point_mul(p256, out, point, scalar)` | Compute `scalar * point` |
| P-256 | `mr_p256_point_add(p256, out, a, b)` | Add two curve points |
| ECDSA P-256 | `mr_ecdsa_p256_verify(ecdsa, public_key, digest, signature)` | Verify raw `r/s` signature over 32-byte digest |

## Semantics & Limitations

- **Raw key and signature format**: `mr_p256_public_key_t` stores raw 32-byte big-endian `x` and `y` (no SEC1 `0x04` prefix); `mr_ecdsa_p256_signature_t` stores fixed 32-byte big-endian `r` and `s`. PEM, DER, X.509 parsing, RNG, key generation, signing, and key exchange are out of scope.
- **Workspace zeroing & stack size**: `mr_sha256_final()`, `mr_hmac_sha256_final()`, and `mr_ecdsa_p256_verify()` zero their workspace before returning; re-initialize before reuse. `mr_p256_t` and `mr_ecdsa_p256_t` are large—prefer static or heap allocation on small stacks.
- **Side-channel note**: P-256 scalar multiplication is **not constant-time** and should not be used with secret private keys without dedicated side-channel review.
- **Empty inputs & concurrency**: SHA-256 and HMAC-SHA-256 accept `MR_NULL` when length is `0`. No mutable global state exists; separate contexts are safe to use concurrently, while a single context must not be shared without locking.

## Troubleshooting

- **Missing headers**: Verify `include/mrX/components/crypto/` exists and `<mrX>/include` is on your include path.
- **Undefined symbols**: Check both `MR_USE_COMPONENT_CRYPTO` and the algorithm switch in `mr_config.h`; manual builds must also add `.c` files under `components/crypto/`.
- **Uninstall**: Run `python scripts package uninstall crypto`, then rerun `python scripts kconfig`.

## Local Verification & CI

Run from this repository root with `mrX` checked out at `../mrX` and MinGW-w64 GCC installed. `tests/vectors.c` verifies known test vectors and `sha256-only` checks the minimal configuration.

```bash
python -m pip install -r ../mrX/scripts/requirements.txt
python ci/run.py --list
python ci/run.py --mrx ../mrX --job win64
```

## Documentation Navigation

| Category | Documents | Description |
|:---|:---|:---|
| **Component Docs** | [Docs Index](documents/README.md) · [API Reference](#api-reference) · [Semantics & Limitations](#semantics--limitations) | Index, full API table, and constraints |
| **Test Reference** | [vectors.c](https://github.com/mrXena/component-crypto/blob/main/tests/vectors.c) | Standard SHA-256 / HMAC / ECDSA P-256 vectors |
| **mrX Framework** | [Usage Guide](https://github.com/mrXena/mrX/blob/develop/documents/usage.md) · [Package Management](https://github.com/mrXena/mrX/blob/develop/documents/scripts/package/package.md) · [Test Framework](https://github.com/mrXena/mrX/blob/develop/documents/tests/test.md) | General integration, package commands, and tests |
| **Verification & CI** | [CI Matrix & Toolchains](https://github.com/mrXena/component-crypto/blob/main/ci/README.md) · [GitHub Actions](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml) | Build matrix, local reproduction, and CI status |

## Internals

- SHA-256 (`src/sha/sha256.c`) uses a 64-byte block buffer with streaming update and padding; HMAC-SHA-256 (`src/sha/hmac_sha256.c`) processes 64-byte key blocks and maintains `inner` and `outer` SHA-256 states.
- P-256 (`src/ecc/p256.c`) represents 256-bit integers as eight 32-bit words, executing point doubling and scalar multiplication in Jacobian coordinates before converting back to affine; ECDSA verification (`src/ecc/ecdsa_p256.c`) builds solely on the public P-256 API.
- New algorithms should add their own Kconfig switch and submodule header.

## License

This project is licensed under the [Apache-2.0](LICENSE) License.
