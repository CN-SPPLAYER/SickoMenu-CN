#pragma once
#include "utility.h"

namespace PlayersTab {
	const std::vector<const char*> FAKEROLES = { "船员", "内鬼", "科学家", "工程师", "守护天使", "变形者", "船员幽灵", "内鬼幽灵", "噪音制造者", "幻影", "追踪者", "侦探", "毒蛇", "审判者", "影响者" };
	const std::vector<const char*> GHOSTROLES = { "守护天使", "船员幽灵", "内鬼幽灵", "影响者" };
	const std::vector<const char*> SHIPVENTS = { "管理室", "走廊", "餐厅", "电力室", "上引擎室", "保安室", "医疗室", "武器室", "下反应堆", "下引擎室", "护盾室", "上反应堆", "上导航室", "下导航室" };
	const std::vector<const char*> HQVENTS = { "阳台", "餐厅", "反应堆", "实验室", "办公室", "管理室", "温室", "医疗室", "消毒室", "更衣室", "发射台" };
	const std::vector<const char*> PBVENTS = { "保安室", "电力室", "氧气室", "通讯室", "办公室", "管理室", "实验室", "熔岩池", "储藏室", "右地震台", "左地震台", "管理室外" };
	const std::vector<const char*> AIRSHIPVENTS = { "金库", "驾驶舱", "观景台", "引擎室", "厨房", "下主厅", "上主厅", "右间隙室", "左间隙室", "淋浴间", "档案室", "货舱" };
	const std::vector<const char*> FUNGLEVENTS = { "通讯室", "厨房", "瞭望台", "宿舍外", "实验室", "丛林（实验室）", "丛林（温室）", "戏水区", "餐厅" };
	const std::vector<const char*> COLORS = { "红色", "蓝色", "绿色", "粉色", "橙色", "黄色", "黑色", "白色", "紫色", "棕色", "青色", "黄绿色", "栗色", "玫瑰色", "香蕉色", "灰色", "棕褐色", "珊瑚色", "Fortegreen" };
	const ColorMapping COLOR_NAMES_COLOR[] = {
		{"红色",			    ImColor::ImColor(0xFF1111C6)}, // 0xAABBGGRR
		{"蓝色",			ImColor::ImColor(0xFFD22E13)},
		{"绿色",			ImColor::ImColor(0xFF2D8011)},
		{"粉色",			ImColor::ImColor(0xFFBB54EE)},
		{"橙色",			ImColor::ImColor(0xFF0D7DF0)},
		{"黄色",			ImColor::ImColor(0xFF57F6F6)},
		{"黑色",			ImColor::ImColor(0xFF4E473F)},
		{"白色",			ImColor::ImColor(0xFFF1E1D7)},
		{"紫色",			ImColor::ImColor(0xFFBC2F6B)},
		{"棕色",			ImColor::ImColor(0xFF1E4971)},
		{"青色",			ImColor::ImColor(0xFFDDFF38)},
		{"黄绿色",			ImColor::ImColor(0xFF39F050)},
		{"栗色",			ImColor::ImColor(0xFF2E1D5F)},
		{"玫瑰色",			ImColor::ImColor(0xFFD3C0EC)},
		{"香蕉色",			ImColor::ImColor(0xFFA8E7F0)},
		{"灰色",			ImColor::ImColor(0xFF938575)},
		{"棕褐色",			    ImColor::ImColor(0xFF778891)},
		{"珊瑚色",			ImColor::ImColor(0xFF6464D7)},
		{"Fortegreen",      ImColor::ImColor(0xFF62A626)},
	};
	void Render();
	void OpenSubGroup(const std::string& name);
}