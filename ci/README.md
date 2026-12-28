# component-crypto CI

[![CI](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml/badge.svg)](https://github.com/mrXena/component-crypto/actions/workflows/ci.yml)

`tests/vectors.c` 检查 SHA-256 空输入、一次性输入和分段输入，使用 RFC 4231
和 RFC 6979 的标准向量验证 HMAC-SHA-256 与 ECDSA P-256 验签。
`sha256-only` 只打开 SHA-256，验证最小配置；`win64-sanitizers` 启用 ASan 和 UBSan。

从本仓库根目录执行，默认使用相邻的 `../mrX`，可用 `--mrx` 指定其他检出目录。
需要 Python 3.11+、Git、框架 `scripts/requirements.txt` 和对应的编译器。
测试读取本仓库的工作树，在独立框架快照中安装和构建，包含未提交的改动。

```bash
python ci/run.py --list
python ci/run.py --mrx ../mrX --job win64 --dry-run
python ci/run.py --mrx ../mrX --job win64
python ci/run.py
```

PR：`win64, sha256-only`。推送、手动和每日任务：`win64, win32, win64-sanitizers, sha256-only`。
定时使用 mrX `develop`，其他运行使用组织设定的框架版本。组织变量 `MRX_CI_REF` 应设置为包含 `ci/integration/run.py` 的 mrX 完整提交 SHA；
未设置时使用工作流固定的 [`47cd2d2`](https://github.com/mrXena/mrX/commit/47cd2d298b54f0cd010b5d98990246eb10e4a3e6)。工具链和缓存见 [mrX CI](https://github.com/mrXena/mrX/blob/develop/ci/README.md)。
