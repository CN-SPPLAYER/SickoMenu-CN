# 常见问题

## 问题列表

1. [我的杀毒软件报毒了，这是恶意软件吗？？？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q1-my-antivirus-shows-some-detections-is-this-malware)
2. [发布版和调试版有什么区别？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q2-whats-the-difference-between-release-and-debug)
3. [如何安装菜单？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q3-how-do-i-install-the-menu)
4. [如何打开菜单？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q4-how-do-i-open-the-menu)
5. [如何消除 "SteamworksAuthFail" 错误？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q5-how-do-i-get-rid-of-this-error-steamworksauthfail)
6. [如何找到 Among Us 文件夹？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q6-where-do-i-find-the-among-us-folder)
7. [为什么我按了 Delete 后菜单没有显示？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q7-why-is-my-menu-not-showing-after-i-press-delete)
8. [菜单里有“始终内鬼”功能吗？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q8-is-there-an-always-impostor-feature-in-the-menu)
9. [如何运行多个 Among Us 实例？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q9-how-do-i-run-multiple-instances-of-among-us)
10. [SickoMenu 支持其他模组吗？有计划吗？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q10-does-sickomenu-support-other-mods-and-is-it-planned)
11. [如何通过编辑源代码自己更新菜单？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q11-how-do-i-update-the-menu-myself-by-editing-the-source-code)
12. [Among Us 更新了，SickoMenu 更新了吗？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q12-among-us-updated-did-sickomenu-update-yet)
13. ["Reduce Host Anticheat (+25 Mode)" 是做什么的？/ 为什么我看不到任何房间？/ 为什么没人加入我的房间？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q13-what-does-reduce-host-anticheat-25-mode-do--why-am-i-not-seeing-any-lobbies--why-is-no-one-joining-my-lobby)
14. [我能在 Among Us 3D 上使用 SickoMenu 吗？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q14-can-i-use-sickomenu-on-among-us-3d)
15. [我的杀毒软件总是自动删除文件，怎么让它停下来？？？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q15-my-antivirus-keeps-automatically-deleting-the-file-how-do-i-make-it-stop)
16. [使用 version.dll 时我的游戏无法启动，为什么？](https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q16-my-game-doesnt-launch-with-sickomenu-while-using-versiondll-why)

## Q1：我的杀毒软件报毒了，这是恶意软件吗？？？
答：不是，你的日子一定过得很艰难吧，兄弟？其中一些误报的检测标签里带有 "gen"。Gen 是 generic（通用）的缩写，表示它检测到了各类软件中常见的模式。它检测到的模式很可能与内存修改有关，而修改游戏正是我们需要的。任何以 "ml" 结尾的检测标签都属于 Microsoft Defender 基于机器学习的检测系统，该系统利用模式和行为来标记潜在威胁。如果某个文件基于这些模式与已知恶意软件相似，即使它无害也可能被标记。编译好的 DLL 是**由 GitHub 本身**直接从仓库中的代码构建的。审阅代码吧。没有任何隐藏内容，也**不可能**有隐藏内容，它完全开源。构建自动化的代码也在那里。简而言之，报毒是因为我们修改了游戏内存。

## Q2：发布版和调试版有什么区别？
答：调试版提供更详细的日志和一个会输出一些有用信息的控制台窗口。只有当你是开发者或遇到某个难以诊断的具体 bug 时才需要它。大多数时候你会想要发布版。

## Q3：如何安装菜单？
答：首先，确保你有最新版本的游戏，并且你的游戏版本受支持！**我们不支持不受支持的游戏版本。**

## Q4：如何打开菜单？
答：按键盘上的 Delete 键。你的键盘没有 Delete 键？去 Google 搜 "how to press delete on <你的键盘名称>"。需要更多帮助？使用一次 SickoMenu，然后打开你的 Among Us 游戏目录，找到 sicko-config\default.json（或你使用的任意配置名）文件。打开它，里面有快捷键部分。其中的值是[虚拟键码](https://learn.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes)。
注意：
- Backspace 和 Delete 不是一回事，在刷 issue 之前先弄清区别。还有问题？查看 Q7。
- 确保你使用的是最新受支持的 Among Us 版本，并且使用的是[最新版 SickoMenu](https://github.com/g0aty/SickoMenu/releases/latest)。不知道最新 Among Us 版本就去查。查看主 README 中的支持平台列表！

## Q5：如何消除 "SteamworksAuthFail" 错误？
答：从 Steam 启动游戏（而不是从可执行文件）；或者在 Among Us.exe 旁边创建一个名为 "steam_appid.txt" 的文本文件，打开它，并保存内容为 "943560"（不要引号！）。

## Q6：如何找到 Among Us 文件夹？
答：Among Us 文件夹的位置因平台而异，以下是 Steam 和 Epic Games 的指南：

**Steam**：在库中右键点击 Among Us → 点击 `Manage` → 点击 `Browse local files`。
**Epic Games**：在库中右键点击 Among Us → 点击 `Manage` → 点击 `Installation` 框中的文件夹图标。
**Microsoft Store**：前往 `C:\Program Files\WindowsApps\` 并搜索 Among Us.exe，其所在位置就是所需文件夹。
**XBOX App**：在库中右键点击 Among Us → 点击 Manage → 打开 FILES 选项卡 → 点击 BROWSE... → 打开 Among Us 文件夹 → 打开 Content 文件夹。

## Q7：为什么我按了 Delete 后菜单没有显示？
答：确保你根据平台（Steam、Itch、Epic、MS Store/XBOX App）下载了正确版本的菜单。如果你已经下载对了，并且
### 如果主菜单没有显示水印：
确保在 **Among Us.exe** 属性（资源管理器）中未勾选**禁用全屏优化**。
### 如果主菜单显示了水印：
确保除了平台自带的覆盖层外没有启用任何其他覆盖层。使用 DirectX 覆盖层可能导致菜单无法显示。MSI Afterburner 等覆盖层会阻止菜单显示。Steam 覆盖层不会。

## Q8：菜单里有“始终内鬼”功能吗？
答：简短回答：算是吧。详细回答：你可以在比赛开始前通过**房主标签页（仅房主可用，但所有人可见）**给自己分配想要的角色，**不主持房间就不可能了**。

## Q9：如何运行多个 Among Us 实例？
答：从 Among Us 目录中 Among Us_Data 文件夹下的 `boot.config` 文件里删除 `single_instance=` 行。如果你想在官方服务器上加入自己的房间，请使用带快速聊天的游客账号。

## Q10：SickoMenu 支持其他模组吗？有计划吗？
答：**不**打算支持模组，也永远不会成为菜单的一部分。其他模组*可以*检测到 SickoMenu 的使用和/或可疑的 RPC，并阻止你游玩。与其他模组在客户端上的兼容性也**不**保证。

## Q11：如何通过编辑源代码自己更新菜单？
答：看来你认识到这是技术复杂的工作，却还是要求我们替你做，是吧……
- 使用适合你平台的 [Il2CppInspectorRedux](https://github.com/LukeFZ/Il2CppInspectorRedux)
- 拖入 GameAssembly.dll 和 global-metadata.dat
- 生成 cpp 脚手架
- appdata 文件夹包含了我们需要的改动
- 修正文件以匹配 SickoMenu 使用的定义

## Q12：Among Us 更新了，SickoMenu 更新了吗？
答：首先，我们知道。其次：可能更新了，也可能没有。你随时可以自己更新。它是开源的。欢迎贡献。我们都是自愿做这些的。不要乞求免费劳动。我们想更新的时候自然会更新。总有一天我们不再想更新。反复询问只会让那一天对很多人来说更早到来……

## Q13："Reduce Host Anticheat (+25 Mode)" 是做什么的？/ 为什么我看不到任何房间？/ 为什么没人加入我的房间？
答：它会开启模组协议（房主权威模式），这实际上降低了房间里的反作弊（速率限制除外），但会阻止未装模组的用户在大厅搜索菜单中发现你的房间。

## Q14：我能在 Among Us 3D 上使用 SickoMenu 吗？
答：长点脑子。SickoMenu 不支持 Among Us 3D，因为它是与 Among Us 完全不同的游戏。目前没有计划。

## Q15：我的杀毒软件总是自动删除文件，怎么让它停下来？？？
答：软件是拿来用的。它通常带有某种用户界面。作为用户，你应该探索这个界面来熟悉你安装在电脑上的软件……提示：它很可能是一个名为“排除项”或“白名单”的菜单……对于 Windows 安全中心，请使用[本指南](https://www.elevenforum.com/t/add-or-remove-exclusions-for-microsoft-defender-antivirus-in-windows-11.8797/)。

## Q16：使用 version.dll 时我的游戏无法启动，为什么？
答：如果安装了其他模组加载器，请移除它们。例如，如果你安装了 BepInEx，请删除 `winhttp.dll`。如果你仍想将 SickoMenu 与依赖 BepInEx 等其他模组加载器的模组一起使用，请用注入器注入 `SickoMenu.dll`，或使用类似 [BepInEx.DLLInjector](<https://github.com/tybikkryt/BepInEx.DLLInjector>)（BepInEx6.Il2Cpp 版本）自动完成。

注意，无论如何 [SickoMenu 都不保证与其他模组的兼容性](<https://github.com/g0aty/SickoMenu/blob/main/FAQ.md#q10-does-sickomenu-support-other-mods-and-is-it-planned>)，我们也不会为使用 BepInEx.DLLInjector 提供支持。
