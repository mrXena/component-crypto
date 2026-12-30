# component-crypto

<p align="left">
  <a href="https://github.com/mrXena/component-crypto/stargazers"><img src="https://img.shields.io/github/stars/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Stars" alt="GitHub stars"></a>
  <a href="https://github.com/mrXena/component-crypto/network/members"><img src="https://img.shields.io/github/forks/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Forks" alt="GitHub forks"></a>
  <a href="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml"><img src="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml/badge.svg?branch=main" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-Apache--2.0-blue?style=flat-square" alt="License"></a>
  <img src="https://img.shields.io/badge/Language-C99-00599C?style=flat-square" alt="Language">
  <img src="https://img.shields.io/badge/Python-3.11+-3776AB?style=flat-square&logo=python&logoColor=white" alt="Python">
</p>

简体中文 | [English](README_en.md)

[mrX](https://github.com/mrXena/mrX) 可选组件，提供不依赖平台硬件的纯软件密码学基础库，包含 SHA-256、HMAC-SHA-256、NIST P-256（secp256r1）曲线运算与 ECDSA P-256 验签。

[功能概览](#功能概览) · [安装与配置](#安装与配置) · [快速上手](#快速上手) · [运行语义与限制](#运行语义与限制) · [常见问题](#常见问题) · [本地验证与持续集成](#本地验证与持续集成)

## 架构概览

```text
Application -> <mrX/components/crypto/...>
               |-- HMAC-SHA-256 -> SHA-256
               `-- ECDSA P-256 verification -> P-256
Kconfig -> mr_config.h -> enabled modules
```

## 目录结构

```text
component-crypto/
├── include/Kconfig  # 功能选择
├── include/sha/     # 摘要和认证头文件
├── include/ecc/     # 曲线和验签头文件
├── src/sha/         # 摘要与消息认证
├── src/ecc/         # 曲线运算与验签
├── documents/       # 文档目录
├── tests/vectors.c  # 标准测试向量
├── ci/run.py        # 本地验证入口
└── package.toml     # crypto
```

## 功能概览

| 应用需求             | 入口                                 | 接入要点                                                   |
|----------------------|--------------------------------------|------------------------------------------------------------|
| 计算数据摘要         | [SHA-256](#sha-256)                  | 大文件可分块输入，输出为 32 字节                           |
| 使用共享密钥认证消息 | [HMAC-SHA-256](#hmac-sha-256)        | 自动启用 SHA-256，使用调用方提供的密钥生成 32 字节认证标签 |
| 曲线运算             | [P-256](#p-256-与-ecdsa-p-256)       | 提供标量和点运算，工作区由调用方分配                       |
| 验证已有签名         | [ECDSA P-256](#p-256-与-ecdsa-p-256) | 输入为摘要和固定宽度签名分量，应用负责解析外层格式         |

## 安装与配置

准备 Python 3.11+ 和 Git，在 mrX `develop` 根目录执行。示例使用 `main`，正式工程请固定完整提交 ID：

```bash
python -m pip install -r scripts/requirements.txt
python scripts package install https://github.com/mrXena/component-crypto.git --ref main
python scripts package status crypto --check
python scripts kconfig
```

在 `Crypto: Cryptographic algorithms` 菜单中启用 `Use crypto`，再选择所需功能。配置项默认关闭。CMake 目标 `mrX::mrx` 自动收集 `components/crypto/` 下的源码；手动维护工程时递归添加该目录下的 `.c` 文件，并将 mrX 的 `include/` 加入头文件搜索路径。

### 配置项

| 配置项                                | 类型 | 默认值 | 说明                                               |
|---------------------------------------|------|--------|----------------------------------------------------|
| `MR_USE_COMPONENT_CRYPTO`             | bool | n      | Crypto 总开关                                      |
| `MR_USE_COMPONENT_CRYPTO_SHA256`      | bool | n      | 启用 SHA-256 摘要计算                              |
| `MR_USE_COMPONENT_CRYPTO_HMAC_SHA256` | bool | n      | 启用 HMAC-SHA-256 认证标签计算（自动选中 SHA-256） |
| `MR_USE_COMPONENT_CRYPTO_P256`        | bool | n      | 启用 NIST P-256（secp256r1）曲线基础运算           |
| `MR_USE_COMPONENT_CRYPTO_ECDSA_P256`  | bool | n      | 启用 ECDSA P-256 验签（自动选中 P-256）            |

也可以在工程的 `packages.toml` 中声明组件，执行 `python scripts package sync`：

```toml
[packages]
crypto = { git = "https://github.com/mrXena/component-crypto.git", ref = "main" }
```

卸载时执行 `python scripts package uninstall crypto`，然后重新运行 `python scripts kconfig`。

安装后可离线查阅 `components/crypto/README.md`。

## 快速上手

组件头文件由安装后的 `include/mrX/components/crypto/` 提供，不由 `<mrX.h>` 自动引入，需按需显式包含对应子模块头文件。

### SHA-256

```c
#include <mrX/components/crypto/sha/mr_sha256.h>

mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];

/* 一次性计算 */
mr_sha256(msg, msg_size, digest);

/* 分段计算 */
mr_sha256_t sha_ctx;
mr_sha256_init(&sha_ctx);
mr_sha256_update(&sha_ctx, header, header_size);
mr_sha256_update(&sha_ctx, payload, payload_size);
mr_sha256_final(&sha_ctx, digest);
```

`mr_sha256_final()` 输出摘要后会清零上下文；重新计算前必须再次调用 `mr_sha256_init()`。

### HMAC-SHA-256

```c
#include <mrX/components/crypto/sha/mr_hmac_sha256.h>

mr_uint8_t auth[MR_SHA256_DIGEST_SIZE];

/* 一次性计算 */
mr_hmac_sha256(key, key_size, msg, msg_size, auth);

/* 分段计算 */
mr_hmac_sha256_t hmac_ctx;
mr_hmac_sha256_init(&hmac_ctx, key, key_size);
mr_hmac_sha256_update(&hmac_ctx, header, header_size);
mr_hmac_sha256_update(&hmac_ctx, payload, payload_size);
mr_hmac_sha256_final(&hmac_ctx, auth);
```

`mr_hmac_sha256_final()` 输出标签后会清零工作对象；空密钥或空输入可传入 `MR_NULL`，对应长度必须为 0。

### P-256 与 ECDSA P-256

P-256 公共头文件为 `<mrX/components/crypto/ecc/mr_p256.h>`。其中 `mr_p256_t` 承载曲线运算所需的大块临时数据，`mr_p256_value_t` 表示 256 位值，`mr_p256_point_t` 表示仿射点，`mr_p256_public_key_t` 保存 32 字节大端 `x` 和 `y` 坐标。当前公开 API 提供值加载、标量模运算、点合法性检查、标量乘和点加，供 ECDSA-P256 等上层算法复用。

`mr_ecdsa_p256_verify` 接收已经计算好的 32 字节摘要，而非原始消息。下例使用 SHA-256 生成摘要；ECDSA-P256 配置本身只依赖 P-256：

```c
#include <mrX/components/crypto/sha/mr_sha256.h>
#include <mrX/components/crypto/ecc/mr_ecdsa_p256.h>

mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];
static mr_ecdsa_p256_t ecdsa;                  /* 工作对象较大，建议静态分配避免栈溢出 */
mr_p256_public_key_t public_key = { /* 32B x, 32B y */ };
mr_ecdsa_p256_signature_t signature = { /* 32B r, 32B s */ };

mr_sha256(message, message_size, digest);
if (!mr_ecdsa_p256_verify(&ecdsa, &public_key, digest, &signature)) {
    /* 公钥非法、r/s 越界或验签不匹配 */
}
```

返回 `MR_TRUE` 表示签名有效；公钥非法、`r/s` 超出范围或验签不匹配都返回 `MR_FALSE`。

### API 速查

| 分组         | API                                                          | 说明                                                  |
|--------------|--------------------------------------------------------------|-------------------------------------------------------|
| SHA-256      | `mr_sha256_init(sha256)`                                     | 初始化 SHA-256 分段上下文                             |
| SHA-256      | `mr_sha256_update(sha256, data, size)`                       | 追加任意长度输入数据                                  |
| SHA-256      | `mr_sha256_final(sha256, digest)`                            | 输出 32 字节摘要并清零上下文                          |
| SHA-256      | `mr_sha256(data, size, digest)`                              | 一次性计算完整缓冲区摘要                              |
| HMAC-SHA-256 | `mr_hmac_sha256_init(hmac, key, key_size)`                   | 以给定密钥初始化 HMAC 上下文                          |
| HMAC-SHA-256 | `mr_hmac_sha256_update(hmac, data, size)`                    | 追加认证数据                                          |
| HMAC-SHA-256 | `mr_hmac_sha256_final(hmac, auth)`                           | 输出 32 字节认证标签并清零上下文                      |
| HMAC-SHA-256 | `mr_hmac_sha256(key, key_size, data, size, auth)`            | 一次性计算 HMAC-SHA-256                               |
| P-256 基础   | `mr_p256_value_from_be(value, bytes)`                        | 从 32 字节大端字节序加载 256 位值                     |
| P-256 基础   | `mr_p256_scalar_valid(scalar)`                               | 校验标量是否在 `[1, n-1]` 范围内                      |
| P-256 基础   | `mr_p256_scalar_reduce(scalar)`                              | 按曲线阶 `n` 约减标量                                 |
| P-256 基础   | `mr_p256_scalar_inv(p256, out, scalar)`                      | 计算标量模逆                                          |
| P-256 基础   | `mr_p256_scalar_mul(p256, out, a, b)`                        | 计算标量模乘                                          |
| P-256 基础   | `mr_p256_point_from_public(point, public_key)`               | 将公钥坐标载入仿射点                                  |
| P-256 基础   | `mr_p256_point_valid(p256, point)`                           | 校验点是否在 P-256 曲线上且非无穷远点                 |
| P-256 基础   | `mr_p256_point_mul_generator(p256, out, scalar)`             | 计算生成元标量乘 `scalar * G`                         |
| P-256 基础   | `mr_p256_point_mul(p256, out, point, scalar)`                | 计算任意点标量乘                                      |
| P-256 基础   | `mr_p256_point_add(p256, out, a, b)`                         | 计算两点相加                                          |
| ECDSA P-256  | `mr_ecdsa_p256_verify(ecdsa, public_key, digest, signature)` | 验证 32 字节摘要的原始 `r/s` 签名，有效返回 `MR_TRUE` |

## 运行语义与限制

ECDSA P-256 建立在 P-256 基础层之上。P-256 当前不提供私钥生成、公钥派生等上层密钥管理接口。本组件不解析 PEM、DER、X.509 或公钥证书，也不提供随机数、密钥存储、密钥交换和签名生成。

- **密钥与签名原始格式**：`mr_p256_public_key_t` 仅包含 `x`、`y` 各 32 字节大端坐标，不包含 SEC1 未压缩格式首字节 `0x04`；`mr_ecdsa_p256_signature_t` 为 `r`、`s` 各 32 字节定长大端整数，不支持直接传入 ASN.1 DER 编码或 PEM/X.509 证书（需由上层先行解析并左侧补零）。
- **工作区与上下文清零**：`mr_sha256_final()`、`mr_hmac_sha256_final()` 与 `mr_ecdsa_p256_verify()` 返回前都会自动清零工作对象；重复使用须重新 `init`。`mr_p256_t` 与 `mr_ecdsa_p256_t` 体积较大，线程栈受限时应静态或堆上分配。
- **侧信道说明**：P-256 标量乘当前 **不是常数时间实现**，不应在未经专门侧信道评估时直接用于秘密私钥标量运算；本组件仅覆盖摘要、认证与验签，不提供随机数、私钥生成或密钥存储。
- **空输入与并发**：SHA-256 与 HMAC-SHA-256 在长度为 `0` 时允许数据或密钥指针为 `MR_NULL`；所有算法均无全局可变状态，不同上下文对象可安全并发，同一上下文对象不可并发修改。
- **参数检查**：工作对象与输出缓冲区不能为 `MR_NULL`，其他非法指针在断言开启时由 `MR_ASSERT` 拦截。

## 常见问题

- 找不到头文件：检查 `include/mrX/components/crypto/` 是否存在，搜索路径应包含 mrX 的 `include/`。
- 链接时缺少实现：核对 `mr_config.h` 中的总开关及算法开关，手工工程还需加入对应的 `components/crypto/` 源文件。
- 小栈任务接入验签前，请按目标编译器的 `sizeof(mr_ecdsa_p256_t)` 评估工作区，并确保同一对象不会被并发修改。

## 本地验证与持续集成

使用 Windows 和 MinGW-w64 GCC。`tests/vectors.c` 使用已知向量检查摘要、消息认证与验签。`sha256-only` 单独检查最小配置。

在本仓库根目录执行。假设已将 mrX 的 `develop` 分支检出到相邻的 `../mrX`，并安装所需工具链：

```bash
python -m pip install -r ../mrX/scripts/requirements.txt
python ci/run.py --list
python ci/run.py --mrx ../mrX --job win64
```

## 文档导航

- [包与接入文档](documents/README.md)
- [测试源码](https://github.com/mrXena/component-crypto/blob/main/tests/vectors.c) · [详细说明](#api-速查)
- [mrX · 工程接入](https://github.com/mrXena/mrX/blob/develop/documents/usage.md) · [包管理](https://github.com/mrXena/mrX/blob/develop/documents/scripts/package/package.md) · [框架测试](https://github.com/mrXena/mrX/blob/develop/documents/tests/test.md)
- [测试矩阵与工具链](https://github.com/mrXena/component-crypto/blob/main/ci/README.md) · [GitHub Actions](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml)

### 内部实现

- SHA-256（`src/sha/sha256.c`）采用 64 字节分组缓冲与压缩函数，支持分段更新与收尾填充；HMAC-SHA-256（`src/sha/hmac_sha256.c`）对密钥按 64 字节分组处理，并保存 `inner` 与 `outer` 两个 SHA-256 状态。
- P-256（`src/ecc/p256.c`）以 8 个 32 位字表示大整数，点倍加与标量乘在 Jacobian 射影坐标下完成并在输出前转回仿射坐标；ECDSA 验签（`src/ecc/ecdsa_p256.c`）完全通过 P-256 公开 API 组合实现。
- 公开头文件位于 `include/sha/` 与 `include/ecc/`，安装后映射到 mrX 的 `include/mrX/components/crypto/`；实现源码位于 `src/`，安装后映射到 mrX 的 `components/crypto/`。

增加算法时，应为它增加独立 Kconfig 开关和头文件，避免用户仅为一个算法引入整个 Crypto 实现。

## 许可证

[Apache-2.0](LICENSE)
