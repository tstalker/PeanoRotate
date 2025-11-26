#include "Main.hpp"

#include "Resource.h"

LRESULT glob::MenuProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret{};
	const auto wmId(LOWORD(wParam));

	switch(wmId)
	{
	case IDM_ABOUT:
		DialogBoxParamW(hInstance, MAKEINTRESOURCE(IDD_ABOUTBOX), hwnd, About, 0);
		break;

	case IDM_EXIT:
		DestroyWindow(hwnd);
		break;

	default:
		ret = DefWindowProcW(hwnd, message, wParam, lParam);
	}

	return ret;
}
