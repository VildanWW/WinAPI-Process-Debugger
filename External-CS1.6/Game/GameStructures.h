#pragma once
#include <vector>

#include "ProjectMath.h"

namespace External_Cheat {
	namespace Data {
		struct PlayerData {
			ProjectMath::Vector3 pos{};
			int state = 0;
			int team = 0;
			int index = -1;
			int yaw = 0;
		};

		struct GameShapshot {
			ProjectMath::ViewMatrix viewMatrix{};
			ProjectMath::Vector3 myPosition{};
			std::vector<PlayerData> players;
			int lockedTargetIndex = -1;
		};

		inline constexpr size_t countPlayers = 32; // basic count people = 32
	}
}