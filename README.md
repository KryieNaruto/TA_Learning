# TA_Learning（Unreal Engine 5.8）

Unreal Engine 5.8 的 TA（技术美术）学习工程。

## 当前开发环境

- 平台：**Ubuntu 24.04.2 LTS（x86_64）** 原生。
- 已安装：make、gcc、g++、python3、node、npm、java、gradle、adb、Android SDK/NDK；
  cmake 4.5.1 / ninja 1.13.2（pipx 提供，版本兼容性以 `command -v` 与实测为准）。
- 未安装（迁移待补齐）：**Unreal Engine 5.8 / UnrealEditor**、Visual Studio/MSVC、clang、ccache、
  dotnet、cargo、flutter、pwsh。

## 迁移阻塞项

- 本机**当前未安装 Unreal Engine 5.8**，因此无法在本机打开 `TA_Learning.uproject`、编译 C++ 模块
  或启动编辑器；需先补齐与工程匹配的 UE5.8 及 Linux 工具链（迁移待补齐）。
- RenderDoc 当前未安装，`Config/DefaultEngine.ini` 的 `renderdoc.BinaryPath` 已清空
  （原 Windows 路径 `E:\RenderDoc` 失效）。
- `Plugins/` 下的 HoudiniEngine 等第三方插件属于 vendored 内容，其自带 README 中的 Windows
  说明不随本次迁移修改。

## 说明

- 本仓库没有 Windows 批处理脚本；后续补构建脚本时，Linux 下使用 `.sh` / `./gradlew`，
  不使用 `.bat` / `gradlew.bat`。
- Remote Control 端口固定为 30110（默认 30010 被本机 `code-insiders` 占用）；
  验证：`curl -s http://127.0.0.1:30110/remote/info` 应返回 JSON。