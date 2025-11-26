#include "Main.hpp"

#include "Resource.h"

ATOM glob::RegClass(void)
{
	const WNDCLASSEXW wcex
	{
		.cbSize{sizeof(WNDCLASSEX)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(hInstance, MAKEINTRESOURCE(IDI_PEANOROTATE))},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{MAKEINTRESOURCEW(IDC_PEANOROTATE)},
		.lpszClassName{szWindowClass},
		.hIconSm{LoadIconW(hInstance, MAKEINTRESOURCE(IDI_SMALL))}
	};

	return RegisterClassExW(&wcex);
}
