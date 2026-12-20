#pragma once
#include <optional>
#include <chrono>
#include <format>
#include "il2cpp-helpers.h"
#include "game.h"
#include "imgui/imgui.h"

using namespace app;

#define ALL_EVENTS \
	ADD_EVENT (KILL, "击杀"), \
	ADD_EVENT (VENT, "钻管道"), \
	ADD_EVENT (TASK, "任务"), \
	ADD_EVENT (REPORT, "报告"), \
	ADD_EVENT (MEETING, "会议"), \
	ADD_EVENT (VOTE, "投票"), \
	ADD_EVENT (CHEAT, "作弊"), \
	ADD_EVENT (DISCONNECT, "断开连接"), \
	ADD_EVENT (SHAPESHIFT, "变形"), \
	ADD_EVENT (PROTECTPLAYER, "保护"), \
	ADD_EVENT (PHANTOM, "幻影"), \
	ADD_EVENT (SABOTAGE, "破坏"), \
	ADD_EVENT (WALK, "行走"), \
	ADD_EVENT (MODERATION, "管理")

enum class EVENT_TYPES {
#define ADD_EVENT(name, desc) EVENT_ ## name
	ALL_EVENTS,
#undef ADD_EVENT
	EVENT_TYPES_SIZE
};

enum class VENT_ACTIONS {
	VENT_ENTER,
	VENT_EXIT
};

enum class CHEAT_ACTIONS {
	CHEAT_TELEPORT,
	CHEAT_KILL_IMPOSTOR
};

enum class PHANTOM_ACTIONS {
	PHANTOM_VANISH,
	PHANTOM_APPEAR
};

enum class SABOTAGE_ACTIONS {
	SABOTAGE_CALL,
	SABOTAGE_FIX
};

const std::vector<const char*> CHEAT_ACTION_NAMES = { "传送", "异常击杀" };

struct EVENT_PLAYER {
	Game::PlayerId playerId;
	Game::ColorId colorId;
	std::string playerName;
	bool isDead;
	bool isAngel;
	bool isProtected;

	EVENT_PLAYER() {
		playerId = Game::NoPlayerId;
		colorId = Game::NoColorId;
		playerName = "";
		isDead = false;
		isAngel = false;
		isProtected = false;
	}

	EVENT_PLAYER(NetworkedPlayerInfo* playerInfo) {
		if (playerInfo == NULL) {
			playerId = Game::NoPlayerId;
			colorId = Game::NoColorId;
			playerName = "错误";
			isDead = false;
			isAngel = false;
			isProtected = false;
			return;
		}

		playerId = playerInfo->fields.PlayerId;

		auto outfit = app::NetworkedPlayerInfo_get_DefaultOutfit(playerInfo, nullptr);
		if (outfit != nullptr)
		{
			colorId = outfit->fields.ColorId;
			playerName = convert_from_string(outfit->fields.PlayerName);
		}
		else
		{
			colorId = Game::NoColorId;
			playerName = "错误";
		}

		isDead = playerInfo->fields.IsDead;
		isAngel = (playerInfo->fields.Role) ? playerInfo->fields.Role->fields.Role == RoleTypes__Enum::GuardianAngel : false;
		
		if (auto object = app::NetworkedPlayerInfo_get_Object(playerInfo, NULL))
			isProtected = (object->fields.protectedByGuardianId >= 0);
		else
			isProtected = false;
	}
};

class EventInterface {
protected:
	EVENT_TYPES eventType;
	EVENT_PLAYER source;
	std::chrono::system_clock::time_point timestamp;
public:
	EventInterface(const EVENT_PLAYER& source, EVENT_TYPES eventType) {
		this->source = source;
		this->eventType = eventType;
		this->timestamp = std::chrono::system_clock::now();
	}
	virtual ~EventInterface() {}
	virtual void Output() = 0;
	virtual void ColoredEventOutput() = 0;
	EVENT_TYPES getType() const { return this->eventType; }
	const EVENT_PLAYER& getSource() const { return this->source; }
	const std::chrono::system_clock::time_point& GetTimeStamp() const { return this->timestamp; }
};

class KillEvent : public EventInterface {
private:
	EVENT_PLAYER target;
	Vector2 position;
	Vector2 targetPosition;
	SystemTypes__Enum systemType;
public:
	KillEvent(const EVENT_PLAYER& source, const EVENT_PLAYER& target, const Vector2& position, const Vector2& targetPosition);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	std::optional<EVENT_PLAYER> GetTarget() { return this->target; }
	Vector2 GetPosition() { return this->position; }
	Vector2 GetTargetPosition() { return this->targetPosition; }
	SystemTypes__Enum GetSystemType() { return this->systemType; }
};

class VentEvent : public EventInterface {
private:
	Vector2 position;
	SystemTypes__Enum systemType;
	VENT_ACTIONS action;
public:
	VentEvent(const EVENT_PLAYER& source, const Vector2& position, VENT_ACTIONS action);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	Vector2 GetPosition() { return this->position; }
	VENT_ACTIONS GetEventActionEnum() { return this->action; }
	std::string GetEventActionString()
	{
		switch (this->action)
		{
		case VENT_ACTIONS::VENT_ENTER:
			return std::string("进入");
			break;

		case VENT_ACTIONS::VENT_EXIT:
			return std::string("离开");
			break;

		default:
			break;
		}
	}
};

class SabotageEvent : public EventInterface {
private:
	SystemTypes__Enum systemType;
	SABOTAGE_ACTIONS action;
public:
	SabotageEvent(const EVENT_PLAYER& source, SystemTypes__Enum systemType, SABOTAGE_ACTIONS action);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	SABOTAGE_ACTIONS GetEventActionEnum() { return this->action; }
	std::string GetSystemType() {
		switch (this->systemType) {
		case SystemTypes__Enum::Electrical:
			return "灯光";
			break;
		case SystemTypes__Enum::Reactor:
			return "反应堆";
			break;
		case SystemTypes__Enum::Laboratory:
			return "地震稳定器";
			break;
		case SystemTypes__Enum::HeliSabotage:
			return "坠毁航线";
			break;
		case SystemTypes__Enum::LifeSupp:
			return "氧气";
			break;
		case SystemTypes__Enum::MushroomMixupSabotage:
			return "蘑菇混乱";
			break;
		case SystemTypes__Enum::Comms:
			return "通讯";
			break;
		default:
			return "未知";
			break;
		}
	}
	std::string GetEventActionString()
	{
		switch (this->action)
		{
		case SABOTAGE_ACTIONS::SABOTAGE_CALL:
			return std::string("破坏");
			break;

		case SABOTAGE_ACTIONS::SABOTAGE_FIX:
			return std::string("修复");
			break;

		default:
			break;
		}
	}
};

class TaskCompletedEvent : public EventInterface {
private:
	std::optional<TaskTypes__Enum> taskType;
	Vector2 position;
	SystemTypes__Enum systemType;
public:
	TaskCompletedEvent(const EVENT_PLAYER& source, const std::optional<TaskTypes__Enum>& taskType, const Vector2& position);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	std::optional<TaskTypes__Enum> GetTaskType() { return this->taskType; }
	Vector2 GetPosition() { return this->position; }
	SystemTypes__Enum GetSystemType() { return this->systemType; }

};

class ReportDeadBodyEvent : public EventInterface {
private:
	std::optional<EVENT_PLAYER> target;
	Vector2 position;
	std::optional<Vector2> targetPosition;
	SystemTypes__Enum systemType;
public:
	ReportDeadBodyEvent(const EVENT_PLAYER& source, const std::optional<EVENT_PLAYER>& target, const Vector2& position, const std::optional<Vector2>& targetPosition);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	std::optional<EVENT_PLAYER> GetTarget() { return this->target; }
	Vector2 GetPosition() { return this->position; }
	std::optional<Vector2> GetTargetPosition() { return this->targetPosition; }
	SystemTypes__Enum GetSystemType() { return this->systemType; }
};

class CastVoteEvent : public EventInterface {
private:
	std::optional<EVENT_PLAYER> target;
public:
	CastVoteEvent(const EVENT_PLAYER& source, const std::optional<EVENT_PLAYER>& target);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	std::optional<EVENT_PLAYER> GetTarget() { return this->target; }
};

class CheatDetectedEvent : public EventInterface {
private:
	CHEAT_ACTIONS action;
public:
	CheatDetectedEvent(const EVENT_PLAYER& source, CHEAT_ACTIONS action);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	CHEAT_ACTIONS GetCheatAction() { return this->action; }
};

class DisconnectEvent : public EventInterface {
public:
	DisconnectEvent(const EVENT_PLAYER& source);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
};

class ModerationEvent : public EventInterface {
private:
	std::string message;
public:
	ModerationEvent(const EVENT_PLAYER& source, const std::string& message);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
};

class ShapeShiftEvent : public EventInterface {
private:
	EVENT_PLAYER target;
public:
	ShapeShiftEvent(const EVENT_PLAYER& source, const EVENT_PLAYER& target);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	EVENT_PLAYER GetTarget() { return this->target; }
};

class ProtectPlayerEvent : public EventInterface {
private:
	EVENT_PLAYER target;
public:
	ProtectPlayerEvent(const EVENT_PLAYER& source, const EVENT_PLAYER& target);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	EVENT_PLAYER GetTarget() { return this->target; }
};

class WalkEvent : public EventInterface {
private:
	Vector2 position;
public:
	WalkEvent(const EVENT_PLAYER& source, const Vector2& position);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	Vector2 GetPosition() { return this->position; }
};

class PhantomEvent : public EventInterface {
private:
	PHANTOM_ACTIONS action;
public:
	PhantomEvent(const EVENT_PLAYER& source, PHANTOM_ACTIONS action);
	virtual void Output() override;
	virtual void ColoredEventOutput() override;
	PHANTOM_ACTIONS GetEventActionEnum() { return this->action; }
	std::string GetEventActionString()
	{
		switch (this->action)
		{
		case PHANTOM_ACTIONS::PHANTOM_VANISH:
			return std::string("隐身");
			break;

		case PHANTOM_ACTIONS::PHANTOM_APPEAR:
			return std::string("出现");
			break;

		default:
			break;
		}
	}
};