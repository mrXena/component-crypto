# component-crypto

<p align="left">
  <a href="https://github.com/mrXena/component-crypto/stargazers"><img src="https://img.shields.io/github/stars/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Stars" alt="GitHub stars"></a>
  <a href="https://github.com/mrXena/component-crypto/network/members"><img src="https://img.shields.io/github/forks/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Forks" alt="GitHub forks"></a>
  <a href="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml"><img src="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml/badge.svg?branch=main" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-Apache--2.0-blue?style=flat-square" alt="License"></a>
  <img src="https://img.shields.io/badge/Language-C11-00599C?style=flat-square" alt="C11">
  <img src="https://img.shields.io/badge/Python-3.11+-3776AB?style=flat-square&logo=python&logoColor=white" alt="Python 3.11+">
</p>

[简体中文](README.md) | English

An optional software component for [mrX](https://github.com/mrXena/mrX). It provides SHA-256, HMAC-SHA-256, NIST P-256 and ECDSA P-256 verification without a hardware crypto peripheral.

[Quick start](#quick-start) · [Local checks](#local-checks-and-ci) · [Documentation](#documentation)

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
├── include/Kconfig    feature selection
├── include/sha/       SHA-256 and HMAC headers
├── include/ecc/       P-256 and ECDSA headers
├── src/sha/           digest and authentication
├── src/ecc/           curve operations and signature verification
├── tests/vectors.c    reference vectors
├── ci/run.py          local checks
└── package.toml       crypto
```

## Quick start

Use Git and Python 3.11+ in the mrX `develop` root. Replace `main` with a tested commit ID for reproducible builds.

```bash
python -m pip install -r scripts/requirements.txt
python scripts package install https://github.com/mrXena/component-crypto.git --ref main
python scripts package status crypto --check
python scripts kconfig
```

Select **Use crypto** under **Crypto: Cryptographic algorithms**. All modules default to off. CMake collects `components/crypto/`; in an IDE add its C files and the framework `include/` path. Include each module header explicitly. The offline reference is `components/crypto/README.md`.

## Feature selection

| Application need | Kconfig option | Dependency |
|---|---|---|
| Digest | `MR_USE_COMPONENT_CRYPTO_SHA256` | Base component |
| Message authentication | `MR_USE_COMPONENT_CRYPTO_HMAC_SHA256` | Selects SHA-256 |
| Curve operations | `MR_USE_COMPONENT_CRYPTO_P256` | Base component |
| Verify a signature | `MR_USE_COMPONENT_CRYPTO_ECDSA_P256` | Selects P-256 |

## Example

```c
#include <mrX/components/crypto/sha/mr_sha256.h>

void digest_message(const mr_uint8_t *message, mr_size_t size,
                    mr_uint8_t out[MR_SHA256_DIGEST_SIZE]) {
    mr_sha256(message, size, out);
}
```

Use separate contexts for concurrent streams. Initialize a fresh context after finalization. Verification accepts a 32-byte digest and fixed-width signature components; certificate parsing, key storage and signing are outside the package. P-256 scalar multiplication is not constant-time; avoid secret-scalar use.

## Troubleshooting

If a header is missing, verify `include/mrX/components/crypto/` and the include path. If a symbol is missing, check the module in `mr_config.h` and ensure the matching source is compiled. Run `python scripts package uninstall crypto` to remove the package and regenerate Kconfig.

## Local checks and CI

Use Windows and MinGW-w64 GCC. `tests/vectors.c` checks known digest, authentication and verification vectors. The `sha256-only` job exercises the minimal configuration.

Run from this repository with the mrX `develop` checkout at `../mrX` and the required toolchain on PATH:

```bash
python -m pip install -r ../mrX/scripts/requirements.txt
python ci/run.py --list
python ci/run.py --mrx ../mrX --job win64
```

## Documentation

- [Test sources](tests/vectors.c) · [Package guide (Chinese)](README.md)
- [mrX · Integration](https://github.com/mrXena/mrX/blob/develop/document/usage.md) · [Packages](https://github.com/mrXena/mrX/blob/develop/document/scripts/package/package.md) · [Framework tests](https://github.com/mrXena/mrX/blob/develop/document/test/test.md)
- [Test matrix and tools](ci/README.md) · [GitHub Actions](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml)

## License

[Apache-2.0](LICENSE)
