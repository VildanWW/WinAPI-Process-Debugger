#pragma once
#include <Windows.h>

namespace External_Cheat {
	namespace Core {
		class ProcessHandler {
		private:
			HANDLE hProcess = nullptr;
			DWORD procId = 0;
			HWND hwnd = nullptr;

			uintptr_t FindModuleAddress(DWORD procId, const wchar_t* modName);

			bool AttachToProcess();
		public:
			ProcessHandler();

			~ProcessHandler();

			bool Initializiting();
			void Shutdown();

			HANDLE GetHandle() const { return hProcess; }
			DWORD GetPid() const { return procId; }
			HWND GetHwnd() const { return hwnd; }
		};
	}
}