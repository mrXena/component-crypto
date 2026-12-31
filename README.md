# component-crypto

<p align="left">
  <a href="https://github.com/mrXena/component-crypto/stargazers"><img src="https://img.shields.io/github/stars/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Stars" alt="GitHub stars"></a>
  <a href="https://github.com/mrXena/component-crypto/network/members"><img src="https://img.shields.io/github/forks/mrXena/component-crypto?style=flat-square&logo=github&label=GitHub%20Forks" alt="GitHub forks"></a>
  <a href="https://github.com/mrXena/component-crypto/actions/workflows/ci.yml"><img src="https://img.shields.io/github/actions/workflow/status/mrXena/component-crypto/ci.yml?branch=main&style=flat-square&label=CI" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-Apache--2.0-blue?style=flat-square" alt="License"></a>
  <img src="https://img.shields.io/badge/Language-C99-00599C?style=flat-square" alt="Language">
  <img src="https://img.shields.io/badge/Python-3.11+-3776AB?style=flat-square&logo=python&logoColor=white" alt="Python">
</p>

简体中文 | [English](README_en.md)

**component-crypto** 是 [mrX](https://github.com/mrXena/mrX) 的纯软件密码学可选组件，不依赖平台硬件，提供 SHA-256、HMAC-SHA-256、NIST P-256（secp256r1）曲线运算与 ECDSA P-256 验签。

## 架构概览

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

## 核心特性

- **按算法独立裁剪**：总开关与各算法开关默认关闭，可单独只编入 SHA-256 等最小子集，避免无谓体积开销。
- **纯软件零依赖**：不依赖芯片密码学外设或操作系统服务，可在 MCU 与 PC（`platform-windows`）上直接编译运行。
- **摘要与消息认证**：支持 SHA-256 与 HMAC-SHA-256 的一次性调用和分段 `init` / `update` / `final` 流式计算。
- **曲线运算与验签**：提供 NIST P-256 标量模运算、点合法性检查、标量乘、点加，以及原始 `r/s` 格式的 ECDSA P-256 验签。

## 目录结构

```text
component-crypto/
├── include/Kconfig  # 功能开关定义
├── include/sha/     # SHA-256 与 HMAC-SHA-256 头文件
├── include/ecc/     # P-256 与 ECDSA P-256 头文件
├── src/sha/         # 摘要与消息认证实现
├── src/ecc/         # 曲线运算与验签实现
├── documents/       # 仓库文档入口
├── tests/vectors.c  # 标准测试向量
├── ci/run.py        # 本地验证入口
└── package.toml     # 安装清单（包名 crypto）
```

## 快速开始

- **前置条件**：Python 3.11+、Git，以及已初始化的 `mrX` 工程。
- **执行位置**：第 1～3 步在 **`mrX/` 根目录**执行。

### 1. 安装主机工具依赖

```bash
python -m pip install -r scripts/requirements.txt
```

### 2. 安装 Crypto 组件包

```bash
python scripts package install https://github.com/mrXena/component-crypto.git --ref main
```

> 团队或正式工程可将依赖写入 `packages.toml`（建议将 `main` 替换为已验证的提交 SHA），后续只需执行 `python scripts package sync`：
>
> ```toml
> [packages]
> crypto = { git = "https://github.com/mrXena/component-crypto.git", ref = "main" }
> ```

### 3. 在 Kconfig 中启用所需算法

```bash
python scripts kconfig
```

在 `Crypto: Cryptographic algorithms` 菜单中先启用 `Use crypto`，再按需开启具体算法（所有开关默认均为 `n`）：

| 配置项 | 类型 | 默认值 | 说明 |
|:---|:---|:---|:---|
| `MR_USE_COMPONENT_CRYPTO` | bool | n | Crypto 总开关 |
| `MR_USE_COMPONENT_CRYPTO_SHA256` | bool | n | 启用 SHA-256 摘要计算 |
| `MR_USE_COMPONENT_CRYPTO_HMAC_SHA256` | bool | n | 启用 HMAC-SHA-256 认证标签计算（自动选中 SHA-256） |
| `MR_USE_COMPONENT_CRYPTO_P256` | bool | n | 启用 NIST P-256（secp256r1）曲线基础运算 |
| `MR_USE_COMPONENT_CRYPTO_ECDSA_P256` | bool | n | 启用 ECDSA P-256 验签（自动选中 P-256） |

### 4. 纳入应用构建

- **CMake**：`mrX::mrx` 自动收集 `components/crypto/` 下的源码。
- **手工 / IDE**：递归添加 `components/crypto/` 下的 `.c` 文件，并确保 `<mrX>/include` 在头文件搜索路径中。

### 5. 在应用中调用

组件头文件不由 `<mrX.h>` 自动引入，请按需显式包含对应子模块头文件。

**SHA-256**：

```c
#include <mrX/components/crypto/sha/mr_sha256.h>

/* 输出缓冲区：32 字节 */
mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];

/* 方式一：一次性计算 */
mr_sha256(msg, msg_size, digest);

/* 方式二：分段计算（适用于大文件或流式数据） */
mr_sha256_t sha_ctx;
mr_sha256_init(&sha_ctx);
mr_sha256_update(&sha_ctx, header, header_size);
mr_sha256_update(&sha_ctx, payload, payload_size);
/* 输出摘要并自动清零上下文 */
mr_sha256_final(&sha_ctx, digest);
```

**HMAC-SHA-256**：

```c
#include <mrX/components/crypto/sha/mr_hmac_sha256.h>

/* 认证标签缓冲区：32 字节 */
mr_uint8_t auth[MR_SHA256_DIGEST_SIZE];

/* 方式一：一次性计算 */
mr_hmac_sha256(key, key_size, msg, msg_size, auth);

/* 方式二：分段计算 */
mr_hmac_sha256_t hmac_ctx;
mr_hmac_sha256_init(&hmac_ctx, key, key_size);
mr_hmac_sha256_update(&hmac_ctx, header, header_size);
mr_hmac_sha256_update(&hmac_ctx, payload, payload_size);
/* 输出标签并自动清零上下文 */
mr_hmac_sha256_final(&hmac_ctx, auth);
```

**ECDSA P-256 验签**（接收已计算的 32 字节摘要，返回 `MR_TRUE` 表示签名有效）：

```c
#include <mrX/components/crypto/sha/mr_sha256.h>
#include <mrX/components/crypto/ecc/mr_ecdsa_p256.h>

mr_uint8_t digest[MR_SHA256_DIGEST_SIZE];
/* 工作对象较大，建议静态分配避免栈溢出 */
static mr_ecdsa_p256_t ecdsa;
/* 32B x, 32B y（大端原始坐标，不含 0x04 前缀） */
mr_p256_public_key_t public_key = { /* ... */ };
/* 32B r, 32B s（大端定长整数） */
mr_ecdsa_p256_signature_t signature = { /* ... */ };

/* 1. 先计算消息的 32 字节 SHA-256 摘要 */
mr_sha256(message, message_size, digest);

/* 2. 使用公钥与原始 r/s 签名验签 */
if (!mr_ecdsa_p256_verify(&ecdsa, &public_key, digest, &signature)) {
    /* 公钥非法、r/s 越界或验签不匹配 */
}
```

## API 速查

| 分组 | API | 说明 |
|:---|:---|:---|
| SHA-256 | `mr_sha256_init(sha256)` | 初始化 SHA-256 分段上下文 |
| SHA-256 | `mr_sha256_update(sha256, data, size)` | 追加任意长度输入数据 |
| SHA-256 | `mr_sha256_final(sha256, digest)` | 输出 32 字节摘要并清零上下文 |
| SHA-256 | `mr_sha256(data, size, digest)` | 一次性计算完整缓冲区摘要 |
| HMAC-SHA-256 | `mr_hmac_sha256_init(hmac, key, key_size)` | 以给定密钥初始化 HMAC 上下文 |
| HMAC-SHA-256 | `mr_hmac_sha256_update(hmac, data, size)` | 追加认证数据 |
| HMAC-SHA-256 | `mr_hmac_sha256_final(hmac, auth)` | 输出 32 字节认证标签并清零上下文 |
| HMAC-SHA-256 | `mr_hmac_sha256(key, key_size, data, size, auth)` | 一次性计算 HMAC-SHA-256 |
| P-256 基础 | `mr_p256_value_from_be(value, bytes)` | 从 32 字节大端字节序加载 256 位值 |
| P-256 基础 | `mr_p256_scalar_valid(scalar)` | 校验标量是否在 `[1, n-1]` 范围内 |
| P-256 基础 | `mr_p256_scalar_reduce(scalar)` | 按曲线阶 `n` 约减标量 |
| P-256 基础 | `mr_p256_scalar_inv(p256, out, scalar)` | 计算标量模逆 |
| P-256 基础 | `mr_p256_scalar_mul(p256, out, a, b)` | 计算标量模乘 |
| P-256 基础 | `mr_p256_point_from_public(point, public_key)` | 将公钥坐标载入仿射点 |
| P-256 基础 | `mr_p256_point_valid(p256, point)` | 校验点是否在 P-256 曲线上且非无穷远点 |
| P-256 基础 | `mr_p256_point_mul_generator(p256, out, scalar)` | 计算生成元标量乘 `scalar * G` |
| P-256 基础 | `mr_p256_point_mul(p256, out, point, scalar)` | 计算任意点标量乘 |
| P-256 基础 | `mr_p256_point_add(p256, out, a, b)` | 计算两点相加 |
| ECDSA P-256 | `mr_ecdsa_p256_verify(ecdsa, public_key, digest, signature)` | 验证 32 字节摘要的原始 `r/s` 签名，有效返回 `MR_TRUE` |

## 运行语义与限制

- **密钥与签名原始格式**：`mr_p256_public_key_t` 仅含 `x`、`y` 各 32 字节大端坐标（不含 SEC1 `0x04` 前缀）；`mr_ecdsa_p256_signature_t` 为 `r`、`s` 各 32 字节定长大端整数。本组件不解析 PEM、DER、X.509 或证书，也不提供随机数、密钥生成、签名生成或密钥交换。
- **工作区与上下文清零**：`mr_sha256_final()`、`mr_hmac_sha256_final()` 与 `mr_ecdsa_p256_verify()` 返回前会自动清零工作对象，重复使用须重新 `init`。`mr_p256_t` 与 `mr_ecdsa_p256_t` 体积较大，小栈任务请静态或堆上分配。
- **侧信道说明**：P-256 标量乘当前**不是常数时间实现**，不应在未经专门侧信道评估时用于秘密私钥运算。
- **空输入与并发**：SHA-256 与 HMAC-SHA-256 在长度为 `0` 时允许指针为 `MR_NULL`；无全局可变状态，不同上下文可安全并发，同一上下文不可并发修改。

## 常见问题

- **找不到头文件**：检查 `include/mrX/components/crypto/` 是否已安装，并确认搜索路径包含 `<mrX>/include`。
- **链接时缺少实现**：核对 `mr_config.h` 中的总开关与算法开关；手工工程还需加入对应的 `components/crypto/` 源文件。
- **卸载组件**：执行 `python scripts package uninstall crypto`，并重新运行 `python scripts kconfig`。

## 本地验证与 CI

在本仓库根目录执行（需已将 `mrX` 检出到相邻的 `../mrX` 并安装 MinGW-w64 GCC）。`tests/vectors.c` 使用标准向量校验各算法，`sha256-only` 检查最小配置。

```bash
python -m pip install -r ../mrX/scripts/requirements.txt
python ci/run.py --list
python ci/run.py --mrx ../mrX --job win64
```

## 文档导航

| 分类 | 文档 | 说明 |
|:---|:---|:---|
| **组件文档** | [包文档入口](documents/README.md) · [API 速查](#api-速查) · [运行语义与限制](#运行语义与限制) | 文档入口、完整接口表与使用约束 |
| **测试参考** | [vectors.c](https://github.com/mrXena/component-crypto/blob/main/tests/vectors.c) | SHA-256 / HMAC / ECDSA P-256 标准测试向量 |
| **mrX 框架** | [工程接入](https://github.com/mrXena/mrX/blob/develop/documents/usage.md) · [包管理](https://github.com/mrXena/mrX/blob/develop/documents/scripts/package/package.md) · [测试框架](https://github.com/mrXena/mrX/blob/develop/documents/tests/test.md) | 通用接入流程、包命令与单元测试框架 |
| **验证与 CI** | [测试矩阵与工具链](https://github.com/mrXena/component-crypto/blob/main/ci/README.md) · [GitHub Actions](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml) | 编译任务列表、本地复现与 CI 状态 |

## 内部实现

- SHA-256（`src/sha/sha256.c`）采用 64 字节分组缓冲与压缩函数，支持分段更新与收尾填充；HMAC-SHA-256（`src/sha/hmac_sha256.c`）对密钥按 64 字节分组处理，并保存 `inner` 与 `outer` 两个 SHA-256 状态。
- P-256（`src/ecc/p256.c`）以 8 个 32 位字表示大整数，点倍加与标量乘在 Jacobian 射影坐标下完成并在输出前转回仿射坐标；ECDSA 验签（`src/ecc/ecdsa_p256.c`）完全通过 P-256 公开 API 组合实现。
- 新增算法时请提供独立的 Kconfig 开关与子模块头文件，避免用户仅为一个算法引入整个组件。

## 许可证

本项目基于 [Apache-2.0](LICENSE) 许可证开源。
