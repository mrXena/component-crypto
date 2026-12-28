# mrX-component-crypto

[mrX](https://github.com/Mac-Rsh/mrX) 可选组件，提供 SHA-256、HMAC-SHA-256、
P-256 和 ECDSA P-256 签名验证。

在支持 `package` 命令的 mrX 根目录执行：

```bash
python scripts package install https://github.com/Mac-Rsh/mrX-component-crypto.git --ref v1.0.0
python scripts package status crypto --check
python scripts kconfig
```

在 `Crypto: Cryptographic algorithms` 菜单中启用 `Use crypto`，再选择所需功能。
配置项默认关闭。CMake 目标 `mrX::mrx` 自动收集 `components/crypto/` 下的源码；
手动维护工程时递归添加该目录下的 `.c` 文件，并将 mrX 的 `include/` 加入头文件搜索路径。

也可以在工程的 `packages.toml` 中声明组件，执行 `python scripts package sync`：

```toml
[packages]
crypto = { git = "https://github.com/Mac-Rsh/mrX-component-crypto.git", ref = "v1.0.0" }
```

卸载时执行 `python scripts package uninstall crypto`，然后重新运行 `python scripts kconfig`。
