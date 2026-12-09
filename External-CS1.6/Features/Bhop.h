#pragma once
#include "IBaseFeature.h"

namespace ProcessDebugger {
	namespace Features {
        class Bhop : public IBaseFeature {
        private:
            uintptr_t jump;
            uintptr_t air;
        public:
            Bhop();

            void UpDate() override;
            void MenuRender() override;
        };
	}
}