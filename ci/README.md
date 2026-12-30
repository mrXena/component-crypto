# component-crypto CI 说明

[![CI](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml/badge.svg)](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml)

`tests/vectors.c` 检查 SHA-256 空输入、一次性输入和分段输入，使用 RFC 4231 和 RFC 6979 的标准向量验证 HMAC-SHA-256 与 ECDSA P-256 验签。`sha256-only` 只打开 SHA-256，验证最小配置；`win64-sanitizers` 启用 ASan 和 UBSan。

## 测试矩阵

| 任务               | 入口                           | 检查重点                                  |
|--------------------|--------------------------------|-------------------------------------------|
| `sha256-only`      | [功能选择](../include/Kconfig) | 只启用 SHA-256 时的最小依赖               |
| `win64` / `win32`  | [标准向量](../tests/vectors.c) | 摘要、HMAC 和 ECDSA 验签的预期输出        |
| `win64-sanitizers` | [实现](../src/)                | ASan / UBSan 下的内存使用与未定义行为检查 |

若最小配置失败，检查是否意外引用了未启用模块的头文件或符号。标准向量用于确认功能与互操作性，测试结果不代表安全认证。

## 本地运行

从本仓库根目录执行，默认使用相邻的 `../mrX`，可用 `--mrx` 指定其他检出目录。需要 Python 3.11+、Git、框架 `scripts/requirements.txt` 和对应的编译器。测试读取本仓库的工作树，在独立框架快照中安装和构建，包含未提交的改动。

```bash
python ci/run.py --list
python ci/run.py --check
python ci/run.py --mrx ../mrX --job win64 --dry-run
python ci/run.py --mrx ../mrX --job win64
python ci/run.py
```

## GitHub Actions 流水线

PR：`win64, sha256-only`。推送、手动和每日任务：`win64, win32, win64-sanitizers, sha256-only`。所有任务在启动时检出 mrX `develop` 的最新提交。复现时可按检出日志中的 SHA 准备框架，再用 `--mrx` 指定路径。工具链和缓存见 [mrX CI](https://github.com/mrXena/mrX/blob/develop/ci/README.md)。

## 排查失败

1. 先用 `--list` 确认任务名，再通过 `--dry-run` 核对框架路径和将要执行的命令。
2. 复现远程失败时，使用日志中的框架提交、工具链版本和同一任务。工作树包含本地修改，必要时同时核对两个仓库的 `git status`。
3. 如果只有每日检查失败，比较该次运行与普通推送使用的依赖版本。保留首条编译或测试错误及其上下文。

返回[文档目录](../documents/README.md) · [仓库首页](../README.md)。
