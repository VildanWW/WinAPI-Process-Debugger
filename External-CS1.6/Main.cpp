#include <memory>
#include <thread>

#include "EntityManager.h"
#include "FeatureManager.h"
#include "ProcessHandler.h"
#include "GameDataBus.h"
#include "Settings.h"
#include "Offsets.h"
using namespace External_Cheat::Features;
using namespace External_Cheat::Core;
using namespace External_Cheat::Settings;

int main() {
    External_Cheat::Offsets::LoadForBuild(10422);
    ProcessHandler processHandler;
    if (!processHandler.Initializiting()) {
        return -1;
    }
    EntityManager entityManager(&processHandler);
    GameDataBus gameDataBus;
    
    FeatureManager featureManager(&processHandler, &gameDataBus);

    std::thread memoryLoopThread(&EntityManager::MemoryLoop, &entityManager, &gameDataBus);
    std::thread featuresThread(&FeatureManager::UpdateLoop, &featureManager);
    std::thread featuresFastThread(&FeatureManager::UpdateFastLoop, &featureManager);

    while (running.load()) {
        if (GetAsyncKeyState(VK_END)) {
            running.store(false);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    if (featuresThread.joinable()) {
        featuresThread.join();
    }

    if (featuresFastThread.joinable()) {
        featuresFastThread.join();
    }

    if (memoryLoopThread.joinable()) {
        memoryLoopThread.join();
    }
    return 0;
}