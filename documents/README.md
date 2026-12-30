# component-crypto 文档

根据应用需要启用 SHA-256、HMAC 或 ECDSA P-256 验签，并用标准向量核对结果。

## 包与接入指南

| 包名 | 包目录 | 安装后的说明 |
|---|---|---|
| [crypto](../README.md) | `.` | `components/crypto/README.md` |

## 安装与验证

在 mrX 根目录执行。示例使用 `main`，可复现构建请将它替换为完整提交 SHA。

```bash
python scripts package install https://github.com/mrXena/component-crypto.git --ref main
python scripts package status crypto --check
```

从源码仓库运行测试，参见 [CI 说明](https://github.com/mrXena/component-crypto/blob/main/ci/README.md)。更多命令见 [mrX 包管理](https://github.com/mrXena/mrX/blob/develop/documents/scripts/package/package.md)。
