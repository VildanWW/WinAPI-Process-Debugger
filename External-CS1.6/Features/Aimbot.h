#pragma once
#include "IBaseFeature.h"

namespace ProcessDebugger {
	namespace Features {
		class Aimbot : public IBaseFeature {
		private:
		public:
			Aimbot();

			void UpDate() override;
			void MenuRender() override;
		};
	}
}