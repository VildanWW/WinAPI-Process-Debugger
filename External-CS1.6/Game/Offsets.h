#pragma once
#include <cstdint>

namespace External_Cheat {
	namespace Offsets {
        inline uintptr_t clientBase = 0;
        inline uintptr_t hwBase = 0;

        inline uintptr_t positionPlayers = 0;
        inline uintptr_t statePlayers = 0;
        inline uintptr_t teamStatePlayers = 0;
        inline uintptr_t myState = 0;
        inline uintptr_t viewMatrix = 0;
        inline uintptr_t viewAngles = 0;
        inline uintptr_t punch = 0;
        inline uintptr_t responseJump = 0;
        inline uintptr_t flagJump = 0;

        inline void LoadForBuild(int build) noexcept {
            switch (build) {
                case 10422: // This is my assembly build, because i have set const values and didn't use method of signatures
                    positionPlayers = 0x2F3DB44;
                    statePlayers = 0x3EF8CC;
                    teamStatePlayers = 0x2143DC;
                    myState = 0x2ED09E4;
                    viewMatrix = 0x73BB90;
                    viewAngles = 0x2DC2B20;
                    punch = 0x2F324F0;
                    responseJump = 0x1A0EA8;
                    flagJump = 0x1E94C0;
                    break;
            }
        }
	}
}