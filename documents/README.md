# component-crypto 文档

根据应用需要启用 SHA-256、HMAC 或 ECDSA P-256 验签，并用标准向量核对结果。

## 从哪里开始

| 任务 | 阅读入口 |
|:---|:---|
| 安装组件、启用 Kconfig 并运行 SHA-256 / HMAC / 验签示例 | [核心特性](../README.md#核心特性) · [快速开始](../README.md#快速开始) |
| 查询接口、参数、返回值与使用限制 | [API 速查](../README.md#api-速查) · [运行语义与限制](../README.md#运行语义与限制) · [常见问题](../README.md#常见问题) |
| 复现 `win64` 验证任务 | [测试矩阵](https://github.com/mrXena/component-crypto/blob/main/ci/README.md#测试矩阵) · [本地运行](https://github.com/mrXena/component-crypto/blob/main/ci/README.md#本地运行指南) |

## 包与接入指南

| 包名 | 包目录 | 安装后的说明 |
|:---|:---|:---|
| [crypto](../README.md) | `.` | `components/crypto/README.md` |

## 安装与验证

在 `mrX/` 根目录执行。示例使用 `main`，可复现构建请替换为完整提交 SHA。

```bash
python scripts package install https://github.com/mrXena/component-crypto.git --ref main
python scripts package status crypto --check
```

从源码仓库运行测试参见 [CI 说明](https://github.com/mrXena/component-crypto/blob/main/ci/README.md)。更多命令见 [mrX 包管理](https://github.com/mrXena/mrX/blob/develop/documents/scripts/package/package.md)。
