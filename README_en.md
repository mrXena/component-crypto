# component-crypto

<p align="left">
  <a href="https://github.com/mrXena/component-crypto/stargazers"><img src="https://img.shields.io/github/stars/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Stars" alt="GitHub stars"></a>
  <a href="https://github.com/mrXena/component-crypto/network/members"><img src="https://img.shields.io/github/forks/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Forks" alt="GitHub forks"></a>
  <a href="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml"><img src="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml/badge.svg?branch=main" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-Apache--2.0-blue?style=flat-square" alt="License"></a>
  <img src="https://img.shields.io/badge/Language-C99-00599C?style=flat-square" alt="Language">
  <img src="https://img.shields.io/badge/Python-3.11+-3776AB?style=flat-square&logo=python&logoColor=white" alt="Python">
</p>

[简体中文](README.md) | English

An optional [mrX](https://github.com/mrXena/mrX) component providing a
pure-software cryptography base library without platform hardware dependencies,
including SHA-256, HMAC-SHA-256, NIST P-256 (secp256r1) curve operations and
ECDSA P-256 signature verification.

[Features](#features) · [Installation and configuration](#installation-and-configuration) · [Quick start](#quick-start) · [Behavior and limitations](#behavior-and-limitations) · [Troubleshooting](#troubleshooting) · [Local checks and CI](#local-checks-and-ci)

## Architecture

```text
Application -> <mrX/components/crypto/...>
               |-- HMAC-SHA-256 -> SHA-256
               `-- ECDSA P-256 verification -> P-256
Kconfig -> mr_config.h -> enabled modules
```

## Repository layout

```text
component-crypto/
├── include/Kconfig  # feature selection
├── include/sha/     # digest and authentication headers
├── include/ecc/     # curve and verification headers
├── src/sha/         # digest and message authentication
├── src/ecc/         # curve operations and signature verification
├── documents/       # Documentation index
├── tests/vectors.c  # standard test vectors
├── ci/run.py        # local check entry point
└── package.toml     # crypto
```

## Features

| Application need                         | Entry                                 | Integration notes                                                                            |
|------------------------------------------|---------------------------------------|----------------------------------------------------------------------------------------------|
| Compute a digest                         | [SHA-256](#sha-256)                   | Large inputs can be fed in chunks; the output is 32 bytes                                    |
| Authenticate a message with a shared key | [HMAC-SHA-256](#hmac-sha-256)         | Selects SHA-256 automatically; produces a 32-byte tag from a caller-supplied key             |
| Curve operations                         | [P-256](#p-256-and-ecdsa-p-256)       | Scalar and point operations with a caller-allocated workspace                                |
| Verify an existing signature             | [ECDSA P-256](#p-256-and-ecdsa-p-256) | Input is a digest and fixed-width signature components; the application parses outer formats |

## Installation and configuration

Prepare Python 3.11+ and Git and run in the mrX `develop` root. The example uses
`main`; pin the full commit ID in production projects:

```bash
python -m pip install -r scripts/requirements.txt
python scripts package install https://github.com/mrXena/component-crypto.git --ref main
python scripts package status crypto --check
python scripts kconfig
```

Enable `Use crypto` under the `Crypto: Cryptographic algorithms` menu, then
select the required functions.
All options default to off. The CMake target `mrX::mrx` collects the sources
under `components/crypto/` automatically;
when maintaining the project manually, add the `.c` files under that directory
recursively and add the mrX
`include/` directory to the header search path.

### Configuration options

| Option                                | Type | Default | Description                                           |
|---------------------------------------|------|---------|-------------------------------------------------------|
| `MR_USE_COMPONENT_CRYPTO`             | bool | n       | Crypto master switch                                  |
| `MR_USE_COMPONENT_CRYPTO_SHA256`      | bool | n       | Enable SHA-256 digest computation                     |
| `MR_USE_COMPONENT_CRYPTO_HMAC_SHA256` | bool | n       | Enable HMAC-SHA-256 tag computation (selects SHA-256) |
| `MR_USE_COMPONENT_CRYPTO_P256`        | bool | n       | Enable NIST P-256 (secp256r1) curve primitives        |
| `MR_USE_COMPONENT_CRYPTO_ECDSA_P256`  | bool | n       | Enable ECDSA P-256 verification (selects P-256)       |

Alternatively declare the component in the project `packages.toml` and run
`python scripts package sync`:

```toml
[packages]
crypto = { git = "https://github.com/mrXena/component-crypto.git", ref = "main" }
```

To uninstall, run `python scripts package uninstall crypto`, then rerun
`python scripts kconfig`.

After installation the offline reference is `components/crypto/README.md`.

## Quick start

The component headers are provided by the installed
`include/mrX/components/crypto/` directory and are not
pulled in automatically by `<mrX.h>`; include the required submodule headers
explicitly.

### SHA-256

```c
#include <mrX/components/crypto/sha/mr_sha256.h>

mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];

/* One-shot computation */
mr_sha256(msg, msg_size, digest);

/* Chunked computation */
mr_sha256_t sha_ctx;
mr_sha256_init(&sha_ctx);
mr_sha256_update(&sha_ctx, header, header_size);
mr_sha256_update(&sha_ctx, payload, payload_size);
mr_sha256_final(&sha_ctx, digest);
```

`mr_sha256_final()` zeroes the context after writing the digest; call
`mr_sha256_init()` again before recomputing.

### HMAC-SHA-256

```c
#include <mrX/components/crypto/sha/mr_hmac_sha256.h>

mr_uint8_t auth[MR_SHA256_DIGEST_SIZE];

/* One-shot computation */
mr_hmac_sha256(key, key_size, msg, msg_size, auth);

/* Chunked computation */
mr_hmac_sha256_t hmac_ctx;
mr_hmac_sha256_init(&hmac_ctx, key, key_size);
mr_hmac_sha256_update(&hmac_ctx, header, header_size);
mr_hmac_sha256_update(&hmac_ctx, payload, payload_size);
mr_hmac_sha256_final(&hmac_ctx, auth);
```

`mr_hmac_sha256_final()` zeroes the working object after writing the tag; a
`MR_NULL` key or input is allowed,
in which case the corresponding length must be 0.

### P-256 and ECDSA P-256

The public P-256 header is `<mrX/components/crypto/ecc/mr_p256.h>`. `mr_p256_t`
holds the large temporary data required by curve operations, `mr_p256_value_t`
represents a 256-bit value, `mr_p256_point_t` represents an affine point, and
`mr_p256_public_key_t` stores 32-byte big-endian `x` and `y` coordinates. The
public
API currently provides value loading, scalar modular operations,
point validation, scalar multiplication and point addition for reuse by
higher-level algorithms such as ECDSA P-256.

`mr_ecdsa_p256_verify` receives an already computed 32-byte digest, not the raw
message. The example below
uses SHA-256 to produce the digest;
the ECDSA P-256 option itself only depends on P-256:

```c
#include <mrX/components/crypto/sha/mr_sha256.h>
#include <mrX/components/crypto/ecc/mr_ecdsa_p256.h>

mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];
static mr_ecdsa_p256_t ecdsa;                  /* The working object is large; prefer static allocation to avoid stack overflow */
mr_p256_public_key_t public_key = { /* 32B x, 32B y */ };
mr_ecdsa_p256_signature_t signature = { /* 32B r, 32B s */ };

mr_sha256(message, message_size, digest);
if (!mr_ecdsa_p256_verify(&ecdsa, &public_key, digest, &signature)) {
    /* Invalid public key, out-of-range r/s or verification mismatch */
}
```

`MR_TRUE` means the signature is valid; an invalid public key, `r`/`s` out of
range or a verification mismatch all return
`MR_FALSE`.

### API quick reference

| Group        | API                                                          | Description                                                                        |
|--------------|--------------------------------------------------------------|------------------------------------------------------------------------------------|
| SHA-256      | `mr_sha256_init(sha256)`                                     | Initialize the SHA-256 chunked context                                             |
| SHA-256      | `mr_sha256_update(sha256, data, size)`                       | Append input data of any length                                                    |
| SHA-256      | `mr_sha256_final(sha256, digest)`                            | Output the 32-byte digest and zero the context                                     |
| SHA-256      | `mr_sha256(data, size, digest)`                              | Compute the complete buffer digest in one call                                     |
| HMAC-SHA-256 | `mr_hmac_sha256_init(hmac, key, key_size)`                   | Initialize the HMAC context with the given key                                     |
| HMAC-SHA-256 | `mr_hmac_sha256_update(hmac, data, size)`                    | Append authenticated data                                                          |
| HMAC-SHA-256 | `mr_hmac_sha256_final(hmac, auth)`                           | Output the 32-byte tag and zero the context                                        |
| HMAC-SHA-256 | `mr_hmac_sha256(key, key_size, data, size, auth)`            | Compute HMAC-SHA-256 in one call                                                   |
| P-256 core   | `mr_p256_value_from_be(value, bytes)`                        | Load a 256-bit value from 32 big-endian bytes                                      |
| P-256 core   | `mr_p256_scalar_valid(scalar)`                               | Check that a scalar lies within `[1, n-1]`                                         |
| P-256 core   | `mr_p256_scalar_reduce(scalar)`                              | Reduce a scalar modulo the curve order `n`                                         |
| P-256 core   | `mr_p256_scalar_inv(p256, out, scalar)`                      | Compute the modular inverse of a scalar                                            |
| P-256 core   | `mr_p256_scalar_mul(p256, out, a, b)`                        | Compute the modular product of two scalars                                         |
| P-256 core   | `mr_p256_point_from_public(point, public_key)`               | Load public key coordinates into an affine point                                   |
| P-256 core   | `mr_p256_point_valid(p256, point)`                           | Check that a point lies on P-256 and is not at infinity                            |
| P-256 core   | `mr_p256_point_mul_generator(p256, out, scalar)`             | Multiply the generator: `scalar * G`                                               |
| P-256 core   | `mr_p256_point_mul(p256, out, point, scalar)`                | Multiply an arbitrary point                                                        |
| P-256 core   | `mr_p256_point_add(p256, out, a, b)`                         | Add two points                                                                     |
| ECDSA P-256  | `mr_ecdsa_p256_verify(ecdsa, public_key, digest, signature)` | Verify a raw `r`/`s` signature over a 32-byte digest; returns `MR_TRUE` when valid |

## Behavior and limitations

ECDSA P-256 builds on the P-256 core layer. P-256 currently provides no key
management interfaces such as private key generation or public key derivation.
The component does not parse PEM, DER, X.509 or public-key certificates, and
provides no random numbers, key storage, key exchange or signature generation.

- **Raw key and signature formats**: `mr_p256_public_key_t` contains only `x`
  and `y` big-endian coordinates of
  32 bytes each, without the SEC1 uncompressed-format prefix byte `0x04`;
  `mr_ecdsa_p256_signature_t` is a pair of
  fixed-width big-endian integers `r` and `s` of 32
  bytes each. ASN.1 DER encodings or PEM/X.509 certificates are not accepted
  directly (the upper layer must parse them and left-pad first).
- **Workspace and context zeroization**: `mr_sha256_final()`,
  `mr_hmac_sha256_final()` and
  `mr_ecdsa_p256_verify()` zero their working object before returning;
  reinitialize before reuse.
  `mr_p256_t` and `mr_ecdsa_p256_t` are large; allocate them statically or on
  the heap when task stacks are limited.
- **Side channels**: P-256 scalar multiplication is currently **not a
  constant-time implementation** and
  must not be used for secret private-key scalar operations without a dedicated
  side-channel review. The component
  covers digests, authentication and verification only; it provides no random
  numbers, private key generation or key storage.
- **Empty input and concurrency**: SHA-256 and HMAC-SHA-256 accept a `MR_NULL`
  data or key pointer when the length is
  `0`; all algorithms keep no mutable global state, different context objects
  can be used concurrently, and a single
  context object must not be mutated concurrently.
- **Parameter checks**: workspace and output buffers must not be `MR_NULL`;
  other invalid pointers are caught by
  `MR_ASSERT` when assertions are enabled.

## Troubleshooting

- Missing headers: check that `include/mrX/components/crypto/` exists and that
  the search path contains the mrX
  `include/` directory.
- Missing implementations at link time: check the master and algorithm switches
  in `mr_config.h`; manual projects must also add the matching
  `components/crypto/` source files.
- Before verifying signatures in small-stack tasks, evaluate the workspace with
  the target compiler's
  `sizeof(mr_ecdsa_p256_t)` and ensure the same object is not mutated
  concurrently.

## Local checks and CI

Use Windows and MinGW-w64 GCC. `tests/vectors.c` checks digests, message
authentication and verification against known vectors.
The `sha256-only` job checks the minimal configuration separately.

Run from this repository with the mrX `develop` checkout at `../mrX` and the
required toolchain on PATH:

```bash
python -m pip install -r ../mrX/scripts/requirements.txt
python ci/run.py --list
python ci/run.py --mrx ../mrX --job win64
```

## Documentation

- [Package and documentation index](documents/README.md)
- [Test sources](https://github.com/mrXena/component-crypto/blob/main/tests/vectors.c) · [Details](#api-quick-reference)
- [mrX · Integration](https://github.com/mrXena/mrX/blob/develop/documents/usage.md) · [Packages](https://github.com/mrXena/mrX/blob/develop/documents/scripts/package/package.md) · [Framework tests](https://github.com/mrXena/mrX/blob/develop/documents/tests/test.md)
- [Test matrix and tools](https://github.com/mrXena/component-crypto/blob/main/ci/README.md) · [GitHub Actions](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml)

### Internal implementation

- SHA-256 (`src/sha/sha256.c`) uses a 64-byte block buffer and compression
  function and supports chunked updates and final padding;
  HMAC-SHA-256 (`src/sha/hmac_sha256.c`) processes the key in 64-byte blocks and
  keeps the `inner` and
  `outer`
  SHA-256 states.
- P-256 (`src/ecc/p256.c`) represents big integers as eight 32-bit words; point
  doubling/addition and scalar multiplication run in Jacobian
  projective coordinates
  and convert back to affine coordinates before output; ECDSA verification
  (`src/ecc/ecdsa_p256.c`) is composed entirely through the public
  P-256 API.
- Public headers live in `include/sha/` and `include/ecc/` and map into the mrX
  `include/mrX/components/crypto/` directory after installation; implementation
  sources live in `src/` and map into the mrX
  `components/crypto/` directory.

When adding an algorithm, give it an independent Kconfig switch and header so
users do not pull in the whole
crypto implementation for one algorithm.

## License

[Apache-2.0](LICENSE)
