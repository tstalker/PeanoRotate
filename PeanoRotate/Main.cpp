#include "Main.hpp"

#include "Resource.h"

constexpr auto MAX_LOADSTRING(100);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	glob::hInstance = hInstance;
	LoadStringW(hInstance, IDC_PEANOROTATE, glob::szWindowClass, MAX_LOADSTRING);
	LoadStringW(hInstance, IDS_APP_TITLE, glob::szWindowTitle, MAX_LOADSTRING);
	glob::RegClass();

	if(!glob::InitInstance(nCmdShow))
	{
		return FALSE;
	}

	auto hAccelTable(LoadAcceleratorsW(hInstance, MAKEINTRESOURCE(IDC_PEANOROTATE)));

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		if(!TranslateAcceleratorW(msg.hwnd, hAccelTable, &msg))
		{
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
	}

	return static_cast<int>(msg.wParam);
}

HINSTANCE glob::hInstance(nullptr);
WCHAR glob::szWindowClass[MAX_LOADSTRING]{};
WCHAR glob::szWindowTitle[MAX_LOADSTRING]{};
