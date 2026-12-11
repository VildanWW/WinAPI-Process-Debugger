#include <memory>
#include <thread>

#include "Bhop.h"
#include "Aimbot.h"
#include "RCS.h"
#include "Esp.h"

#include "FeatureManager.h"
#include "ProcessHandler.h"
#include "GameDataBus.h"
#include "Settings.h"
#include "IBaseFeature.h"

namespace External_Cheat {
	namespace Features {
		FeatureManager::FeatureManager(Core::ProcessHandler* processHandler, Core::GameDataBus* gameDataBus) : processHandler(processHandler), gameDataBus(gameDataBus) {
			features.push_back(std::make_unique<Bhop>());
			features.push_back(std::make_unique<Aimbot>());
			features.push_back(std::make_unique<RCS>());
			features.push_back(std::make_unique<Esp>());

			for (int i = 0; i < features.size(); i++) {
				features[i]->SetProcessHandler(processHandler);
				features[i]->SetGameDataBus(gameDataBus);

				if (features[i]->GetFeatureId() == FeatureID::Visualizer) {
					auto featureWh = static_cast<Esp*>(features[i].get());
					featureWh->Initialization();
				}
			}
		}

		void FeatureManager::UpdateLoop() {
            while (Settings::running.load()) {
				{
					std::unique_lock<std::mutex> lock(mtxCycleRun);
					cvCycleRun.wait(lock, [this]() {
						return !features.empty() || !Settings::running;
					});
				}

				if (!Settings::running.load()) break;

                for (int i = 0; i < features.size(); i++) {
                    if (features[i]->GetEnabled() && features[i]->GetFeatureId() != FeatureID::BunnyHop) {
                        features[i]->UpDate();
                    }
                }
				std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
		}

		void FeatureManager::UpdateFastLoop() {
			while (Settings::running.load()) {
				{
					std::unique_lock<std::mutex> lock(mtxCycleRun);
					cvCycleRun.wait(lock, [this]() {
						return !features.empty() || !Settings::running;
					});
				}

				if (!Settings::running.load()) break;

				for (int i = 0; i < features.size(); i++) {
					if (features[i]->GetEnabled() && features[i]->GetFeatureId() == FeatureID::BunnyHop) {
						features[i]->UpDate();
					}
				}
				std::this_thread::sleep_for(std::chrono::milliseconds(0));
			}
		}

		FeatureManager::~FeatureManager() {};
	}
}
