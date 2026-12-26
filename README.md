<p align="center">
  <img src="SickoBanner.png" alt="SickoMenu" width="100%">
</p>

<h1 align="center">SickoMenu-CN</h1>

<p align="center">
  <strong>Among Us 辅助菜单 SickoMenu 的非官方中文版</strong><br>
  基于上游 v5.2 · 界面汉化 · 中文字体支持 · Windows x64
</p>

<p align="center">
  <a href="https://github.com/CN-SPPLAYER/SickoMenu-CN/releases/latest"><img src="https://img.shields.io/badge/version-v5.2-e91e63?style=flat-square" alt="Version"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/CN-SPPLAYER/SickoMenu-CN?style=flat-square" alt="License"></a>
  <img src="https://img.shields.io/badge/platform-Windows%20x64-0078D6?style=flat-square" alt="Platform">
  <img src="https://img.shields.io/badge/language-C%2B%2B20-00599C?style=flat-square" alt="Language">
  <a href="https://github.com/CN-SPPLAYER/SickoMenu-CN/actions/workflows/build.yml"><img src="https://img.shields.io/badge/build-GitHub%20Actions-2088FF?style=flat-square&logo=githubactions&logoColor=white" alt="Build"></a>
</p>

<p align="center">
  <a href="#下载与安装">下载与安装</a> ·
  <a href="#中文版改动">中文版改动</a> ·
  <a href="FEATURES.md">完整功能</a> ·
  <a href="FAQ.md">常见问题</a> ·
  <a href="https://github.com/g0aty/SickoMenu">上游原版</a>
</p>

> [!NOTE]
> 本项目是非官方中文版，与上游作者 g0aty 及 Innersloth LLC 均无隶属或背书关系。仅用于学习、研究与私下测试，使用风险自负。

## 项目简介

SickoMenu-CN 基于 [g0aty/SickoMenu](https://github.com/g0aty/SickoMenu) v5.2 修改，面向 Windows x64 下的 Among Us。上游菜单功能原样保留，这个仓库主要做两件事：把菜单界面和功能文本翻成中文，以及让 ImGui 菜单正常显示中文。

项目使用 C++20 编写，菜单基于 ImGui + DirectX 11，通过 IL2CPP 接口访问游戏对象，可编译成两种加载形式：

- `SickoMenu.dll`：用 DLL 注入器加载。
- `version.dll`：放进游戏目录，随游戏启动自动代理加载。

## 中文版改动

| 改动 | 说明 |
| --- | --- |
| 界面与功能文本汉化 | 菜单标签页、设置项、开关和提示文本已翻译为中文；少量专有名词和未启用项保留英文。 |
| 中文字体支持 | `hooks/DirectX.cpp` 重建字体时按 微软雅黑（`msyh.ttc`）→ 黑体（`simhei.ttf`）→ 宋体（`simsun.ttc`）→ Arial 的顺序查找 `C:\Windows\Fonts` 下的系统字体，并加载 ASCII、标点、CJK 统一表意文字（U+4E00–U+9FFF）和全角字符字形。 |
| 改动范围 | 相对上游 v5.2，提交内容集中在中文本地化与字体加载，菜单版本号仍为 v5.2。 |

中文字形依赖系统自带字体。如果系统字体目录里没有可用的中文字体，中文会显示成方块或空白，装好微软雅黑、黑体或宋体后再启动游戏即可。

## 版本与兼容性

| 项目 | 说明 |
| --- | --- |
| 菜单版本 | v5.2 |
| 目标游戏版本 | Among Us v16.0.0 / v16.0.2 |
| 高版本处理 | 源码检测到 v16.0.5 之后的游戏版本时会弹窗提示并退出，引导降级到上述版本 |
| 运行平台 | Windows x64 |
| 上游基准 | [g0aty/SickoMenu](https://github.com/g0aty/SickoMenu) v5.2 |
| 许可证 | GPL-3.0 |

上游 README 列出了 Steam、itch.io、Epic Games、Microsoft Store 和 Xbox App 等 Windows 平台。CN 版只发布 Windows x64 构建，没有对这些平台逐一实测；Linux / Proton、macOS / Wine 等环境请参考上游 README，本项目没有单独适配。

## 功能概览

完整清单见 [FEATURES.md](FEATURES.md)，下面按菜单标签页做个速览：

| 模块 | 能做什么 |
| --- | --- |
| 自身 / 视觉 | 视野、缩放、自由视角、穿墙、看到幽灵和通风口内玩家、冷却显示、角色与大厅信息等 |
| ESP / 雷达 / 回放 | 玩家、幽灵、尸体 ESP，追踪线与距离；雷达图标和传送；对局事件回放 |
| 游戏 / 玩家 | 速度、击杀距离、传送、保护、角色设置、玩家管理、聊天与 SickoChat 等 |
| 任务 / 破坏 / 门 | 完成或伪造任务、触发与修复破坏、开关门与钉门等 |
| 房主 | 角色分配、强制开始、房间选项、大厅管理、自动开始等 |
| 设置 / 界面 | 主题颜色、渐变、RGB、透明度、缩放、通知、字体、快捷键、配置与伪装选项等 |
| 调试 | 调试版本附带控制台、日志、性能分析、Hook 和 RPC 调试等 |

部分功能只在大厅、对局中或作为房主时可用，具体限制见功能清单。

## 截图

<p align="center">
  <img src="screenshot.png" alt="SickoMenu 上游原版界面截图" width="100%">
</p>

> 上图来自上游仓库，展示的是 v5.0 英文原版界面。CN 版 v5.2 的菜单布局相近，界面文本已汉化。

## 下载与安装

### 下载

到 [Releases](https://github.com/CN-SPPLAYER/SickoMenu-CN/releases/latest) 下载最新构建：

| 文件 | 适合谁 | 内容 |
| --- | --- | --- |
| `Release.zip` | 日常使用 | 优化后的 Release 构建：`SickoMenu.dll`、`version.dll`、`LICENSE` |
| `Debug.zip` | 开发、排错 | 带调试控制台和更详细日志的 Debug 构建：`SickoMenu.dll`、`version.dll`、`LICENSE` |

两个压缩包都同时包含两种 DLL，按下面的方式二选一即可。

### 安装（Windows）

1. 确认游戏版本。当前源码提示使用 Among Us v16.0.0 或 v16.0.2，先退出游戏。
2. 找到包含 `Among Us.exe` 的游戏目录。

   | 平台 | 游戏目录 |
   | --- | --- |
   | Steam | 库中右键 Among Us → 管理 → 浏览本地文件 |
   | Epic Games | 库中右键 Among Us → 管理 → 安装位置旁的文件夹图标 |
   | itch.io | 平时启动 `Among Us.exe` 的目录 |
   | Xbox App | 管理 → 文件 → 浏览 → Among Us → Content |
   | Microsoft Store | `WindowsApps` 下包含 `Among Us.exe` 的目录（该目录受系统权限保护） |

3. 解压 `Release.zip`。
4. 二选一安装：
   - **version.dll（免注入器）**：把 `version.dll` 复制到游戏目录，和 `Among Us.exe` 放在一起。游戏启动时会自动加载同目录的 `version.dll`。
   - **SickoMenu.dll（注入器）**：把 `SickoMenu.dll` 放到任意固定位置，用你信任的 DLL 注入器注入 `Among Us.exe`。
   两种方式选一种，不要同时放入 `version.dll` 并注入 `SickoMenu.dll`。
5. 通过 Steam 等平台正常启动游戏，进入游戏后按 `Delete` 打开或关闭菜单。
6. 首次运行后会在游戏目录（`Among Us.exe` 同目录）生成 `SickoMenu` 文件夹：配置在 `SickoMenu\sicko-config\default.json`，日志在 `SickoMenu\sicko-log.txt`。

## 默认快捷键

| 操作 | 按键 |
| --- | --- |
| 显示 / 隐藏菜单 | `Delete` |
| 显示 / 隐藏雷达 | `Insert` |
| 显示 / 隐藏控制台 | `Home` |
| 显示 / 隐藏回放 | `End` |
| 修复破坏 | `Page Down` |
| 穿墙 | `Ctrl` |
| 紧急关闭 SickoMenu | `Pause Break` |

快捷键可在游戏内 设置 → 快捷键 中修改，配置里保存的是虚拟键码。

## 从源码构建

### 环境

- Windows x64
- Visual Studio 2022，安装“使用 C++ 的桌面开发”工作负载和 MSVC v143 工具集
- Windows SDK 10.0
- MSBuild（在 VS 开发者命令提示符里运行）

项目使用 C++20。ImGui、Detours、nlohmann/json、stb_image 已经放在 `includes` 目录，不需要额外拉取依赖。

### 构建配置

| 配置 | 产物 | 用途 |
| --- | --- | --- |
| `Release` | `x64\Release\SickoMenu.dll` | 优化版，注入加载 |
| `Release_Version` | `x64\Release_Version\version.dll` | 优化版，代理加载 |
| `Debug` | `x64\Debug\SickoMenu.dll` | 调试版，带控制台和详细日志 |
| `Debug_Version` | `x64\Debug_Version\version.dll` | 调试版，代理加载 |

### MSBuild 示例

```bat
MSBuild.exe SickoMenu.sln -p:Configuration=Release -p:Platform=x64 -p:PlatformToolset=v143
MSBuild.exe SickoMenu.sln -p:Configuration=Release_Version -p:Platform=x64 -p:PlatformToolset=v143
```

需要调试版本时把 `Configuration` 换成 `Debug` 或 `Debug_Version`。

### GitHub Actions

工作流在 [.github/workflows/build.yml](.github/workflows/build.yml)，运行环境是 `windows-2025`。触发方式有两种：在 Actions 页面手动运行 `Build Project`（`workflow_dispatch`），或者发布 Release（`release: published`）。

工作流会分别构建 Release 和 Debug，把 `SickoMenu.dll`、`version.dll` 和 `LICENSE` 打成 `Release.zip`、`Debug.zip`，构建成功后更新标签为 `latest` 的 Release。向 `main` 推送提交不会自动触发构建。

## 目录结构

```text
.
├─ appdata/        IL2CPP 类型、函数声明
├─ events/         游戏事件定义与处理
├─ framework/      DLL 入口、IL2CPP 初始化、version.dll 代理
├─ gui/            ImGui 菜单、主题、ESP、雷达、回放和各标签页
├─ hooks/          游戏对象 Hook、DirectX 渲染、中文字体加载
├─ includes/       第三方头文件与实现（ImGui、Detours、json、stb_image）
├─ resources/      菜单图标和资源脚本
├─ rpc/            自定义 RPC 收发与处理
├─ user/           状态、配置、快捷键、日志、工具函数
└─ .github/        GitHub Actions 构建与发布工作流
```

另外，[FEATURES.md](FEATURES.md) 是完整功能清单，[FAQ.md](FAQ.md) 是常见问题，`SickoBanner.png` 和 `screenshot.png` 是上游原版配图。

## 反馈与贡献

- CN 版的中文漏翻、字体显示、构建脚本或发布包问题，请到 [Issues](https://github.com/CN-SPPLAYER/SickoMenu-CN/issues) 反馈，附上菜单版本、游戏版本、加载方式（`SickoMenu.dll` 或 `version.dll`）和 `sicko-log.txt` 的相关片段。
- 上游功能、游戏更新适配和玩法问题，请先看 [上游仓库](https://github.com/g0aty/SickoMenu)；上游代码和功能贡献也欢迎回到上游提交。
- 提交 PR 时保持改动聚焦，说明改了什么、怎么验证。翻译修正和文档改进同样欢迎。

## 致谢与许可

- 上游项目：[g0aty/SickoMenu](https://github.com/g0aty/SickoMenu)，菜单功能与大部分代码来自 g0aty 及上游贡献者。
- AmongUsMenu：[BitCrackers/AmongUsMenu](https://github.com/BitCrackers/AmongUsMenu)。
- version.dll 代理思路参考 [BitCrackers/version-proxy](https://github.com/BitCrackers/version-proxy)。
- 上游 README 致谢：KulaGGin（回放系统 ImGui 代码）、tomsa000（内存泄漏与智能指针修复）、cddjr（Fungle 地图更新）等贡献者。
- CN 版汉化与维护：[CN-SPPLAYER](https://github.com/CN-SPPLAYER)。

本项目沿用上游的 GPL-3.0 许可证，详见 [LICENSE](LICENSE)。转发、修改或再发布时请保留版权与许可声明。

## 说明与免责声明

- 本项目是社区非官方中文版，基于 [g0aty/SickoMenu](https://github.com/g0aty/SickoMenu) v5.2 修改，与上游作者及 Innersloth LLC 均无隶属、合作或背书关系。
- 仅供学习、研究与私人房间测试，请在知情同意的私人大厅使用，不要影响公开对局。
- 使用本软件产生的账号处罚、数据异常或其他后果由使用者自行承担；项目按“原样”提供。
- Among Us 及相关素材归 Innersloth LLC 所有。
