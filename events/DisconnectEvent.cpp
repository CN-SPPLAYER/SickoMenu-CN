#include "pch-il2cpp.h"
#include "_events.h"
#include "utility.h"

DisconnectEvent::DisconnectEvent(const EVENT_PLAYER& source) : EventInterface(source, EVENT_TYPES::EVENT_DISCONNECT) { }

void DisconnectEvent::Output() {
	ImGui::TextColored(AmongUsColorToImVec4(GetPlayerColor(source.colorId)), source.playerName.c_str());
	if (IsColorBlindMode()) {
		ImGui::SameLine();
		ImGui::Text(("(" + GetColorName(source.colorId) + ")").c_str());
	}
	ImGui::SameLine();
	ImGui::Text("已离开游戏");
	ImGui::SameLine();
	ImGui::Text("[%s 前]", std::format("{:%OM:%OS}", (std::chrono::system_clock::now() - this->timestamp)).c_str());
}

void DisconnectEvent::ColoredEventOutput() {
	ImGui::Text("[");
	ImGui::SameLine();
	ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 1.f), "断开连接");
	ImGui::SameLine();
	ImGui::Text("]");
}