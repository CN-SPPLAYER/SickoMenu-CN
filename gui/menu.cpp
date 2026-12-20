#include "pch-il2cpp.h"
#include "menu.hpp"
#include "imgui/imgui.h"
#include "tabs/about_tab.h"
#include "tabs/doors_tab.h"
#include "tabs/game_tab.h"
#include "tabs/host_tab.h"
#include "tabs/players_tab.h"
#include "tabs/radar_tab.h"
#include "tabs/replay_tab.h"
#include "tabs/esp_tab.h"
#include "tabs/sabotage_tab.h"
#include "tabs/self_tab.h"
#include "tabs/settings_tab.h"
#include "tabs/tasks_tab.h"
#ifdef _DEBUG
#include "tabs/debug_tab.h"
#endif
#include "state.hpp"
#include "gui-helpers.hpp"

namespace Menu {
	static bool openAbout = false;
	static bool openSettings = false;
	static bool openGame = false;
	static bool openSelf = false;
	static bool openRadar = false;
	static bool openReplay = false;
	static bool openEsp = false;
	static bool openPlayers = false;
	static bool openTasks = false;
	static bool openSabotage = false;
	static bool openDoors = false;
	static bool openHost = false;
#ifdef _DEBUG
	static bool openDebug = false;
#endif
	// static std::string searchQuery = (std::string)"";

	struct SearchEntry {
		std::string Name;
		std::string SubGroup; // empty if the tab has no sub-groups or setting isn't mapped
	};

	std::map<std::string, std::vector<SearchEntry>> categories = {
		{"设置", {
			{"聊天时允许激活快捷键", "常规"},
			{"允许点击穿透菜单界面", "常规"}, {"额外命令", "常规"},
			{"启动时始终显示菜单", "常规"}, {"紧急警告", "常规"},
			{"配置", "常规"}, {"帧率过低时自动退出", "常规"}, {"最低帧率", "常规"}, 
			{"设为账号名称", "常规"}, {"设置名称", "常规"}, {"自动设置名称", "常规"}, 
			{"自定义代码", "常规"}, {"替换主播模式大厅代码", "常规"}, {"RGB 大厅代码", "常规"},  
			{"解锁装扮", "常规"}, {"解锁全部成就", "常规"}, {"允许其他模组用户看到你正在使用 SickoMenu", "常规"}, 
			{"伪造访客账号（仅限快捷聊天）", "伪造"}, {"使用自定义好友代码（仅限新/访客账号）", "伪造"}, {"伪造等级", "伪造"},
			{"伪造平台", "伪造"}, {"伪造 PSN 平台 ID", "伪造"},
			{"伪造平台名称", "伪造"}, {"自定义服务器设置", "伪造"}, {"强制 DTLS", "伪造"},
			{"伪造 Xbox 平台 ID", "伪造"}, {"主持时降低反作弊（+25 模式）", "伪造"},
			{"隐藏水印", "自定义"}, {"隐藏模组标记", "自定义"},
			{"菜单主题颜色", "自定义"}, {"渐变主题", "自定义"},
			{"渐变主题", "自定义"}, {"背景匹配主题", "自定义"},
			{"RGB 菜单主题", "自定义"}, {"重置菜单主题", "自定义"},
			{"不透明度", "自定义"}, {"精简主菜单", "自定义"},
			{"显示更多星星", "自定义"}, {"创建游戏菜单星空效果", "自定义"},
			{"查找游戏菜单星空效果", "自定义"},
			{"游戏深色主题", "自定义"},
			{"自定义游戏主题", "自定义"}, {"更改聊天字体", "自定义"},
			{"显示 FPS", "自定义"}, {"显示时间", "自定义"},
			{"浅色模式", "自定义"}, {"显示界面边框", "自定义"},
			{"菜单缩放", "自定义"}, {"禁用动画", "自定义"},
			{"动画速度", "自定义"}, {"圆角半径倍数", "自定义"},
			{"通知对齐方式", "自定义"}, {"同时显示的最大通知数", "自定义"},
			{"角色颜色", "自定义"}, {"其他颜色", "自定义"},
			{"显示/隐藏菜单", "快捷键"}, {"显示/隐藏控制台", "快捷键"},
			{"显示/隐藏雷达", "快捷键"}, {"显示/隐藏回放", "快捷键"},
			{"切换始终显示聊天按钮", "快捷键"}, {"读取幽灵消息", "快捷键"},
			{"紧急模式", "快捷键"}, {"离开游戏", "快捷键"},
			{"启用/禁用 HUD", "快捷键"}, {"自由视角", "快捷键"},
			{"缩放", "快捷键"}, {"穿墙", "快捷键"},
			{"自动击杀", "快捷键"}, {"重置外观", "快捷键"},
			{"立即混淆", "快捷键"}, {"修复所有破坏", "快捷键"},
			{"关闭所有门", "快捷键"}, {"关闭当前房间门", "快捷键"},
			{"完成所有任务", "快捷键"}, {"取消开始游戏", "快捷键"}
		}},
		{"游戏", {
			{"玩家速度倍率", "常规"}, {"击杀距离", "常规"},
			{"倍速", "常规"}, {"修改击杀距离", "常规"}, {"随机颜色", "常规"},
			{"设置颜色", "常规"}, {"抢颜色", "常规"}, {"控制台", "常规"},
			{"重置外观", "常规"}, {"击杀所有人", "常规"}, {"保护所有人", "常规"},
			{"禁用管道", "常规"}, {"钻管道时暂停管道封锁", "常规"},
			{"刷屏报告", "常规"}, {"传送所有人到通风口", "常规"}, {"传送所有人到随机通风口", "常规"},
			{"让所有人爬滑索（从下到上）", "常规"}, {"让所有人爬滑索（从上到下）", "常规"},
			{"为所有人刷屏爬滑索", "常规"}, {"忽略自己（通风口传送）", "常规"}, {"忽略自己（滑索）", "常规"},
			{"刷屏传送所有人到通风口", "常规"}, {"刷屏传送所有人到随机通风口", "常规"},
			{"尝试封禁所有人", "常规"}, {"给予所有人击杀免疫", "常规"}, {"击杀所有船员", "常规"},
			{"击杀所有内鬼", "常规"}, {"把所有人踢出通风口", "常规"},
			{"结束会议", "常规"},
			{"聊天消息", "聊天"}, {"发送", "聊天"}, {"发送 SickoChat", "聊天"}, {"刷屏", "聊天"},
			{"聊天预设", "聊天"}, {"忽略白名单玩家 [封禁/踢出]", "工具"},
			{"尝试崩溃大厅", "工具"}, {"让玩家在随机通风口生成", "工具"},
			{"启用反作弊（SMAC）", "反作弊"},
			{"白名单", "反作弊"}, {"黑名单", "反作弊"},
			{"移除大厅", "工具"}, {"移除地图", "工具"},
			{"封禁所有人", "工具"}, {"踢出所有人", "工具"},
			{"踢出挂机玩家", "工具"}, {"启用挂机通知", "工具"},
			{"仅白名单玩家", "工具"}, {"启用白名单通知", "工具"},
			{"封禁反复重进的玩家", "工具"}, {"按名称检查器警告/踢出", "工具"},
			{"显示玩家数据通知", "工具"}, {"踢出被警告的玩家", "工具"},
			{"封禁被警告的玩家", "工具"}, {"通知被警告玩家", "工具"},
			{"启用临时封禁系统", "工具"}, {"通知被警告玩家", "工具"},
			{"玩家历史", "历史"}, {"大厅历史", "历史"}
		}},
		{"自身", {
			{"最大视野", "视觉"}, {"透视墙壁", "视觉"}, {"禁用 HUD", "视觉"}, {"自由视角", "视觉"},
			{"缩放", "视觉"},
			{"滚轮缩放 / Shift + 滚轮 改变自由视角速度", "视觉"}, {"平滑缩放", "视觉"}, {"缩放时显示阴影", "视觉"},
			{"始终显示聊天按钮", "视觉"}, {"允许在聊天中使用 Ctrl+(C/V)", "视觉"},
			{"读取幽灵消息", "视觉"}, {"收发 SickoChat 消息", "视觉"},
			{"移动对局信息指南 HUD 按钮", "视觉"}, {"自定义名称", "视觉"},
			{"为所有人自定义名称", "视觉"}, {"显示角色", "视觉"},
			{"本地化角色名称", "视觉"}, {"缩写角色名称", "视觉"},
			{"名称旁显示玩家颜色圆点", "视觉"}, {"大厅中显示玩家信息", "视觉"},
			{"显示大厅信息", "视觉"}, {"隐藏白名单玩家信息", "视觉"},
			{"显示投票", "视觉"}, {"显示匿名投票", "视觉"},
			{"看见幽灵", "视觉"}, {"看见幻影", "视觉"},
			{"看见通风口内的玩家", "视觉"}, {"看见保护状态", "视觉"},
			{"看见击杀冷却", "视觉"}, {"看破伪装", "视觉"},
			{"禁用击杀动画", "视觉"}, {"禁用大厅音乐", "视觉"},
			{"旧版延迟显示", "视觉"}, {"显示房主", "视觉"},
			{"显示投票踢人", "视觉"}, {"显示聊天冷却", "视觉"}, {"扩展聊天字符上限", "视觉"}, {"退出会议", "视觉"},
			{"解锁通风口", "工具"}, {"在通风口和变形时可移动", "工具"}, {"始终可移动", "工具"},
			{"角色技能无视通讯破坏", "工具"}, {"存活时无投票限制", "工具"},
			{"断开连接时复制大厅代码", "工具"}, {"穿墙", "工具"},
			{"无搜寻者动画", "工具"}, {"更好的聊天通知", "工具"}, {"更好的大厅代码输入", "工具"}, {"扩展通知", "工具"},
			{"更好的消息音效", "工具"}, {"游戏结束后自动重连", "工具"},
			{"禁用噤声动画", "工具"}, {"控制宠物", "工具"},
			/*{"自动击杀", "工具"}, */{"杀人后自动报告尸体", "工具"}, {"防止自报尸体", "工具"},
			{"假装存活", "工具"}, {"上帝模式", "工具"}, {"传送", "工具"}, {"旋转所有人", "工具"},
			{"选择角色", "工具"}, {"设置角色", "工具"}, {"设置假角色", "工具"}, {"自动设置假角色", "工具"},
			{"无限紧急会议", "角色"}, {"无梯子/滑索冷却", "角色"},
			{"无通风口冷却", "角色"}, {"无限通风时间", "角色"},
			{"无生命体征冷却", "角色"}, {"无限电量", "角色"},
			{"无追踪冷却", "角色"}, {"无限追踪", "角色"},
			{"无审讯冷却", "角色"}, {"无任务要求", "角色"},
			{"无保护冷却", "角色"}, {"无刷新冷却", "角色"}, {"无击杀冷却", "角色"},
			{"击杀其他内鬼", "角色"}, {"击杀距离", "角色"},
			{"内鬼可做任务", "角色"}, {"无变形动画", "角色"}, {"无限变形持续时间", "角色"},
			{"循环器", "随机化"}, {"会议中循环", "随机化"},
			{"在玩家间循环", "随机化"}, {"为所有人循环", "随机化"},
			{"混淆器 (随时随机化外观)", "随机化"},
			{"装扮预设", "随机化"}, {"无断线惩罚", "防漏洞"},
			{"抵抗针对性破坏 (非房主)", "防漏洞"}, {"抵抗未授权传送", "防漏洞"},
			{"抵抗未授权滑索", "防漏洞"}, {"抵抗封禁尝试", "防漏洞"},
			{"忽略未授权的消失请求", "防漏洞"}, {"抵抗针对自己的投票踢出", "防漏洞"},
			{"防止炸房尝试", "防漏洞"}, {"防止针对任何人的通风口传送漏洞", "防漏洞"},
			{"文本编辑器", "文本编辑器"}
		}},
		{"雷达", {
			{"显示雷达", ""}, {"显示尸体", ""}, {"显示幽灵", ""},
			{"右键点击传送", ""}, {"(Shift + 左键) 关闭房间门", ""},
			{"会议期间隐藏雷达", ""}, {"绘制玩家图标", ""}, {"锁定雷达位置", ""}, {"显示边框", ""},
			{"雷达颜色", ""}
		}},
		{"回放", {
			{"显示回放", ""}, {"仅显示最近秒数", ""}, {"会议后清除", ""},
			{"绘制玩家图标", ""}, {"回放地图颜色", ""}
		}},
		{"ESP", {
			{"显示 ESP", ""}, {"显示玩家", ""},
			{"显示幽灵", ""}, {"显示尸体", ""},
			{"显示追踪线与文字阴影", ""}, {"追踪线粗细", ""}, {"文字大小", ""},
			{"会议期间隐藏", ""}, {"显示方框", ""},
			{"显示追踪线", ""}, {"显示距离", ""},
			{"使用角色颜色代替玩家颜色", ""},
			{"显示船员", ""}, {"显示内鬼", ""},
		}},
		{"玩家", {
			{"召开会议", "玩家"}, {"全体跳过投票", "玩家"},
			{"报告尸体", "玩家"}, {"观战", "玩家"},
			{"击杀", "玩家"}, {"远程击杀", "玩家"},
			{"踢出", "玩家"}, {"投票踢出", "玩家"},
			{"尝试封禁", "玩家"}, {"封禁", "玩家"},
			{"黑名单", "玩家"}, {"白名单", "玩家"},
			{"变形", "玩家"}, {"保护", "玩家"},
			{"投票免疫", "玩家"}, {"传送到通风口", "玩家"}, {"传送到随机通风口", "玩家"},
			{"强制攀爬滑索", "玩家"}, {"刷屏攀爬滑索", "玩家"},
			{"刷屏传送到通风口", "玩家"}, {"刷屏传送到随机通风口", "玩家"},
			{"给予击杀免疫", "玩家"}, {"移除击杀免疫", "玩家"},
			{"警告", "玩家"},
			{"以该玩家发送空白聊天", "恶搞"}, {"强制该玩家召开会议", "恶搞"},
			{"自我报告", "恶搞"}, {"复制装扮", "恶搞"},
			{"装扮窃取", "恶搞"}, {"装扮重置", "恶搞"},
			{"循环击杀", "恶搞"}, {"将玩家变形为", "恶搞"},
			{"取消玩家变形", "恶搞"}, {"将玩家变为", "恶搞"},
			{"重置玩家", "恶搞"}, {"将所有人变形为", "恶搞"},
			{"取消所有人变形", "恶搞"}, {"将所有人变成", "恶搞"},
			{"重置所有人", "恶搞"}, {"投票放逐", "恶搞"},
			{"传送到该玩家", "恶搞"}, {"附着到", "恶搞"},
			{"变成幽灵", "恶搞"}, {"设置角色", "恶搞"},
			{"清空任务列表", "恶搞"}, {"刷屏任务列表", "恶搞"},
			{"强制颜色", "恶搞"}, {"随机颜色", "恶搞"}, {"循环颜色", "恶搞"},
			{"私语", "恶搞"}, {"循环颜色", "恶搞"},
			{"窃取数据", "信息"}, {"复制 PUID", "信息"},
			{"复制好友代码", "信息"}, {"举报玩家", "信息"},
			{"临时封禁", "信息"}, {"角色", "信息"},
		}},
		{"任务", {
			{"消耗躲藏计时器", ""}, {"完成所有任务", ""},
			{"清空所有人的任务列表", ""}, {"刷屏所有人的任务列表", ""},
			{"绕过视觉任务关闭限制", ""}, {"播放医疗室扫描动画", ""},
			{"播放护盾动画", ""}, {"播放垃圾桶动画", ""},
			{"播放武器动画", ""}, {"假装摄像头正在使用", ""},
			{"任务执行者", ""}, {"禁用任务", ""}
		}},
		{"破坏", {
			{"禁用破坏", ""}, {"自动修复破坏", ""}, {"修复破坏", ""}, {"全部破坏", ""},
			{"随机破坏", ""}, {"破坏灯光", ""}, {"破坏反应堆", ""}, {"破坏地震稳定器", ""},
			{"破坏坠毁航线", ""}, {"破坏氧气", ""}, {"启动蘑菇混乱", ""},
			{"破坏通讯", ""}, {"禁用灯光", ""}, {"禁用灯光 [自动移动开关]", ""},
			{"禁用通讯修复", ""}, {"刷屏破坏反应堆", ""}, {"刷屏破坏氧气", ""}, {"无限蘑菇混乱", ""}
		}},
		{"门", {
			{"关闭所有门", ""}, {"关闭房间门", ""}, {"固定所有门", ""}, {"取消固定所有门", ""}, {"使用时自动开门", ""}
		}},
		{"房主", {
			{"选择角色", "工具"}, {"禁用角色选择", "工具"}, {"随机化角色", "工具"}, {"隐藏角色列表", "工具"},
			{"自定义内鬼数量", "工具"}, {"内鬼数量", "工具"}, {"始终分配角色", "工具"}, {"强制开始游戏", "工具"},
			{"取消开始游戏", "工具"}, {"始终允许开始按钮", "工具"},
			{"修改开始倒计时", "工具"}, {"玩家加入时不重置开始状态", "工具"},
			{"禁用会议", "工具"}, {"禁用破坏", "工具"}, {"禁用所有投票踢人", "工具"}, {"禁用游戏结束", "工具"}, {"结束游戏", "工具"},
			{"刷移动平台", "工具"}, {"结束会议", "工具"}, {"禁用游戏结束", "工具"}, {"结束游戏", "工具"},
			{"烟花", "工具"}, {"允许玩家以偏好颜色加入", "工具"}, {"强制所有人颜色", "工具"},
			{"设置所有人颜色", "工具"}, {"随机化所有人颜色", "工具"}, {"解锁击杀按钮", "工具"},
			{"游戏模式", "工具"}, {"游戏时长", "工具"}, {"观战模式", "工具"}, {"显示大厅计时器", "工具"}, {"自动开始游戏", "工具"},
			{"显示大厅计时器", "工具"}, {"自动开始游戏", "工具"}, {"观战模式", "工具"},
			{"隐身时击杀", "工具"}, {"绕过守护天使保护", "工具"}, {"等级刷取", "工具"},
			{"解锁击杀按钮", "工具"}, {"允许在大厅击杀", "工具"}, {"隐身时击杀", "工具"},
			{"禁用破坏", "设置"}, {"房主预设", "设置"}, {"隐身时击杀", "设置"},
			{"游戏选项", "设置"},
			{"生成大厅", "生成/移除"}, {"移除大厅", "生成/移除"},
			{"生成地图", "生成/移除"}, {"移除地图", "生成/移除"}, {"移除当前地图全部", "生成/移除"},
			{"移除所有大厅", "生成/移除"}, {"移除所有地图", "生成/移除"},
			{"角色", "管理"}, {"等级组", "管理"},
		}},
#ifdef _DEBUG
		{"调试", {
			{"启用遮挡剔除", ""}, {"强制加载设置", ""}, {"强制保存设置", ""}, {"清空 RPC 队列", ""},
			{"记录 Unity 调试消息", ""}, {"记录 Hook 调试消息", ""},
			{"显示示例通知", ""}, {"显示示例通知（长消息）", ""},
			{"回放", ""}, {"颜色", ""}, {"性能分析", ""},
			{"实验功能", ""}, {"启用反作弊（SMAC）", ""}, {"积分系统（仅限主持时）", ""}
		}},
#endif
		// Add more settings here as needed
	};

	void CloseAllOtherTabs(Tabs openTab) {
		openAbout = openTab == Tabs::About;
		openSettings = openTab == Tabs::Settings;
		openGame = openTab == Tabs::Game;
		openSelf = openTab == Tabs::Self;
		openRadar = openTab == Tabs::Radar;
		openReplay = openTab == Tabs::Replay;
		openEsp = openTab == Tabs::Esp;
		openPlayers = openTab == Tabs::Players;
		openTasks = openTab == Tabs::Tasks;
		openSabotage = openTab == Tabs::Sabotage;
		openDoors = openTab == Tabs::Doors;
		openHost = openTab == Tabs::Host;
#ifdef _DEBUG
		openDebug = openTab == Tabs::Debug;
#endif
	}

	int DEFAULT_MENU_WIDTH = 600;
	int DEFAULT_MENU_HEIGHT = 450;

	void Init() {
		ImGui::SetNextWindowSize(ImVec2((float)DEFAULT_MENU_WIDTH, (float)DEFAULT_MENU_HEIGHT) * State.dpiScale, ImGuiCond_None);
		ImGui::SetNextWindowBgAlpha(State.MenuThemeColor.w);
	}

	bool init = false;
	bool firstRender = true;
	bool isPanicWarning = false;

	std::string ToLower(const std::string& str) {
		std::string lowerStr = str;
		std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
		return lowerStr;
	}

	static std::string StrRev(std::string str) {
		std::string new_str = str;
		std::reverse(new_str.begin(), new_str.end());
		return new_str;
	}

	Tabs CategoryNameToTab(const std::string& name) {
		if (name == "设置") return Tabs::Settings;
		if (name == "游戏") return Tabs::Game;
		if (name == "自身") return Tabs::Self;
		if (name == "雷达") return Tabs::Radar;
		if (name == "回放") return Tabs::Replay;
		if (name == "ESP") return Tabs::Esp;
		if (name == "玩家") return Tabs::Players;
		if (name == "任务") return Tabs::Tasks;
		if (name == "破坏") return Tabs::Sabotage;
		if (name == "门") return Tabs::Doors;
		if (name == "房主") return Tabs::Host;
#ifdef _DEBUG
		if (name == "调试") return Tabs::Debug;
#endif
		return Tabs::About;
	}

	bool IsTabUsable(Tabs tab) {
		if (tab == Tabs::About || tab == Tabs::Settings || tab == Tabs::Game || tab == Tabs::Self ||
			tab == Tabs::Radar || tab == Tabs::Replay || tab == Tabs::Esp) return true;

		if ((IsInGame() || IsInLobby()) && tab == Tabs::Players) return true;

		if (((IsInGame() && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) || (IsInLobby() && IsHost())) &&
			tab == Tabs::Tasks) return true;

		if ((IsInGame() && ShipStatus__TypeInfo->static_fields->Instance != NULL) &&
			tab == Tabs::Sabotage) return true;

		if ((IsInGame() && !State.mapDoors.empty()) && tab == Tabs::Doors) return true;

		if (IsHost() && tab == Tabs::Host) return true;

#ifdef _DEBUG
		if (tab == Tabs::Debug) return true;
#endif

		return false;
	}

	void OpenTabSubGroup(const std::string& tabName, const std::string& subGroup) {
		if (subGroup.empty()) return;
		if (tabName == "设置") SettingsTab::OpenSubGroup(subGroup);
		else if (tabName == "游戏") GameTab::OpenSubGroup(subGroup);
		else if (tabName == "自身") SelfTab::OpenSubGroup(subGroup);
		else if (tabName == "玩家") PlayersTab::OpenSubGroup(subGroup);
		else if (tabName == "房主") HostTab::OpenSubGroup(subGroup);
	}

	void RenderSearchResults() {
		if (State.searchQuery.size() == 0) return;

		std::string lowerQuery = ToLower(State.searchQuery);

		// category name -> first matching sub-group found for it
		std::vector<std::pair<std::string, std::string>> searchResults = {};

		for (const auto& category : categories) {
			for (const auto& entry : category.second) {
#ifdef _DEBUG
				if (category.first == "调试" && !State.showDebugTab) continue;
#endif
				if (ToLower(entry.Name).find(lowerQuery) != std::string::npos) {
					searchResults.push_back({ category.first, entry.SubGroup });
					break;
				}
			}
		}
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 0.f), "space");
		if (searchResults.size() == 0) BoldText("无结果。");
		else {
			BoldText(("搜索结果" + std::string(searchResults.size() == 1 ? "" : "")).c_str());
			for (auto& [tabName, subGroup] : searchResults) {
				std::string label = /*subGroup.empty() ? */tabName/* : (tabName + " > " + subGroup)*/;
				if (ImGui::Selectable((label + "##searchresult").c_str())) {
					Tabs selectedTab = CategoryNameToTab(tabName);
					if (IsTabUsable(selectedTab)) {
						CloseAllOtherTabs(selectedTab);
						OpenTabSubGroup(tabName, subGroup);
					}
				}
			}
		}
	}

	struct Snowflake {
		ImVec2 pos = ImVec2(0.f, 0.f);
		int radius = 2;
		int hSpeed = 0;
		int vSpeed = 45;
		float opacity = 0.5;
	};

	void RandomizeSnowflakeParameters(Snowflake* flake) {
		flake->pos.x = (float)randi(0, DEFAULT_MENU_WIDTH);
		flake->pos.y = (float)randi(0, DEFAULT_MENU_HEIGHT / 5); // force the snowflakes to "respawn" near the top of the window, since the top looks empty otherwise
		flake->radius = randi(2, 4);
		flake->hSpeed = randi(-3, 3);
		flake->vSpeed = randi(30, 60);
		flake->opacity = randi(25, 75) / 100.f;
	}

	bool snowInit = false;
	std::vector<Snowflake> snowflakes;
	static int MAX_SNOWFLAKES = 100;

	void RenderMenuSnow(ImGuiWindow* window) {
		// OMG THOSE WHO SNOW MANGO MANGO 67 PHONK
		if (!State.WinterMode || !State.MenuSnowAnimations) return;

		ImVec2 winSize = ImGui::GetWindowSize();
		ImVec2 winMin = window->InnerRect.Min;
		ImVec2 winMax = window->InnerRect.Max;

		if (!snowInit) {
			snowInit = true;

			for (size_t i = 0; i < MAX_SNOWFLAKES; ++i) {
				Snowflake flake;

				flake.pos = ImVec2((float)randi(0, DEFAULT_MENU_WIDTH), (float)randi(0, DEFAULT_MENU_HEIGHT));
				flake.radius = randi(2, 4);
				flake.hSpeed = randi(-3, 3);
				flake.vSpeed = randi(30, 60);
				flake.opacity = randi(25, 75) / 100.f;

				snowflakes.push_back(flake);
			}
		}

		auto drawList = window->DrawList;

		float dt = ImGui::GetIO().DeltaTime;

		for (size_t i = 0; i < MAX_SNOWFLAKES; ++i) {
			Snowflake flake = snowflakes[i];
			flake.pos.x += flake.hSpeed * dt;
			flake.pos.y += flake.vSpeed * dt;

			// randomize the parameters, so it doesn't feel like the same snowflakes are getting repeated over and over again

			if (flake.pos.x < 0 || flake.pos.x > DEFAULT_MENU_WIDTH || flake.pos.y > DEFAULT_MENU_HEIGHT)
				RandomizeSnowflakeParameters(&flake);

			snowflakes[i] = flake;

			drawList->AddCircleFilled(winMin + flake.pos * State.dpiScale, flake.radius * State.dpiScale, ImGui::ColorConvertFloat4ToU32(ImVec4(1.f, 1.f, 1.f, flake.opacity)));
		}
	}

	void Render() {
		try {
			if (!init)
				Menu::Init();
			std::string modText = std::format("SickoMenu {}", State.SickoVersion);
			ImGui::Begin("SickoMenu", &State.ShowMenu, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollWithMouse);

			RenderMenuSnow(ImGui::GetCurrentWindow());

			static ImVec4 titleCol = State.MenuThemeColor;
			if (State.RgbMenuTheme)
				titleCol = State.RgbColor;
			else
				titleCol = State.GradientMenuTheme ? State.MenuGradientColor : State.MenuThemeColor;
			titleCol.w = 1.f;
			ImGui::TextColored(titleCol, modText.c_str());
			ImVec4 DiddyCol = ImVec4(0.79f, 0.03f, 1.f, 1.f);
			/*if (State.AprilFoolsMode) {
				ImGui::SameLine(0.f, 0.f);
				if (State.DiddyPartyMode) ImGui::TextColored(DiddyCol, " [Diddy Party Mode]");
				else ImGui::TextColored(DiddyCol, IsChatCensored() || IsStreamerMode() ? " [F***son Mode]" : " [Fuckson Mode]");
			}*/
			ImGui::SameLine(ImGui::GetWindowWidth() - 19 * State.dpiScale);
			if (ImGui::Button("-")) State.ShowMenu = false; //minimize button
			//ImGui::BeginTabBar("AmongUs#TopBar", ImGuiTabBarFlags_NoTabListScrollingButtons);
			ImGui::BeginChild("###SickoMenu", ImVec2(90 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
			// Search field
			ImGui::SetNextItemWidth(70 * State.dpiScale); // Adjust the width of the input box
			if (InputStringWithHint("##Search", "搜索...", &State.searchQuery)/* && State.AprilFoolsMode*/) {
				/*if (ToLower(searchQuery) == StrRev("nosduh")) {
					State.AprilFoolsMode = !State.AprilFoolsMode;
					if (!State.AprilFoolsMode) State.DiddyPartyMode = false;
				}
				if (ToLower(searchQuery) == StrRev("yddid")) {
					State.DiddyPartyMode = !State.DiddyPartyMode;
				}*/
			}
			ImGui::SameLine(0.f, 2.f);
			if (ColoredButton(ImVec4(1.f, 0.f, 0.f, 1.f), "\u00D7")) {
				State.searchQuery = "";
			}

			if (ImGui::Selectable("关于", openAbout)) {
				CloseAllOtherTabs(Tabs::About);
			}
			if (ImGui::Selectable("设置", openSettings)) {
				CloseAllOtherTabs(Tabs::Settings);
			}
			if (ImGui::Selectable("游戏", openGame)) {
				CloseAllOtherTabs(Tabs::Game);
			}
			if (ImGui::Selectable("自身", openSelf)) {
				CloseAllOtherTabs(Tabs::Self);
			}
			if (ImGui::Selectable("雷达", openRadar)) {
				CloseAllOtherTabs(Tabs::Radar);
			}
			if (ImGui::Selectable("回放", openReplay)) {
				CloseAllOtherTabs(Tabs::Replay);
			}
			if (ImGui::Selectable("ESP", openEsp)) {
				CloseAllOtherTabs(Tabs::Esp);
			}
			if ((IsInGame() || IsInLobby()) && ImGui::Selectable("玩家", openPlayers)) {
				CloseAllOtherTabs(Tabs::Players);
			}
			if (((IsInGame() && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) || (IsInLobby() && IsHost())) && ImGui::Selectable("任务", openTasks)) {
				CloseAllOtherTabs(Tabs::Tasks);
			}
			if (IsInGame() && ShipStatus__TypeInfo->static_fields->Instance != NULL && ImGui::Selectable("破坏", openSabotage)) {
				CloseAllOtherTabs(Tabs::Sabotage);
			}
			if ((IsInGame() && !State.mapDoors.empty()) && ImGui::Selectable("门", openDoors)) {
				CloseAllOtherTabs(Tabs::Doors);
			}
			if (IsHost() && ImGui::Selectable("房主", openHost)) {
				CloseAllOtherTabs(Tabs::Host);
			}
#ifdef _DEBUG
			if (State.showDebugTab && ImGui::Selectable("调试", openDebug)) {
				CloseAllOtherTabs(Tabs::Debug);
			}
#endif
			RenderSearchResults();

			ImVec4 PanicCol = ImVec4(1.f, 0.f, 0.f, 1.f);
			ImVec4 GreenCol = ImVec4(0.f, 1.f, 0.f, 1.f);
			if (!isPanicWarning) {
				ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() - 90 * State.dpiScale, ImGui::GetWindowHeight() - 20 * State.dpiScale));
				if (/*!State.AprilFoolsMode && */ColoredButton(PanicCol, "禁用菜单")) {
					isPanicWarning = State.PanicWarning;
					if (!State.PanicWarning) {
						State.PanicMode = true;
						State.MIG_ThemeChanged = true;
						if (State.NoDisguises) State.noDisguisesUpdateFlag = true;
						if (State.ControlPet) State.DisableControlPetHand = true;
					}
				}
				/*if (State.AprilFoolsMode && ColoredButton(DiddyCol,State.DiddyPartyMode ? "Rizz Up Diddy" : 
						StrRev(std::format("nosduH {}F", IsChatCensored() || IsStreamerMode() ? "***" : "kcu")).c_str())) {
					isPanicWarning = State.PanicWarning;
					if (!State.PanicWarning) State.PanicMode = true;
				}*/
			}
			else {
				bool panicKeybind = State.KeyBinds.Toggle_Sicko != 0x00;
				ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() - 90 * State.dpiScale,
					ImGui::GetWindowHeight() - 65 * State.dpiScale));
				if (!panicKeybind) {
					ImGui::TextColored(PanicCol, "未设置紧急");
					ImGui::TextColored(PanicCol, "快捷键！");
				}
				else {
					ImGui::TextColored(PanicCol, ("按 " + (std::string)KeyBinds::ToString(State.KeyBinds.Toggle_Sicko)).c_str());
					ImGui::TextColored(PanicCol, ("重新启用！"));
				}
				ImGui::TextColored(PanicCol, "继续？");
				if (ColoredButton(PanicCol, "是")) {
					isPanicWarning = false;
					State.PanicMode = true;
					State.MIG_ThemeChanged = true;
					if (State.ControlPet) State.DisableControlPetHand = true;
				}
				ImGui::SameLine();
				if (ColoredButton(GreenCol, "否")) {
					isPanicWarning = false;
				}
			}

			if (firstRender) {
				firstRender = false;
				CloseAllOtherTabs(Tabs::About); //welcome the user on startup
			}
			//ImGui::EndTabBar();
			ImGui::EndChild();

			//open respective tabs
			if (openAbout) AboutTab::Render();
			else {
				if (!State.HasOpenedMenuBefore) State.HasOpenedMenuBefore = true;
			}
			if (openSettings) SettingsTab::Render();
			if (openGame) GameTab::Render();
			if (openSelf) SelfTab::Render();
			if (openRadar) RadarTab::Render();
			if (openReplay) ReplayTab::Render();
			if (openEsp) EspTab::Render();
			if (openPlayers) {
				if (IsInGame() || IsInLobby()) PlayersTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openTasks) {
				if ((IsInGame() && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) || (IsInLobby() && IsHost())) TasksTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openSabotage) {
				if (IsInGame()) SabotageTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openDoors) {
				if (IsInGame() && !State.mapDoors.empty()) DoorsTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openHost) {
				if (IsHost()) HostTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
#ifdef _DEBUG
			if (openDebug) {
				if (State.showDebugTab) DebugTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
#endif

			ImGui::End();
		}
		catch (...) {
			LOG_ERROR("Exception occurred when rendering menu");
		}
	}
}
