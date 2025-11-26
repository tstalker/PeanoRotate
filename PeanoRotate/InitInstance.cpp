#include "Main.hpp"

BOOL glob::InitInstance(int nCmdShow)
{
	auto hwnd(CreateWindowExW(0, szWindowClass, szWindowTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0,
		CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return FALSE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);
	return TRUE;
}
