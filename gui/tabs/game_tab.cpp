#include "pch-il2cpp.h"
#include "game_tab.h"
#include "game.h"
#include "gui-helpers.hpp"
#include "utility.h"
#include "state.hpp"
#include "logger.h"
#include "toasts.hpp"

static std::string strToLower(std::string str) {
    std::string new_str = "";
    for (auto i : str) {
        new_str += char(std::tolower(i));
    }
    return new_str;
}

namespace GameTab {
    enum Groups {
        General,
        Chat,
        Anticheat,
        Utils,
        History,
        Options
    };

    static bool openGeneral = true;
    static bool openChat = false;
    static bool openAnticheat = false;
    static bool openUtils = false;
    static bool openHistory = false;
    static bool openOptions = false;

    void CloseOtherGroups(Groups group) {
        openGeneral = group == Groups::General;
        openChat = group == Groups::Chat;
        openAnticheat = group == Groups::Anticheat;
        openUtils = group == Groups::Utils;
        openHistory = group == Groups::History;
        openOptions = group == Groups::Options;
    }

    void OpenSubGroup(const std::string& name) {
        if (name == "常规") CloseOtherGroups(Groups::General);
        else if (name == "聊天") CloseOtherGroups(Groups::Chat);
        else if (name == "反作弊") CloseOtherGroups(Groups::Anticheat);
        else if (name == "工具") CloseOtherGroups(Groups::Utils);
        else if (name == "历史") CloseOtherGroups(Groups::History);
        else if (name == "选项" && (GameOptions().HasOptions() && (IsInGame() || IsInLobby()))) CloseOtherGroups(Groups::Options);
    }

    void Render() {
        ImGui::SameLine(100 * State.dpiScale);
        ImGui::BeginChild("###GameButtons", ImVec2(500 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
        if (TabGroup("常规", openGeneral)) {
            CloseOtherGroups(Groups::General);
        }
        ImGui::SameLine();
        if (TabGroup("聊天", openChat)) {
            CloseOtherGroups(Groups::Chat);
        }
        ImGui::SameLine();
        if (TabGroup("反作弊", openAnticheat)) {
            CloseOtherGroups(Groups::Anticheat);
        }
        ImGui::SameLine();
        if (TabGroup("工具", openUtils)) {
            CloseOtherGroups(Groups::Utils);
        }
        ImGui::SameLine();
        if (TabGroup("历史", openHistory)) {
            CloseOtherGroups(Groups::History);
        }

        if (GameOptions().HasOptions() && (IsInGame() || IsInLobby())) {
            ImGui::SameLine();
            if (TabGroup("选项", openOptions)) {
                CloseOtherGroups(Groups::Options);
            }
        }

        enum WarnViewType {
            WarnView_List = 0,
            WarnView_Manual,
            WarnView_COUNT
        };

        static int selectedWarnView = 0;
        const char* warnViewModes[WarnView_COUNT] = {
            "列表视图",
            "手动警告"
        };

        ImGui::BeginChild("###Game", ImVec2(500 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
        if (openGeneral) {
            ImGui::Dummy(ImVec2(2, 2) * State.dpiScale);
            if (SteppedSliderFloat("玩家速度倍率", &State.PlayerSpeed, 0.f, 10.f, 0.05f, "%.2fx", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_NoInput)) {
                State.PrevPlayerSpeed = State.PlayerSpeed;
            }
            if (SteppedSliderFloat("击杀距离", &State.KillDistance, 0.f, 20.f, 0.1f, "%.1f m", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_NoInput)) {
                State.PrevKillDistance = State.KillDistance;
            }
            /*if (GameOptions().GetGameMode() == GameModes__Enum::Normal) {
                if (CustomListBoxInt("Task Bar Updates", &State.TaskBarUpdates, TASKBARUPDATES, 225 * State.dpiScale))
                    State.PrevTaskBarUpdates = State.TaskBarUpdates;
            }*/
            /*if (ToggleButton("No Ability Cooldown", &State.NoAbilityCD)) {
                State.Save();
            }
            ImGui::SameLine();*/
            if (ToggleButton("倍速", &State.MultiplySpeed)) {
                State.Save();
            }
            ImGui::SameLine();
            if (ToggleButton("修改击杀距离", &State.ModifyKillDistance)) {
                State.Save();
            }

            ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);
            ImGui::Separator();
            ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);

            if (IsHost() || !State.SafeMode) {
                CustomListBoxIntColored(" ", &State.SelectedColorId, HOSTCOLORS, 85.0f * State.dpiScale, ImVec4(0.f, 0.f, 0.f, 0.f), 0, "", COLOR_NAMES_COLOR, IM_ARRAYSIZE(COLOR_NAMES_COLOR));
            }
            else {
                if (State.SelectedColorId >= (int)COLORS.size()) State.SelectedColorId = 0;
                CustomListBoxIntColored(" ", &State.SelectedColorId, COLORS, 85.0f * State.dpiScale, ImVec4(0.f, 0.f, 0.f, 0.f), 0, "", COLOR_NAMES_COLOR, IM_ARRAYSIZE(COLOR_NAMES_COLOR));
            }
            ImGui::SameLine();
            if (AnimatedButton("随机颜色"))
            {
                State.SelectedColorId = GetRandomColorId();
            }

            if (IsInGame() || IsInLobby()) {
                ImGui::SameLine();
                if (AnimatedButton("设置颜色"))
                {
                    if (IsHost() || !State.SafeMode) {
                        if (IsInGame())
                            State.rpcQueue.push(new RpcForceColor(*Game::pLocalPlayer, State.SelectedColorId));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcForceColor(*Game::pLocalPlayer, State.SelectedColorId));
                    }
                    else if (IsColorAvailable(State.SelectedColorId)) {
                        if (IsInGame())
                            State.rpcQueue.push(new RpcSetColor(State.SelectedColorId));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcSetColor(State.SelectedColorId));
                    }
                }
            }
            ImGui::SameLine();
            if (ToggleButton("抢颜色", &State.SnipeColor)) {
                State.Save();
            }

            if (ToggleButton("控制台", &State.ShowConsole)) {
                State.Save();
            }
            ImGui::SameLine();
            if (ToggleButton("以提示显示控制台事件", &State.ShowConsoleEventsAsToasts)) {
                State.Save();
            }

            /*if (ToggleButton("Auto-Join", &State.AutoJoinLobby))
                State.Save();
            ImGui::SameLine();
            if (InputString("Lobby Code", &State.AutoJoinLobbyCode))
                State.Save();

            if (AnimatedButton("Join Lobby")) {
                AmongUsClient_CoJoinOnlineGameFromCode(*Game::pAmongUsClient,
                    GameCode_GameNameToInt(convert_to_string(State.AutoJoinLobbyCode), NULL),
                    NULL);
            }*/


            if ((IsInGame() || IsInLobby()) && AnimatedButton("重置外观"))
            {
                ControlAppearance(false);
            }


            if (IsInGame() && (IsHost() || !State.SafeMode) && AnimatedButton("击杀所有人")) {
                for (auto player : GetAllPlayerControl()) {
                    if (IsInGame() && (IsHost() || !State.SafeMode)) {
                        if (IsInGame())
                            State.rpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                    }
                    else {
                        if (IsInGame())
                            State.rpcQueue.push(new FakeMurderPlayer(*Game::pLocalPlayer, player));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new FakeMurderPlayer(*Game::pLocalPlayer, player));
                    }
                }
            }
            if (IsInLobby() && !State.SafeMode) ImGui::SameLine();
            if (IsInLobby() && !State.SafeMode && AnimatedButton("允许所有人穿墙")) {
                for (auto p : GetAllPlayerControl()) {
                    if (p != *Game::pLocalPlayer) State.lobbyRpcQueue.push(new RpcMurderLoop(*Game::pLocalPlayer, p, 1, true));
                }
                State.NoClip = true;
                Toasts::AddToast("允许玩家穿墙", std::format("已允许 {} 名玩家穿墙！", GetAllPlayerControl().size()),
                    ImVec4(0.f, 1.f, 1.f, 1.f));
            }
            /*if (IsHost() && (IsInGame() || IsInLobby()) && AnimatedButton("Spawn Dummy")) {
                auto outfit = GetPlayerOutfit(GetPlayerData(*Game::pLocalPlayer));
                if (IsInGame()) State.rpcQueue.push(new RpcSpawnDummy(outfit->fields.ColorId, convert_from_string(outfit->fields.PlayerName)));
                if (IsInLobby()) State.lobbyRpcQueue.push(new RpcSpawnDummy(outfit->fields.ColorId, convert_from_string(outfit->fields.PlayerName)));
            }*/
            if ((IsInGame() || IsInLobby()) && ((IsHost() && IsInGame()) || !State.SafeMode)) {
                ImGui::SameLine();
                if (AnimatedButton(IsHost() ? "保护所有人" : "仅视觉保护所有人")) {
                    for (auto player : GetAllPlayerControl()) {
                        uint8_t colorId = GetPlayerOutfit(GetPlayerData(player))->fields.ColorId;
                        if (IsInGame())
                            State.rpcQueue.push(new RpcProtectPlayer(*Game::pLocalPlayer, PlayerSelection(player), colorId));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcProtectPlayer(*Game::pLocalPlayer, PlayerSelection(player), colorId));
                    }
                }
            }

            if (IsInGame() && ToggleButton("禁用管道", &State.DisableVents)) {
                State.Save();
            }
            if (IsInGame()) {
                ImGui::SameLine();
                if (ToggleButton("钻管道时暂停管道封锁", &State.PauseVentBlockingWhileVenting)) {
                    State.Save();
                }
            }
            if (IsInGame() && (IsHost() || !State.SafeMode) && ToggleButton("刷屏报告", &State.SpamReport)) {
                State.Save();
            }

            if (IsInGame()/* && (IsHost() || !State.SafeMode)*/) {
                std::vector<const char*> allVents;
                switch (State.mapType) {
                case Settings::MapType::Ship:
                    allVents = SHIPVENTS;
                    break;
                case Settings::MapType::Hq:
                    allVents = HQVENTS;
                    break;
                case Settings::MapType::Pb:
                    allVents = PBVENTS;
                    break;
                case Settings::MapType::Airship:
                    allVents = AIRSHIPVENTS;
                    break;
                case Settings::MapType::Fungle:
                    allVents = FUNGLEVENTS;
                    break;
                }
                State.SelectedVentId = std::clamp(State.SelectedVentId, 0, (int)allVents.size() - 1);

                ImGui::SetNextItemWidth(100 * State.dpiScale);
                CustomListBoxInt("通风口", &State.SelectedVentId, allVents);
                
                if (AnimatedButton("传送所有人到通风口")) {
                    for (auto p : GetAllPlayerControl()) {
                        if (State.IgnoreVentTpSelf && p == *Game::pLocalPlayer) continue;
                        if (IsHost() || !State.SafeMode)
                            State.rpcQueue.push(new RpcBootFromVent(p, (State.mapType == Settings::MapType::Hq) ? State.SelectedVentId + 1 : State.SelectedVentId)); //MiraHQ vents start from 1 instead of 0
                        else
                            State.rpcQueue.push(new RpcBootFromVentNonHost(p, (State.mapType == Settings::MapType::Hq) ? State.SelectedVentId + 1 : State.SelectedVentId)); //MiraHQ vents start from 1 instead of 0
                    }
                }
                ImGui::SameLine();
                if (AnimatedButton("传送所有人到随机通风口")) {
                    bool isHq = State.mapType == Settings::MapType::Hq;
                    for (auto p : GetAllPlayerControl()) {
                        if (State.IgnoreVentTpSelf && p == *Game::pLocalPlayer) continue;
                        int randomVentId = randi((int)isHq, (int)allVents.size() - (int)(!isHq));

                        if (IsHost() || !State.SafeMode)
                            State.rpcQueue.push(new RpcBootFromVent(p, randomVentId));
                        else
                            State.rpcQueue.push(new RpcBootFromVentNonHost(p, randomVentId));
                    }
                }

                if (ToggleButton("刷屏传送所有人到通风口", &State.SpamVentTpEveryone)) {
                    if (State.SpamVentTpEveryone) State.SpamVentTpEveryoneRandom = false;
                }
                ImGui::SameLine();
                if (ToggleButton("刷屏传送所有人到随机通风口", &State.SpamVentTpEveryoneRandom)) {
                    if (State.SpamVentTpEveryoneRandom) State.SpamVentTpEveryone = false;
                }

                if (ToggleButton("忽略自己（通风口传送）", &State.IgnoreVentTpSelf)) State.Save();

                if (IsInMultiplayerGame() && AnimatedButton("尝试封禁所有人")) {
                    State.rpcQueue.push(new AttemptToBan(NULL));
                }

                if (State.mapType == Settings::MapType::Fungle && !State.SafeMode) {
                    if (AnimatedButton("让所有人爬滑索（从下到上）")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (State.IgnoreZiplineSelf && p == *Game::pLocalPlayer) continue;
                            State.rpcQueue.push(new RpcClimbZipline(p, false));
                        }
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("让所有人爬滑索（从上到下）")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (State.IgnoreZiplineSelf && p == *Game::pLocalPlayer) continue;
                            State.rpcQueue.push(new RpcClimbZipline(p, true));
                        }
                    }

                    ToggleButton("为所有人刷屏爬滑索", &State.SpamZiplineEveryone);
                    ImGui::SameLine();
                    if (ToggleButton("忽略自己（滑索）", &State.IgnoreZiplineSelf)) State.Save();
                }
            }

            if (ToggleButton("给予所有人击杀免疫", &State.KillImmunityForEveryone)) {
                if (IsInGame() || IsInLobby()) {
                    int killImmuneCount = 0;

                    for (auto p : GetAllPlayerControl()) {
                        bool isKillImmune = (p == *Game::pLocalPlayer && State.KillImmunity) ||
                            std::find(State.KillImmunePlayers.begin(), State.KillImmunePlayers.end(), p->fields.PlayerId) != State.KillImmunePlayers.end();

                        if (isKillImmune) continue;

                        SendKillImmuneToggle(State.KillImmunityForEveryone, p);
                        killImmuneCount++;
                    }

                    if (killImmuneCount != 0) {
                        Toasts::AddToast("击杀免疫", std::format("{}击杀免疫：{} {}",
                            State.KillImmunityForEveryone ? "已给予" : "已移除",
                            State.KillImmunityForEveryone ? "生效于" : "作用于",
                            std::format("{} 名玩家", killImmuneCount)),
                            State.KillImmunityForEveryone ? ImVec4(0.f, 1.f, 0.f, 1.f) : ImVec4(1.f, 0.f, 0.f, 1.f));
                    }
                }
                else State.KillImmunityForEveryone = false;
            }

            if ((IsInGame() || (IsInLobby() && State.KillInLobbies)) && (IsHost() || !State.SafeMode)) {
                if (AnimatedButton("击杀所有船员")) {
                    for (auto player : GetAllPlayerControl()) {
                        if (!PlayerIsImpostor(GetPlayerData(player))) {
                            if (IsInGame())
                                State.rpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                            else if (IsInLobby())
                                State.lobbyRpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                        }
                    }
                }
                ImGui::SameLine();
                if (AnimatedButton("击杀所有内鬼")) {
                    for (auto player : GetAllPlayerControl()) {
                        if (PlayerIsImpostor(GetPlayerData(player))) {
                            if (IsInGame())
                                State.rpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player,
                                    player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                            else if (IsInLobby())
                                State.lobbyRpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player,
                                    player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                        }
                    }
                }
                if (!State.SafeMode) {
                    ImGui::SameLine();
                    if (AnimatedButton("让船员自杀")) {
                        for (auto player : GetAllPlayerControl()) {
                            if (!PlayerIsImpostor(GetPlayerData(player))) {
                                if (IsInGame())
                                    State.rpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                                else if (IsInLobby())
                                    State.lobbyRpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                            }
                        }
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("让内鬼自杀")) {
                        for (auto player : GetAllPlayerControl()) {
                            if (PlayerIsImpostor(GetPlayerData(player))) {
                                if (IsInGame())
                                    State.rpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                                else if (IsInLobby())
                                    State.lobbyRpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                            }
                        }
                    }
                }
            }

            if (IsInGame() || IsInLobby()) {
                bool visuals = GameOptions().GetBool(BoolOptionNames__Enum::VisualTasks);
                if (!State.SafeMode && visuals && AnimatedButton("扫描所有人")) {
                    for (auto p : GetAllPlayerControl()) {
                        if (IsInGame()) State.rpcQueue.push(new RpcForceScanner(p, true));
                        else State.lobbyRpcQueue.push(new RpcForceScanner(p, true));
                    }
                }
                if (!State.SafeMode && visuals) ImGui::SameLine();
                if (!State.SafeMode && visuals && AnimatedButton("停止扫描所有人")) {
                    for (auto p : GetAllPlayerControl()) {
                        if (IsInGame()) State.rpcQueue.push(new RpcForceScanner(p, false));
                        else State.lobbyRpcQueue.push(new RpcForceScanner(p, false));
                    }
                }
                if (IsInGame() && !State.InMeeting && !State.SafeMode && visuals) ImGui::SameLine();
                if (IsInGame() && !State.InMeeting && AnimatedButton("把所有人踢出通风口")) {
                    State.rpcQueue.push(new RpcBootAllVents());
                }
                if ((IsHost() || !State.SafeMode) && State.InMeeting) ImGui::SameLine();
                if ((IsHost() || !State.SafeMode) && State.InMeeting && AnimatedButton("结束会议")) {
                    State.rpcQueue.push(new RpcEndMeeting());
                    State.InMeeting = false;
                }

                if (!State.SafeMode && !IsHost()) {
                    if (AnimatedButton("为所有人设置名称")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (IsInGame()) State.rpcQueue.push(new RpcForceName(p, std::format("{}<size=0><{}></size>", State.hostUserName, p->fields.PlayerId)));
                            if (IsInLobby()) State.lobbyRpcQueue.push(new RpcForceName(p, std::format("{}<size=0><{}></size>", State.hostUserName, p->fields.PlayerId)));
                        }
                    }
                    ImGui::SameLine();
                    if (ToggleButton("强制所有人使用名称", &State.ForceNameForEveryone)) {
                        State.Save();
                    }

                    InputString("用户名", &State.hostUserName);

                    if (AnimatedButton("为所有人设置颜色")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (IsInGame()) State.rpcQueue.push(new RpcForceColor(p, State.HostSelectedColorId));
                            if (IsInLobby()) State.lobbyRpcQueue.push(new RpcForceColor(p, State.HostSelectedColorId));
                        }
                    }
                    ImGui::SameLine();
                    if (ToggleButton("强制所有人使用颜色", &State.ForceColorForEveryone)) {
                        State.Save();
                    }

                    if (CustomListBoxIntColored(" ­", &State.HostSelectedColorId, HOSTCOLORS, 85.0f * State.dpiScale, ImVec4(0.f, 0.f, 0.f, 0.f), 0, "", COLOR_NAMES_COLOR, IM_ARRAYSIZE(COLOR_NAMES_COLOR))) State.Save();
                }
            }
        }

        if (openChat) {
            bool msgAllowed = IsChatValid(State.chatMessage);

            if (!msgAllowed) ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.5f, 0.f, 0.f, State.MenuThemeColor.w));
            InputStringMultiline("\n\n\n\n\n聊天消息", &State.chatMessage);
            if (!msgAllowed) ImGui::PopStyleColor();

            if (!State.chatMessage.empty()) {
                if ((IsInGame() || IsInLobby()) && State.ChatCooldown >= 3.f && IsChatValid(State.chatMessage)) {
                    ImGui::SameLine();
                    if (AnimatedButton("发送"))
                    {
                        auto player = (!State.SafeMode && State.playerToChatAs.has_value()) ?
                            State.playerToChatAs.validate().get_PlayerControl() : *Game::pLocalPlayer;
                        if (IsInGame()) State.rpcQueue.push(new RpcSendChat(player, State.chatMessage));
                        else if (IsInLobby()) State.lobbyRpcQueue.push(new RpcSendChat(player, State.chatMessage));
                        State.MessageSent = true;
                    }
                }
                if ((IsInGame() || IsInLobby()) && State.ReadAndSendSickoChat) ImGui::SameLine();
                if (State.ReadAndSendSickoChat && (IsInGame() || IsInLobby()) && AnimatedButton("发送 SickoChat"))
                {
                    auto player = (!State.SafeMode && State.playerToChatAs.has_value()) ?
                        State.playerToChatAs.validate().get_PlayerControl() : *Game::pLocalPlayer;
                    if (IsInGame()) {
                        State.rpcQueue.push(new RpcForceSickoChat(PlayerSelection(player), State.chatMessage));
                    }
                    else if (IsInLobby()) {
                        State.lobbyRpcQueue.push(new RpcForceSickoChat(PlayerSelection(player), State.chatMessage));
                    }
                }
            }

            if (ToggleButton("刷屏", &State.ChatSpam))
            {
                if (State.BrainrotEveryone) State.BrainrotEveryone = false;
                if (State.RizzUpEveryone) State.RizzUpEveryone = false;
                State.Save();
            }
            if (((IsHost() && IsInGame()) || !State.SafeMode) && State.ChatSpamMode) ImGui::SameLine();
            if ((IsHost() || !State.SafeMode) && State.ChatSpamMode && ToggleButton("所有人刷屏", &State.ChatSpamEveryone))
            {
                State.Save();
            }
            if ((IsHost() && IsInGame()) || !State.SafeMode) {
                if (CustomListBoxInt("聊天刷屏模式", &State.ChatSpamMode,
                    { State.SafeMode ? "带消息（仅自己刷屏）" : "带消息", "空白聊天", State.SafeMode ? "自己消息 + 空白聊天" : "消息 + 空白聊天" })) State.Save();
            }

            if (!(IsHost() || !State.SafeMode) && State.chatMessage.size() > 120) {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "消息会被反作弊检测。");
            }

            ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);
            if (ImGui::CollapsingHeader("聊天预设", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::Dummy(ImVec2(0, 2) * State.dpiScale);
                static std::string newChatPresetName = "我的预设";
                static int lastRenameIndex = -1;
                auto chatPresetNameTaken = [](const std::string& name, int excludeIndex) {
                    for (size_t i = 0; i < State.ChatPresets.size(); i++) {
                        if ((int)i == excludeIndex) continue;
                        if (State.ChatPresets[i].Name == name) return true;
                    }
                    return false;
                    };

                if (!State.ChatPresets.empty()) {
                    std::vector<const char*> presetNames;
                    for (auto& p : State.ChatPresets) presetNames.push_back(p.Name.c_str());
                    State.SelectedChatPreset = std::clamp(State.SelectedChatPreset, 0, (int)State.ChatPresets.size() - 1);
                    CustomListBoxInt("预设", &State.SelectedChatPreset, presetNames, 200.0f * State.dpiScale, ImVec4(0, 0, 0, 0), 0);
                    auto& selected = State.ChatPresets[State.SelectedChatPreset];

                    if (lastRenameIndex != State.SelectedChatPreset) {
                        newChatPresetName = selected.Name;
                        lastRenameIndex = State.SelectedChatPreset;
                    }

                    ImGui::SameLine();
                    if (AnimatedButton("应用##chatpreset")) {
                        State.chatMessage = selected.Messages.empty() ? "" : selected.Messages[0];
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("更新##chatpreset")) {
                        selected.Messages = { State.chatMessage };
                        State.Save();
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("删除##chatpreset")) {
                        State.ChatPresets.erase(State.ChatPresets.begin() + State.SelectedChatPreset);
                        if (!State.ChatPresets.empty())
                            State.SelectedChatPreset = std::clamp(State.SelectedChatPreset, 0, (int)State.ChatPresets.size() - 1);
                        lastRenameIndex = -1;
                        State.Save();
                    }
                }
                else {
                    ImGui::TextDisabled("尚未保存预设。");
                }

                ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);

                ImGui::SetNextItemWidth(160 * State.dpiScale);
                InputString("##PresetNameInput", &newChatPresetName);
                ImGui::SameLine();
                ImGui::TextUnformatted("预设名称");
                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("预设名称不能包含空格，否则无法与 /cmd（例如 /rules）一起使用。");
                ImGui::SameLine();
                if (AnimatedButton("保存当前##chatpreset")) {
                    std::string sanitizedName = newChatPresetName;
                    sanitizedName.erase(std::remove(sanitizedName.begin(), sanitizedName.end(), ' '), sanitizedName.end());
                    if (sanitizedName.empty()) sanitizedName = "预设";
                    if (chatPresetNameTaken(sanitizedName, -1)) {
                        ImGui::OpenPopup("ChatPresetNameTaken");
                    }
                    else {
                        Settings::ChatPreset p;
                        p.Name = sanitizedName;
                        p.Messages = { State.chatMessage };
                        State.ChatPresets.push_back(p);
                        State.SelectedChatPreset = (int)State.ChatPresets.size() - 1;
                        lastRenameIndex = State.SelectedChatPreset;
                        State.Save();
                    }
                }
                if (ImGui::BeginPopup("ChatPresetNameTaken")) {
                    ImGui::Text("已存在同名预设。");
                    ImGui::EndPopup();
                }
                if (!State.ChatPresets.empty()) {
                    ImGui::SameLine();
                    if (AnimatedButton("重命名##chatpreset")) {
                        std::string sanitizedName = newChatPresetName;
                        sanitizedName.erase(std::remove(sanitizedName.begin(), sanitizedName.end(), ' '), sanitizedName.end());
                        if (!sanitizedName.empty()) {
                            if (chatPresetNameTaken(sanitizedName, State.SelectedChatPreset)) {
                                ImGui::OpenPopup("ChatPresetNameTaken");
                            }
                            else {
                                State.ChatPresets[State.SelectedChatPreset].Name = sanitizedName;
                                State.Save();
                            }
                        }
                    }
                }

                ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);

                // Only single message presets can be included, to prevent the already combined presets from piling up.
                std::vector<int> combinableIndices;
                for (int i = 0; i < (int)State.ChatPresets.size(); i++) {
                    if (State.ChatPresets[i].Messages.size() <= 1) combinableIndices.push_back(i);
                }

                if (combinableIndices.size() >= 2 && ImGui::CollapsingHeader("合并预设")) {
                    ImGui::Dummy(ImVec2(0, 2)* State.dpiScale);
                    static std::vector<std::pair<const char*, bool>> combineList;
                    static std::vector<std::string> combineNamesCache;
                    static size_t lastCombinableCount = 0;
                    static std::vector<bool> prevCombineChecked;
                    static std::vector<int> combineSelectionOrder; // saves into combineList in the order the user checked them
                    if (combineList.size() != combinableIndices.size()) {
                        combineNamesCache.clear();
                        for (int idx : combinableIndices) combineNamesCache.push_back(State.ChatPresets[idx].Name);
                        combineList.clear();
                        for (auto& n : combineNamesCache) combineList.push_back({ n.c_str(), false });
                        lastCombinableCount = combinableIndices.size();
                        prevCombineChecked.assign(combineList.size(), false);
                        combineSelectionOrder.clear();
                    }

                    CustomListBoxIntMultiple("要合并的预设", &combineList, 220.0f * State.dpiScale);

                    if (prevCombineChecked.size() != combineList.size())
                        prevCombineChecked.assign(combineList.size(), false);
                    for (size_t i = 0; i < combineList.size(); i++) {
                        bool nowChecked = combineList[i].second;
                        bool wasChecked = prevCombineChecked[i];
                        if (nowChecked && !wasChecked) {
                            combineSelectionOrder.push_back((int)i);
                        }
                        else if (!nowChecked && wasChecked) {
                            combineSelectionOrder.erase(std::remove(combineSelectionOrder.begin(), combineSelectionOrder.end(), (int)i), combineSelectionOrder.end());
                        }
                        prevCombineChecked[i] = nowChecked;
                    }

                    ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);
                    static std::string combinedPresetName = "组合预设";
                    ImGui::SetNextItemWidth(160 * State.dpiScale);
                    InputString("合并后的预设名称", &combinedPresetName);
                    ImGui::SameLine();
                    if (AnimatedButton("合并为新预设") && combineSelectionOrder.size() >= 2) {
                        std::string sanitizedName = combinedPresetName;
                        sanitizedName.erase(std::remove(sanitizedName.begin(), sanitizedName.end(), ' '), sanitizedName.end());
                        if (sanitizedName.empty()) sanitizedName = "组合预设";
                        if (chatPresetNameTaken(sanitizedName, -1)) {
                            ImGui::OpenPopup("ChatPresetNameTaken");
                        }
                        else {
                            Settings::ChatPreset combined;
                            combined.Name = sanitizedName;
                            combined.Messages.clear();
                            for (int i : combineSelectionOrder) {
                                if (i >= 0 && i < (int)combinableIndices.size()) {
                                    for (auto& m : State.ChatPresets[combinableIndices[i]].Messages) combined.Messages.push_back(m);
                                }
                            }
                            if (!combined.Messages.empty()) {
                                State.ChatPresets.push_back(combined);
                                State.SelectedChatPreset = (int)State.ChatPresets.size() - 1;
                                combineList.clear();
                                prevCombineChecked.clear();
                                combineSelectionOrder.clear();
                                State.Save();
                            }
                        }
                    }
                }
            }
        }

        if (openAnticheat) {
            if (ToggleButton("启用反作弊（SMAC）", &State.Enable_SMAC)) State.Save();
            ImGui::Dummy(ImVec2(0, 1)* State.dpiScale);
            if (ImGui::CollapsingHeader("检测时的处理##smacoverride")) {
                bool changed = false;

                ImGui::TextDisabled("当某项检测未在下方单独覆盖时采用的默认处理。");
                changed = changed || CustomListBoxInt("", &State.SMAC_HostPunishment, SMAC_HOST_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("房主处理");
                ImGui::SameLine();
                changed = changed || CustomListBoxInt("  ", &State.SMAC_Punishment, SMAC_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("普通处理");

                ImGui::Dummy(ImVec2(0, 1) * State.dpiScale);
                ImGui::TextDisabled("为特定检测覆盖处理方式。");

                static const std::vector<const char*> SMAC_CATEGORIES = {
                    "已知作弊客户端", "使用 SickoMenu", "异常名称", "异常设置颜色",
                    "异常设置装扮", "异常聊天备注", "异常扫描器", "异常动画",
                    "设置任务", "异常击杀", "异常变形", "异常隐身",
                    "异常会议/报告尸体", "异常钻管道", "异常聊天",
                    "异常完成任务", "异常破坏", "异常玩家等级",
                    "异常好友代码", "异常平台", "违禁词", "违禁开头词","黑名单玩家",
                };
                static int selectedCategory = 0;

                std::string catKey = SMAC_CATEGORIES[selectedCategory];

                auto& hostOverrides = State.SMAC_ReasonPunishmentOverrideHost;
                if (hostOverrides.find(catKey) == hostOverrides.end())
                    hostOverrides[catKey] = State.SMAC_HostPunishment;

                auto& overrides = State.SMAC_ReasonPunishmentOverride;
                if (overrides.find(catKey) == overrides.end())
                    overrides[catKey] = State.SMAC_Punishment;

                hostOverrides[catKey] = std::clamp(hostOverrides[catKey], 0, (int)SMAC_HOST_PUNISHMENTS.size() - 1);
                overrides[catKey] = std::clamp(overrides[catKey], 0, (int)SMAC_PUNISHMENTS.size() - 1);

                ImGui::SetNextItemWidth(150.0f * State.dpiScale);
                CustomListBoxInt("类别", &selectedCategory, SMAC_CATEGORIES, 150.0f * State.dpiScale);

                changed = changed || CustomListBoxInt(" ", &hostOverrides[catKey], SMAC_HOST_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("房主覆盖");
                ImGui::SameLine();
                changed = changed || CustomListBoxInt("   ", &overrides[catKey], SMAC_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("普通覆盖");
                if (changed) State.Save();
            }
            ImGui::Dummy(ImVec2(0, 2)* State.dpiScale);
            if (ToggleButton("将作弊者加入黑名单", &State.SMAC_AddToBlacklist)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("惩罚黑名单玩家", &State.SMAC_PunishBlacklist)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("忽略白名单", &State.SMAC_IgnoreWhitelist)) State.Save();

            ImGui::Text("黑名单");
            if (State.BlacklistFriendCodes.empty())
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "黑名单中没有用户！");
            else {
                ImGui::SameLine(0.f, 0.f);
                ImGui::Text(" （已拉黑 %d 名用户）", State.BlacklistFriendCodes.size());
            }
            static std::string newBFriendCode = "";
            bool isInBlacklistAlready = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), newBFriendCode) != State.BlacklistFriendCodes.end();
            bool isWhitelisted = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), newBFriendCode) != State.WhitelistFriendCodes.end();
            bool canBeBlacklisted = newBFriendCode != "" && !isInBlacklistAlready && !isWhitelisted;

            InputString("新好友代码", &newBFriendCode, ImGuiInputTextFlags_EnterReturnsTrue);
            if (isInBlacklistAlready)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "该用户已在黑名单中！");
            else if (isWhitelisted)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "该用户在白名单中！");
            if (canBeBlacklisted) ImGui::SameLine();
            if (canBeBlacklisted && AnimatedButton("添加")) {
                State.BlacklistFriendCodes.push_back(newBFriendCode);
                State.Save();
                newBFriendCode = "";
            }

            if (!State.BlacklistFriendCodes.empty()) {
                static int selectedBCodeIndex = 0;
                selectedBCodeIndex = std::clamp(selectedBCodeIndex, 0, (int)State.BlacklistFriendCodes.size() - 1);
                std::vector<const char*> bCodeVector(State.BlacklistFriendCodes.size(), nullptr);
                for (size_t i = 0; i < State.BlacklistFriendCodes.size(); i++) {
                    bCodeVector[i] = State.BlacklistFriendCodes[i].c_str();
                }
                CustomListBoxInt("要删除的玩家", &selectedBCodeIndex, bCodeVector);
                ImGui::SameLine();
                if (AnimatedButton("删除"))
                    State.BlacklistFriendCodes.erase(State.BlacklistFriendCodes.begin() + selectedBCodeIndex);
            }

            ImGui::Text("白名单");
            if (State.WhitelistFriendCodes.empty())
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "白名单中没有用户！");
            else {
                ImGui::SameLine(0.f, 0.f);
                ImGui::Text(" （已加入白名单 %d 名用户）", State.WhitelistFriendCodes.size());
            }
            static std::string newWFriendCode = "";
            bool isInWhitelistAlready = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), newWFriendCode) != State.WhitelistFriendCodes.end();
            bool isBlacklisted = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), newWFriendCode) != State.BlacklistFriendCodes.end();
            bool canBeWhitelisted = newWFriendCode != "" && !isInWhitelistAlready && !isBlacklisted;

            InputString("新好友代码（白名单）\n", &newWFriendCode, ImGuiInputTextFlags_EnterReturnsTrue);
            if (isInWhitelistAlready)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "该用户已在白名单中！");
            else if (isBlacklisted)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "该用户已被拉黑！");
            if (canBeWhitelisted) ImGui::SameLine();
            if (canBeWhitelisted && AnimatedButton("加入\n")) {
                State.WhitelistFriendCodes.push_back(newWFriendCode);
                State.Save();
                newWFriendCode = "";
            }

            if (!State.WhitelistFriendCodes.empty()) {
                static int selectedWCodeIndex = 0;
                selectedWCodeIndex = std::clamp(selectedWCodeIndex, 0, (int)State.WhitelistFriendCodes.size() - 1);
                std::vector<const char*> wCodeVector(State.WhitelistFriendCodes.size(), nullptr);
                for (size_t i = 0; i < State.WhitelistFriendCodes.size(); i++) {
                    wCodeVector[i] = State.WhitelistFriendCodes[i].c_str();
                }
                CustomListBoxInt("要删除的白名单玩家\n", &selectedWCodeIndex, wCodeVector);
                ImGui::SameLine();
                if (AnimatedButton("删去\n"))
                    State.WhitelistFriendCodes.erase(State.WhitelistFriendCodes.begin() + selectedWCodeIndex);
            }

            ImGui::Text("检测动作：");
            if (ToggleButton("已知作弊客户端", &State.SMAC_CheckOtherCheats)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("使用 SickoMenu", &State.SMAC_CheckSicko)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常名称", &State.SMAC_CheckBadNames)) State.Save();

            if (ToggleButton("异常设置颜色", &State.SMAC_CheckColor)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常设置装扮", &State.SMAC_CheckCosmetics)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常聊天备注", &State.SMAC_CheckChatNote)) State.Save();

            if (ToggleButton("异常扫描器", &State.SMAC_CheckScanner)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常动画", &State.SMAC_CheckAnimation)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("设置任务", &State.SMAC_CheckTasks)) State.Save();

            if (ToggleButton("异常击杀", &State.SMAC_CheckMurder)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常变形", &State.SMAC_CheckShapeshift)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常隐身", &State.SMAC_CheckVanish)) State.Save();


            if (ToggleButton("异常会议/报告尸体", &State.SMAC_CheckReport)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常钻管道", &State.SMAC_CheckVent)) State.Save();
            ImGui::SameLine();
           
            if (ToggleButton("异常聊天", &State.SMAC_CheckChat)) State.Save();

            if (ToggleButton("异常完成任务", &State.SMAC_CheckTaskCompletion)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常破坏", &State.SMAC_CheckSabotage)) State.Save();
            
            if (ToggleButton("异常好友代码", &State.SMAC_CheckFriendcode)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("平台伪装", &State.SMAC_CheckPlatformSpoof)) State.Save();

            if (ToggleButton("异常玩家等级（0 忽略）", &State.SMAC_CheckLevel)) State.Save();

            if (State.SMAC_CheckLevel) {
                ImGui::InputInt("等级 >=", &State.SMAC_HighLevel);
                ImGui::InputInt("等级 <=", &State.SMAC_LowLevel);
            }
            if (ToggleButton("违禁词", &State.SMAC_CheckBadWords)) State.Save();
            if (State.SMAC_CheckBadWords) {
                static const std::vector<const char*> SMAC_DETECTION_MODES = { "默认检测", "严格检测" };
                if (State.SMAC_BadWords.empty())
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "尚未添加违禁词！");
                static std::string newWord = "";
                InputString("新词语", &newWord, ImGuiInputTextFlags_EnterReturnsTrue);
                ImGui::SameLine();
                if (AnimatedButton("添加词语")) {
                    std::string newWordLower = strToLower(newWord);
                    bool alreadyExists = std::any_of(State.SMAC_BadWords.begin(), State.SMAC_BadWords.end(),
                        [&](auto& w) { return strToLower(w.first) == newWordLower; });
                    if (!newWord.empty() && !alreadyExists) {
                        State.SMAC_BadWords.push_back({ newWord, false });
                        State.Save();
                        newWord = "";
                    }
                }
                if (!State.SMAC_BadWords.empty()) {
                    static int selectedWordIndex = 0;
                    selectedWordIndex = std::clamp(selectedWordIndex, 0, (int)State.SMAC_BadWords.size() - 1);
                    std::vector<std::string> wordDisplayStrings;
                    for (auto& w : State.SMAC_BadWords)
                        wordDisplayStrings.push_back(w.first + (w.second ? " [严格]" : " [默认]"));
                    std::vector<const char*> wordVector(wordDisplayStrings.size(), nullptr);
                    for (size_t i = 0; i < wordDisplayStrings.size(); i++)
                        wordVector[i] = wordDisplayStrings[i].c_str();
                    CustomListBoxInt("要移除的词语", &selectedWordIndex, wordVector);
                    
                    int badWordMode = State.SMAC_BadWords[selectedWordIndex].second ? 1 : 0;
                    if (CustomListBoxInt("检测模式##badwords", &badWordMode, SMAC_DETECTION_MODES, 130.0f * State.dpiScale)) {
                        State.SMAC_BadWords[selectedWordIndex].second = (badWordMode == 1);
                        State.Save();
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("移除"))
                        State.SMAC_BadWords.erase(State.SMAC_BadWords.begin() + selectedWordIndex);
                }
            }

            if (ToggleButton("违禁开头词", &State.SMAC_CheckStartWords)) State.Save();
            if (State.SMAC_CheckStartWords) {
                static const std::vector<const char*> SMAC_DETECTION_MODES = { "默认检测", "严格检测" };
                ImGui::SetNextItemWidth(70.0f * State.dpiScale);
                if (ImGui::InputInt("触发前的违规次数", &State.SMAC_StartWordsThreshold)) {
                    State.SMAC_StartWordsThreshold = std::clamp(State.SMAC_StartWordsThreshold, 1, 10);
                }
                if (State.SMAC_StartWords.empty())
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "尚未添加开头词！");
                static std::string newStartWord = "";
                InputString("新开头词", &newStartWord, ImGuiInputTextFlags_EnterReturnsTrue);
                ImGui::SameLine();
                if (AnimatedButton("添加词语##StartWord")) {
                    std::string newStartWordLower = strToLower(newStartWord);
                    bool alreadyExists = std::any_of(State.SMAC_StartWords.begin(), State.SMAC_StartWords.end(),
                        [&](auto& w) { return strToLower(w.first) == newStartWordLower; });
                    if (!newStartWord.empty() && !alreadyExists) {
                        State.SMAC_StartWords.push_back({ newStartWord, false });
                        State.Save();
                        newStartWord = "";
                    }
                }
                if (!State.SMAC_StartWords.empty()) {
                    static int selectedStartWordIndex = 0;
                    selectedStartWordIndex = std::clamp(selectedStartWordIndex, 0, (int)State.SMAC_StartWords.size() - 1);
                    std::vector<std::string> startWordDisplayStrings;
                    for (auto& w : State.SMAC_StartWords)
                        startWordDisplayStrings.push_back(w.first + (w.second ? " [严格]" : " [默认]"));
                    std::vector<const char*> startWordVector(startWordDisplayStrings.size(), nullptr);
                    for (size_t i = 0; i < startWordDisplayStrings.size(); i++)
                        startWordVector[i] = startWordDisplayStrings[i].c_str();
                    CustomListBoxInt("要移除的开头词", &selectedStartWordIndex, startWordVector);
                    
                    int startWordMode = State.SMAC_StartWords[selectedStartWordIndex].second ? 1 : 0;
                    if (CustomListBoxInt("检测模式##startwords", &startWordMode, SMAC_DETECTION_MODES, 130.0f * State.dpiScale)) {
                        State.SMAC_StartWords[selectedStartWordIndex].second = (startWordMode == 1);
                        State.Save();
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("移除##StartWord")) {
                        State.SMAC_StartWords.erase(State.SMAC_StartWords.begin() + selectedStartWordIndex);
                        State.Save();
                    }
                }
            }
        }

        if (openUtils) {
            /*if (ToggleButton("Ignore Whitelisted Players [Exploits]", &State.Destruct_IgnoreWhitelist)) {
                State.Save();
            }*/
            if (ToggleButton("忽略白名单玩家 [封禁/踢出]", &State.Ban_IgnoreWhitelist)) {
                State.Save();
            }

            if (IsInLobby() && ToggleButton("尝试崩溃大厅", &State.CrashSpamReport)) {
                State.Save();
            }

            if (ToggleButton("让玩家在随机通风口生成", &State.RandomSpawns)) {
                State.Save();
            }

            if (State.CrashSpamReport) ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), ("游戏开始时，大厅将被摧毁"));

            /*if (!IsInGame() && !IsInLobby()) {
                if (ToggleButton("Overflow", &State.Overflow)) {
                    State.Save();
                }

                if (State.Overflow) ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), ("Players who joined a lobby before you are disconnected after 30 seconds"));
            }*/

            if (State.AprilFoolsMode) {
                ImGui::TextColored(ImVec4(0.79f, 0.03f, 1.f, 1.f), State.DiddyPartyMode ? "Diddy 派对模式" : (IsChatCensored() || IsStreamerMode() ? "F***son 模式" : "Fuckson 模式"));
                if (ToggleButton("碾压所有人 [Sigma]", &State.BrainrotEveryone)) {
                    if (State.ChatSpam) State.ChatSpam = false;
                    if (State.RizzUpEveryone) State.RizzUpEveryone = false;
                    State.Save();
                }
                if (/*State.DiddyPartyMode && */ToggleButton("魅惑所有人 [Skibidi]", &State.RizzUpEveryone)) {
                    if (State.ChatSpam) State.ChatSpam = false;
                    if (State.BrainrotEveryone) State.BrainrotEveryone = false;
                    State.Save();
                }
            }
            if (IsHost()) {
                ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);
                if (ToggleButton("封禁所有人", &State.BanEveryone)) {
                    State.Save();
                }
                if (ToggleButton("踢出所有人", &State.KickEveryone)) {
                    State.Save();
                }
                SteppedSliderFloat("踢出/封禁延迟", &State.AutoPunishDelay, 0.f, 10.f, 0.1f, "%.1f", ImGuiSliderFlags_NoInput);
                ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);
                const char* buttonLabel = IsInGame() ? "踢出挂机玩家" : "踢出挂机玩家 [仅游戏内]";
                if (ToggleButton(buttonLabel, &State.KickAFK)) {
                    State.Save();
                }
                if (State.KickAFK) ImGui::SameLine();
                if (State.KickAFK && ToggleButton("启用挂机通知", &State.NotificationsAFK)) {
                    State.Save();
                }
                if (State.KickAFK && ToggleButton("挂机 - 第二次机会", &State.SecondChance)) {
                    State.Save();
                }
                std::string header = "防挂机 ~ 高级选项";
                if (!IsInGame()) {
                    header += " [游戏对局]";
                }
                ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
                if (State.KickAFK && ImGui::CollapsingHeader(header.c_str()))
                {
                    SteppedSliderFloat("踢出前时间", &State.TimerAFK, 40.f, 350.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    if (State.SecondChance) {
                        SteppedSliderFloat("额外时间", &State.AddExtraTime, 15.f, 120.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                        SteppedSliderFloat("增加前的最短时间", &State.ExtraTimeThreshold, 5.f, 60.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    }
                    if (State.NotificationsAFK) {
                        SteppedSliderFloat("警告挂机通知时间", &State.NotificationTimeWarn, 5.f, 60.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    }
                }
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                ImGui::Separator();
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                if (ToggleButton("仅白名单玩家", &State.KickByWhitelist)) {
                    State.Save();
                }
                if (State.KickByWhitelist) ImGui::SameLine();
                if (State.KickByWhitelist && ToggleButton("启用白名单通知", &State.WhitelistNotifications)) {
                    State.Save();
                }
                ImGui::Dummy(ImVec2(15, 15) * State.dpiScale);
                if (ToggleButton("封禁反复重进的玩家", &State.BanLeavers)) {
                    State.Save();
                }
                ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
                if (ImGui::CollapsingHeader("BRRP ~ 高级选项"))
                {
                    SteppedSliderFloat("最大重进次数", &State.LeaveCount, 1.f, 15.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
                    if (ToggleButton("拉黑反复重进的玩家", &State.BL_AutoLeavers)) {
                        State.Save();
                    }
                }
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                ImGui::Separator();
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                if (ToggleButton("按名称检查器警告/踢出", &State.KickByLockedName)) {
                    State.Save();
                }
                if (State.KickByLockedName) ImGui::SameLine();
                if (State.KickByLockedName && ToggleButton("显示玩家数据通知", &State.ShowPDataByNC)) {
                    State.Save();
                }
                if (State.KickByLockedName) {
                    ImGui::Text("屏蔽名称");
                    if (State.LockedNames.empty())
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "名称检查器中没有任何用户！");
                    static std::string newName = "";
                    InputString("新昵称", &newName, ImGuiInputTextFlags_EnterReturnsTrue);
                    if (newName != "") ImGui::SameLine();
                    if (newName != "" && AnimatedButton("添加")) {
                        newName = strToLower(newName);
                        State.LockedNames.push_back(newName);
                        State.Save();
                        newName = "";
                    }

                    if (!State.LockedNames.empty()) {
                        static int selectedName = 0;
                        selectedName = std::clamp(selectedName, 0, (int)State.LockedNames.size() - 1);
                        std::vector<const char*> bNameVector(State.LockedNames.size(), nullptr);
                        for (size_t i = 0; i < State.LockedNames.size(); i++) {
                            bNameVector[i] = State.LockedNames[i].c_str();
                        }
                        CustomListBoxInt("要删除的昵称", &selectedName, bNameVector);
                        ImGui::SameLine();
                        if (AnimatedButton("删除"))
                            State.LockedNames.erase(State.LockedNames.begin() + selectedName);
                    }
                }
                ImGui::Dummy(ImVec2(15, 15) * State.dpiScale);
                ImGui::BeginGroup();
                if (ToggleButton("踢出被警告的玩家", &State.KickWarned)) {
                    State.Save();
                }
                if (ToggleButton("封禁被警告的玩家", &State.BanWarned)) {
                    State.Save();
                }
                if (ToggleButton("通知被警告的玩家", &State.NotifyWarned)) {
                    State.Save();
                }

                ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

                ImGui::PushItemWidth(80);
                ImGui::InputInt("最大警告次数", &State.MaxWarns);
                if (State.MaxWarns < 1)
                    State.MaxWarns = 1;
                ImGui::PopItemWidth();
                ImGui::EndGroup();
            }
            if (IsHost()) ImGui::SameLine();
            ImGui::BeginGroup();
            ImGui::PushItemWidth(150);
            if (!IsHost()) ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
            ImGui::Combo("警告视图模式", &selectedWarnView, warnViewModes, WarnView_COUNT);
            ImGui::PopItemWidth();


            if (selectedWarnView == WarnView_List) {
                if (!State.WarnedFriendCodes.empty()) {
                    ImGui::Text("被警告的玩家");

                    std::string localFC = "";
                    if (Game::pLocalPlayer && *Game::pLocalPlayer) {
                        localFC = convert_from_string((*Game::pLocalPlayer)->fields.FriendCode);
                    }

                    std::vector<std::string> warnedList;
                    std::vector<std::string> fcKeys;

                    for (const auto& [fc, count] : State.WarnedFriendCodes) {
                        if (count <= 0 || fc == localFC)
                            continue;

                        warnedList.push_back(std::format("{}（{} 次警告{}）", fc, count, count == 1 ? "" : ""));
                        fcKeys.push_back(fc);
                    }

                    if (!warnedList.empty()) {
                        static int selectedWarned = 0;
                        selectedWarned = std::clamp(selectedWarned, 0, (int)warnedList.size() - 1);

                        std::vector<const char*> warnedCStrs;
                        for (const auto& entry : warnedList) warnedCStrs.push_back(entry.c_str());

                        ImGui::PushItemWidth(200);
                        CustomListBoxInt("被警告的好友代码", &selectedWarned, warnedCStrs);
                        ImGui::PopItemWidth();

                        ImGui::SameLine();
                        if (ImGui::Button("移除")) {
                            if (selectedWarned >= 0 && selectedWarned < (int)fcKeys.size()) {
                                std::string fc = fcKeys[selectedWarned];
                                State.WarnedFriendCodes.erase(fc);
                                State.WarnReasons.erase(fc);
                                selectedWarned = 0;
                                State.Save();
                            }
                        }

                        std::string selectedFc = fcKeys[selectedWarned];
                        auto& warnReasons = State.WarnReasons[selectedFc];

                        if (!warnReasons.empty()) {
                            ImGui::Text("警告原因：");

                            static int selectedReason = 0;
                            selectedReason = std::clamp(selectedReason, 0, (int)warnReasons.size() - 1);

                            std::vector<std::string> numberedReasons;
                            numberedReasons.reserve(warnReasons.size());
                            for (size_t i = 0; i < warnReasons.size(); ++i) {
                                numberedReasons.push_back(std::format("[{}] {}", i + 1, warnReasons[i]));
                            }

                            std::vector<const char*> reasonCStrs;
                            for (const auto& str : numberedReasons) reasonCStrs.push_back(str.c_str());

                            ImGui::PushItemWidth(200);
                            ImGui::ListBox("##WarnReasonList", &selectedReason, reasonCStrs.data(), (int)reasonCStrs.size());
                            ImGui::PopItemWidth();

                            ImGui::SameLine();
                            if (ImGui::Button("删除")) {
                                if (selectedReason >= 0 && selectedReason < (int)warnReasons.size()) {
                                    warnReasons.erase(warnReasons.begin() + selectedReason);
                                    selectedReason = 0;

                                    if (--State.WarnedFriendCodes[selectedFc] <= 0) {
                                        State.WarnedFriendCodes.erase(selectedFc);
                                        State.WarnReasons.erase(selectedFc);
                                        selectedWarned = 0;
                                    }

                                    State.Save();
                                }
                            }
                        }
                    }
                    else {
                        ImGui::TextColored(ImVec4(1.f, 0.f, 0.f, 1.f), "没有被警告的玩家。");
                    }
                }
            }
            else if (selectedWarnView == WarnView_Manual) {
                static std::string friendCodeToWarn;
                static std::string warnReason;

                ImGui::PushItemWidth(200);
                InputString("好友代码##warn", &friendCodeToWarn);
                InputString("原因", &warnReason);
                ImGui::PopItemWidth();

                if (ImGui::Button("提交警告") && !friendCodeToWarn.empty() && !warnReason.empty()) {
                    State.WarnedFriendCodes[friendCodeToWarn]++;
                    State.WarnReasons[friendCodeToWarn].push_back(warnReason);
                    State.Save();

                    friendCodeToWarn.clear();
                    warnReason.clear();
                }
            }

            ImGui::EndGroup();

            ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
            ImGui::Separator();
            ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

            if (ToggleButton("启用临时封禁系统", &State.TempBanEnabled)) {
                State.Save();
            }
            if (State.TempBanEnabled && ImGui::CollapsingHeader("临时封禁系统")) {
                static std::string friendCodeToTempBan;
                static int banDays = 0, banHours = 0, banMinutes = 0, banSeconds = 0;

                ImGui::BeginGroup();
                ImGui::PushItemWidth(150);
                InputString("好友代码", &friendCodeToTempBan);

                ImGui::InputInt("天", &banDays);     banDays = std::max<int>(0, banDays);
                ImGui::InputInt("小时", &banHours);   banHours = std::clamp(banHours, 0, 23);
                ImGui::InputInt("分钟", &banMinutes); banMinutes = std::clamp(banMinutes, 0, 59);
                ImGui::InputInt("秒", &banSeconds); banSeconds = std::clamp(banSeconds, 0, 59);
                ImGui::PopItemWidth();

                if (!friendCodeToTempBan.empty() && ImGui::Button("提交临时封禁")) {
                    std::string selfFC;
                    if (Game::pLocalPlayer && *Game::pLocalPlayer) {
                        selfFC = convert_from_string((*Game::pLocalPlayer)->fields.FriendCode);
                    }

                    if (!selfFC.empty() && friendCodeToTempBan == selfFC) { }
                    else {
                        int64_t totalSeconds = 0;
                        totalSeconds += static_cast<int64_t>(banDays) * 86400;
                        totalSeconds += static_cast<int64_t>(banHours) * 3600;
                        totalSeconds += static_cast<int64_t>(banMinutes) * 60;
                        totalSeconds += static_cast<int64_t>(banSeconds);

                        if (totalSeconds > State.MAX_BAN_SECONDS) {
                            totalSeconds = State.MAX_BAN_SECONDS;
                        }

                        if (totalSeconds > 0) {
                            auto now = std::chrono::system_clock::now();
                            auto banEnd = now + std::chrono::seconds(totalSeconds);

                            State.TempBannedFCs[friendCodeToTempBan] = banEnd;
                            State.Save();

                            if (IsInGame() || IsInLobby()) {
                                for (auto p : GetAllPlayerControl()) {
                                    if (!p) continue;
                                    if (convert_from_string(p->fields.FriendCode) == friendCodeToTempBan) {
                                        // Main & first ban (new temp-banned user):
                                        if (IsInGame())
                                            State.rpcQueue.push(new PunishPlayer(p, false));
                                        if (IsInLobby())
                                            State.lobbyRpcQueue.push(new PunishPlayer(p, false));
                                    }
                                }
                            }
                        }
                    }
                }
                ImGui::EndGroup();
                ImGui::SameLine();

                ImGui::BeginGroup();
                ImGui::Text("临时封禁的玩家：");

                auto now = std::chrono::system_clock::now();
                if (State.TempBannedFCs.empty()) {
                    ImGui::TextColored(ImVec4(1, 0, 0, 1), "当前没有临时封禁的玩家。");
                }
                else {
                    static int selectedTempBanIndex = 0;
                    std::vector<std::string> displayList, friendCodeList;

                    for (const auto& [fc, until] : State.TempBannedFCs) {
                        auto timeLeft = std::chrono::duration_cast<std::chrono::seconds>(until - now).count();
                        if (timeLeft < 0) timeLeft = 0;

                        int d = (int)(timeLeft / 86400);
                        int h = (int)((timeLeft % 86400) / 3600);
                        int m = (int)((timeLeft % 3600) / 60);
                        int s = (int)(timeLeft % 60);

                        char buffer[128];
                        snprintf(buffer, sizeof(buffer), "%s | %02d天:%02d时:%02d分:%02d秒", fc.c_str(), d, h, m, s);

                        displayList.push_back(buffer);
                        friendCodeList.push_back(fc);
                    }

                    std::vector<const char*> displayCStrs;
                    for (auto& s : displayList) displayCStrs.push_back(s.c_str());

                    selectedTempBanIndex = std::clamp(selectedTempBanIndex, 0, (int)displayCStrs.size() - 1);
                    CustomListBoxInt("选择临时封禁", &selectedTempBanIndex, displayCStrs);

                    if (ImGui::Button("解除封禁")) {
                        if (selectedTempBanIndex >= 0 && selectedTempBanIndex < (int)friendCodeList.size()) {
                            std::string targetFC = friendCodeList[selectedTempBanIndex];
                            State.TempBannedFCs.erase(targetFC);
                            State.Save();
                        }
                    }
                }

                ImGui::Dummy(ImVec2(10, 10) * State.dpiScale);
                ImGui::TextColored(ImVec4(1, 0, 0, 1), "注意：临时封禁功能\n仅在作为房主时生效！");
                ImGui::EndGroup();
            }
        }

        if (openHistory) {
            ImGui::Dummy(ImVec2(0, 3)* State.dpiScale);
            if (ImGui::CollapsingHeader("玩家历史", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::Text("最近 100 名玩家：");

            static std::string historySearchBuf = "";
            ImGui::SetNextItemWidth(200);
            InputString("##HistorySearch", &historySearchBuf);
            ImGui::SameLine();
            ImGui::TextDisabled("搜索");
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("按名称、好友代码或 PUID 筛选");

            static int selectedIndex = -1;

            static std::string lastSearchQuery = "";
            if (historySearchBuf != lastSearchQuery) {
                lastSearchQuery = historySearchBuf;
                selectedIndex = -1;
            }

            std::vector<std::string> decoratedStorage;
            decoratedStorage.reserve(State.PlayerHistory.size());
            std::vector<const char*> names;
            std::vector<int> filteredIndices;

            names.reserve(State.PlayerHistory.size());
            filteredIndices.reserve(State.PlayerHistory.size());

            std::string searchQuery = historySearchBuf;
            std::transform(searchQuery.begin(), searchQuery.end(), searchQuery.begin(), ::tolower);

            for (int i = 0; i < (int)State.PlayerHistory.size(); ++i)
            {
                auto& p = State.PlayerHistory[i];
                auto itf = State.platformFilters.find(p.Platform);
                bool visible = (itf != State.platformFilters.end()) ? itf->second : true;
                if (!visible) continue;

                if (!searchQuery.empty()) {
                    std::string lnick = p.Nick;
                    std::transform(lnick.begin(), lnick.end(), lnick.begin(), ::tolower);
                    std::string lfc = p.FriendCode;
                    std::transform(lfc.begin(), lfc.end(), lfc.begin(), ::tolower);
                    std::string lpuid = p.Puid;
                    std::transform(lpuid.begin(), lpuid.end(), lpuid.begin(), ::tolower);

                    if (lnick.find(searchQuery) == std::string::npos &&
                        lfc.find(searchQuery) == std::string::npos &&
                        lpuid.find(searchQuery) == std::string::npos)
                        continue;
                }
                std::string decorated = p.Nick;

                if (p.NameCheck) decorated = "[!] " + decorated;
                bool inWL = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), p.FriendCode) != State.WhitelistFriendCodes.end();
                bool inBL = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), p.FriendCode) != State.BlacklistFriendCodes.end();
                if (inWL) decorated = "[+] " + decorated;
                if (inBL) decorated = "[-] " + decorated;

                decoratedStorage.push_back(std::move(decorated));
                names.push_back(decoratedStorage.back().c_str());
                filteredIndices.push_back(i);
            }

            if (names.empty())
            {
                selectedIndex = -1;
            }
            else
            {
                if (selectedIndex >= (int)names.size()) selectedIndex = (int)names.size() - 1;

                ImGui::PushItemWidth(200);
                if (ImGui::ListBox("##PlayerList", &selectedIndex, names.data(), (int)names.size(), 10))
                {
                    if (selectedIndex < 0 || selectedIndex >= (int)filteredIndices.size()) selectedIndex = -1;
                }
                ImGui::PopItemWidth();

                if (selectedIndex >= 0)
                {
                    int realIndex = filteredIndices[selectedIndex];
                    auto& p = State.PlayerHistory[realIndex];

                    ImGui::SameLine();
                    ImGui::BeginGroup();

                    ImGui::Text("是否使用修改客户端：%s", p.IsModded ? "是" : "否");
                    if (p.IsModded && !p.ModClient.empty()) ImGui::Text("客户端名称：%s", p.ModClient.c_str());
                    ImGui::NewLine();
                    ImGui::Text("好友代码：%s", p.FriendCode.c_str());
                    ImGui::Text("PUID：%s", p.Puid.c_str());
                    ImGui::Text("等级：%d", p.Level);
                    ImGui::Text("平台：%s", p.Platform.c_str());
                    ImGui::Text("名称检查器：%s", p.NameCheck ? "是" : "无");
                    ImGui::NewLine();

                    if (AnimatedButton("复制信息"))
                    {
                        std::string infoText = "玩家信息 - " + p.Nick + ":\n" +
                            "平台：" + p.Platform + "\n" +
                            "等级：" + std::format("{}", p.Level) + "\n" +
                            "PUID：" + p.Puid + "\n" +
                            "好友代码：" + p.FriendCode + "\n"
                            "使用修改客户端：" + (p.IsModded ? "是" : "否") + "\n" +
                            (p.IsModded && !p.ModClient.empty() ? ("客户端名称：" + p.ModClient + "\n") : "") +
                            "名称检查器中：" + (p.NameCheck ? "是" : "否");
                        ClipboardHelper_PutClipboardString(convert_to_string(infoText), NULL);
                    }

                    if (AnimatedButton("清除玩家"))
                    {
                        State.RemovedPlayers.insert(p.FriendCode);
                        State.PlayerHistory.erase(State.PlayerHistory.begin() + realIndex);
                        State.Save();
                        selectedIndex = -1;
                    }

                    ImGui::EndGroup();
                    ImGui::Spacing();

                    bool inWL = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), p.FriendCode) != State.WhitelistFriendCodes.end();
                    std::string wLabel = inWL ? "从白名单移除" : "加入白名单";

                    if (AnimatedButton(wLabel.c_str()))
                    {
                        if (inWL)
                            RemoveFromWhitelist(p.FriendCode);
                        else
                        {
                            AddToWhitelist(p.FriendCode);
                            RemoveFromBlacklist(p.FriendCode);
                        }
                        State.Save();
                        p;
                    }

                    ImGui::SameLine();

                    bool inBL = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), p.FriendCode) != State.BlacklistFriendCodes.end();
                    std::string bLabel = inBL ? "从黑名单移除" : "加入黑名单";

                    if (AnimatedButton(bLabel.c_str()))
                    {
                        if (inBL)
                            RemoveFromBlacklist(p.FriendCode);
                        else
                        {
                            AddToBlacklist(p.FriendCode);
                            RemoveFromWhitelist(p.FriendCode);
                        }
                        State.Save();
                    }

                    ImGui::SameLine();

                    std::string lowName = p.Nick;
                    std::transform(lowName.begin(), lowName.end(), lowName.begin(), ::tolower);
                    std::string ncLabel = p.NameCheck ? "从名称检查器移除" : "加入名称检查器";

                    if (AnimatedButton(ncLabel.c_str()))
                    {
                        if (p.NameCheck)
                        {
                            State.LockedNames.erase(std::remove(State.LockedNames.begin(), State.LockedNames.end(), lowName), State.LockedNames.end());
                            p.NameCheck = false;
                        }
                        else
                        {
                            State.LockedNames.push_back(lowName);
                            p.NameCheck = true;
                        }
                        for (auto& rp : State.PlayerHistory) {
                            std::string lc = rp.Nick;
                            std::transform(lc.begin(), lc.end(), lc.begin(), ::tolower);
                            rp.NameCheck = (std::find(State.LockedNames.begin(), State.LockedNames.end(), lc) != State.LockedNames.end());
                        }
                        State.Save();
                    }
                }
            }

            ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
            ImGui::Separator();
            ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

            if (ImGui::Button("清空历史"))
            {
                for (auto& pp : State.PlayerHistory) State.RemovedPlayers.insert(pp.FriendCode);
                State.PlayerHistory.clear();
                selectedIndex = -1;
                State.Save();
            }
            ImGui::SameLine(0, 20);
            if (ImGui::Button("更新玩家历史"))
            {
                bool changed = false;
                for (auto pctrl : GetAllPlayerControl())
                {
                    if (!pctrl || pctrl == *Game::pLocalPlayer) continue;
                    auto data = GetPlayerData(pctrl);
                    if (!data || data->fields.Disconnected) continue;

                    std::string fc = convert_from_string(data->fields.FriendCode);
                    std::string name = strToLower(RemoveHtmlTags(convert_from_string(GetPlayerOutfit(data)->fields.PlayerName)));
                    std::string puid = convert_from_string(data->fields.Puid);
                    int level = data->fields.PlayerLevel + 1;

                    if (fc.empty() || name.empty() || level <= 0) continue;
                    if (State.RemovedPlayers.count(fc)) State.RemovedPlayers.erase(fc);

                    bool exists = false;
                    for (auto& rp : State.PlayerHistory) if (rp.FriendCode == fc) { exists = true; break; }
                    if (exists) continue;

                    std::string platform = "未知（未知）";
                    auto client = app::InnerNetClient_GetClientFromCharacter((InnerNetClient*)(*Game::pAmongUsClient), pctrl, NULL);
                    if (client != nullptr && client->fields.PlatformData != nullptr && pctrl->fields._.OwnerId == client->fields.Id) {
                        platform = GetPlatformName(client->fields.PlatformData->fields.Platform, true);
                    }

                    std::string lcname = name;
                    std::transform(lcname.begin(), lcname.end(), lcname.begin(), ::tolower);
                    bool nameCheck = (std::find(State.LockedNames.begin(), State.LockedNames.end(), lcname) != State.LockedNames.end());

                    bool isCheater = false;
                    std::string cheatName = "";
                    int pid = data->fields.PlayerId;
                    auto modIt = State.modUsers.find(pid);
                    if (modIt != State.modUsers.end()) {
                        std::string modVersionDisplay = modIt->second[1].empty() ? "" : " " + modIt->second[1];
                        cheatName = RemoveHtmlTags(modIt->second[0] + modVersionDisplay);
                        isCheater = true;
                    }

                    if (State.PlayerHistory.size() >= 100)
                        State.PlayerHistory.pop_front();

                    State.PlayerHistory.push_back({ name, fc, puid, level, platform, nameCheck, isCheater, cheatName });
                    changed = true;
                }
                if (changed) State.Save();
            }

            ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

            if (ImGui::CollapsingHeader("平台筛选"))
            {
                ImGui::Columns(2, NULL, false);

                for (size_t i = 0; i < PLATFORM_FILTERS.size(); i++)
                {
                    ToggleButton(PLATFORM_FILTERS[i].c_str(), &State.platformFilters[PLATFORM_FILTERS[i]]);

                    if (i == (PLATFORM_FILTERS.size() + 1) / 2 - 1)
                        ImGui::NextColumn();
                }

                ImGui::Columns(1);
            }

            ImGui::Dummy(ImVec2(5, 5)* State.dpiScale);
            }

            if (ImGui::CollapsingHeader("大厅历史", ImGuiTreeNodeFlags_DefaultOpen)) {
                if (State.LobbyHistory.empty()) {
                    ImGui::TextDisabled("尚未访问过大厅。");
                }
                else {
                    SliderIntV2("显示大厅数量", &State.LobbyHistoryLimit, 1, 50, "%d", ImGuiSliderFlags_NoInput);
                    int displayCount = (int)State.LobbyHistory.size() < State.LobbyHistoryLimit ? (int)State.LobbyHistory.size() : State.LobbyHistoryLimit;
                    ImGui::Text("最近 %d/%d 个大厅：", displayCount, State.LobbyHistoryLimit);
                    ImGui::Columns(3, "lobbyHistoryCols", false);
                    ImGui::SetColumnWidth(0, 80 * State.dpiScale);
                    ImGui::SetColumnWidth(1, 120 * State.dpiScale);
                    ImGui::SetColumnWidth(2, 160 * State.dpiScale);

                    ImGui::TextDisabled("房间码"); ImGui::NextColumn();
                    ImGui::TextDisabled("房主"); ImGui::NextColumn();
                    ImGui::NextColumn();
                    ImGui::Separator();

                    int lobbyCount = 0;
                    for (auto& lobby : State.LobbyHistory) {
                        if (lobbyCount >= State.LobbyHistoryLimit) break;
                        lobbyCount++;
                        ImGui::Text("%s", lobby.Code.c_str());
                        ImGui::NextColumn();
                        ImGui::Text("%s", lobby.HostName.empty() ? "未知" : lobby.HostName.c_str());
                        ImGui::NextColumn();
                        if (AnimatedButton(("复制##" + lobby.Code).c_str()))
                            ImGui::SetClipboardText(lobby.Code.c_str());
                        ImGui::SameLine();
                        if (AnimatedButton(("加入##" + lobby.Code).c_str())) {
                            State.JoinLobbyCode = lobby.Code;
                            State.JoinLobby = true;
                        }
                        ImGui::SameLine();
                        if (AnimatedButton(("清除##" + lobby.Code).c_str())) {
                            State.LobbyHistory.erase(std::remove_if(State.LobbyHistory.begin(), State.LobbyHistory.end(),
                                [&lobby](const auto& l) { return l.Code == lobby.Code; }), State.LobbyHistory.end());
                            break;
                        }
                        ImGui::NextColumn();
                    }
                    ImGui::Columns(1);

                    ImGui::Dummy(ImVec2(4, 4) * State.dpiScale);
                    if (AnimatedButton("清空历史##lobby"))
                        State.LobbyHistory.clear();
                }
            }
        }

        if (openOptions) {
            if ((IsInGame() || IsInLobby()) && GameOptions().HasOptions()) {
                GameOptions options;
                /*std::string hostText = std::format("Host: {}", RemoveHtmlTags(GetHostUsername()));
                ImGui::Text(const_cast<char*>(hostText.c_str()));*/

                if (options.GetGameMode() == GameModes__Enum::Normal)
                {
                    auto allPlayers = GetAllPlayerControl();
                    RoleRates roleRates = RoleRates(options, (int)allPlayers.size());
                    // this should be all the major ones. if people want more they're simple enough to add.
                    ImGui::Text("视觉任务：%s", (options.GetBool(app::BoolOptionNames__Enum::VisualTasks) ? "开启" : "关闭"));
                    switch (options.GetInt(app::Int32OptionNames__Enum::TaskBarMode)) {
                    case 0:
                        ImGui::Text("任务进度条更新：总是");
                        break;
                    case 1:
                        ImGui::Text("任务进度条更新：会议时");
                        break;
                    case 2:
                        ImGui::Text("任务进度条更新：从不");
                        break;
                    default:
                        ImGui::Text("任务进度条更新：其他");
                        break;
                    }
                    ImGui::Text("确认驱逐：%s", (options.GetBool(app::BoolOptionNames__Enum::ConfirmImpostor) ? "开启" : "关闭"));
                    switch (options.GetInt(app::Int32OptionNames__Enum::KillDistance)) {
                    case 0:
                        ImGui::Text("击杀距离：短");
                        break;
                    case 1:
                        ImGui::Text("击杀距离：中");
                        break;
                    case 2:
                        ImGui::Text("击杀距离：长");
                        break;
                    default:
                        ImGui::Text("击杀距离：其他");
                        break;
                    }

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("工程师最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Engineer));
                    ImGui::Text("工程师概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Engineer));
                    ImGui::Text("工程师管道冷却：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::EngineerCooldown, 1.0F));
                    ImGui::Text("工程师在管道内持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::EngineerInVentMaxTime, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("科学家最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Scientist));
                    ImGui::Text("科学家概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Scientist));
                    ImGui::Text("科学家生命体征冷却：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::ScientistCooldown, 1.0F));
                    ImGui::Text("科学家电池持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::ScientistBatteryCharge, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("制造噪音者最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Noisemaker));
                    ImGui::Text("制造噪音者概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Noisemaker));
                    ImGui::Text("制造噪音者警报持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::NoisemakerAlertDuration, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("追踪者最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Tracker));
                    ImGui::Text("追踪者概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Tracker));
                    ImGui::Text("追踪冷却：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::TrackerDuration, 1.0F));
                    ImGui::Text("追踪持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::TrackerCooldown, 1.0F));
                    ImGui::Text("追踪延迟：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::TrackerDelay, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("侦探最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Detective));
                    ImGui::Text("侦探概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Detective));
                    ImGui::Text("侦探嫌疑人数量上限：%.2f", options.GetFloat(app::FloatOptionNames__Enum::DetectiveSuspectLimit, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("守护天使最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::GuardianAngel));
                    ImGui::Text("守护天使概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::GuardianAngel));
                    ImGui::Text("守护天使保护冷却：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::GuardianAngelCooldown, 1.0F));
                    ImGui::Text("守护天使保护持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::ProtectionDurationSeconds, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("影响者最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::SpiritGuide));
                    ImGui::Text("影响者概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::SpiritGuide));
                    ImGui::Text("影响者消息冷却：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::SpiritGuideCooldownSeconds, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("变形者最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Shapeshifter));
                    ImGui::Text("变形者概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Shapeshifter));
                    ImGui::Text("变形者变形冷却：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::ShapeshifterCooldown, 1.0F));
                    ImGui::Text("变形者变形持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::ShapeshifterDuration, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("幻影最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Phantom));
                    ImGui::Text("幻影概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Phantom));
                    ImGui::Text("幻影隐身冷却：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::PhantomCooldown, 1.0F));
                    ImGui::Text("幻影隐身持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::PhantomDuration, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("毒蛇最大数量：%d", roleRates.GetRoleCount(app::RoleTypes__Enum::Viper));
                    ImGui::Text("毒蛇概率：%d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Viper));
                    ImGui::Text("毒蛇溶解时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::ViperDissolveTime, 1.0F));
                }
                else if (options.GetGameMode() == GameModes__Enum::HideNSeek) {

                    int ImpostorId = options.GetInt(app::Int32OptionNames__Enum::ImpostorPlayerID);
                    if (ImpostorId < 0) {
                        ImGui::Text("内鬼：轮流担任");
                    }
                    else {
                        std::string ImpostorName = std::format("已选内鬼：{}", convert_from_string(NetworkedPlayerInfo_get_PlayerName(GetPlayerDataById(ImpostorId), nullptr)));
                        ImGui::Text(const_cast<char*>(ImpostorName.c_str()));
                    }
                    ImGui::Text("手电筒模式：%s", (options.GetBool(app::BoolOptionNames__Enum::UseFlashlight) ? "开启" : "关闭"));
                    ImGui::Text("显示名称：%s", (options.GetBool(app::BoolOptionNames__Enum::ShowCrewmateNames) ? "开启" : "关闭"));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("最大管道使用次数：%d", options.GetInt(app::Int32OptionNames__Enum::CrewmateVentUses));
                    ImGui::Text("在管道内持续时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::CrewmateTimeInVent, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("躲藏时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::EscapeTime, 1.0F));
                    ImGui::Text("最终躲藏时间：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::FinalEscapeTime, 1.0F));
                    ImGui::Text("追捕者最终速度：%.2f 秒", options.GetFloat(app::FloatOptionNames__Enum::SeekerFinalSpeed, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("躲藏者手电筒大小：% .2fx", options.GetFloat(app::FloatOptionNames__Enum::CrewmateFlashlightSize, 1.0F));
                    ImGui::Text("追捕者手电筒大小：% .2fx", options.GetFloat(app::FloatOptionNames__Enum::ImpostorFlashlightSize, 1.0F));
                    ImGui::Text("最终躲藏追捕者地图：%s", (options.GetBool(app::BoolOptionNames__Enum::SeekerFinalMap) ? "开启" : "关闭"));
                    ImGui::Text("最终躲藏提示：%s", (options.GetBool(app::BoolOptionNames__Enum::SeekerPings) ? "开启" : "关闭"));
                    ImGui::Text("提示间隔：% .2f 秒", options.GetFloat(app::FloatOptionNames__Enum::MaxPingTime, 1.0F));
                }
            }
            else CloseOtherGroups(Groups::General);
        }
        ImGui::EndChild();
        ImGui::EndChild();
    }
}
