#pragma once

#include "GameStructures.h"

namespace External_Cheat {
	namespace Core {
		class GameDataBus;
		class ProcessHandler;
	}
}

namespace External_Cheat {
	namespace Core {
		class EntityManager {
		private:
			bool IsPlayerActive(int indexPlayer) noexcept;

			ProcessHandler* handler = nullptr;

			unsigned char lastPulse[Data::countPlayers];
		public:
			explicit EntityManager(ProcessHandler* processHandler) noexcept;

			void MemoryLoop(GameDataBus* dataBus);

			Data::GameShapshot GameSnapshotUpdate(int lockedTargetIdx);
		};
	}
}

