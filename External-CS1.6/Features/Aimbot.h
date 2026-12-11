#pragma once
#include "IBaseFeature.h"

namespace External_Cheat {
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