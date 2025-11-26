#pragma once

#include "framework.h"

#include "wtaPolygon.hpp"
#include "wtaRectangle.hpp"

namespace glob
{
	BOOL InitInstance(int);
	ATOM RegClass(void);
	INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);
	LRESULT CALLBACK MenuProc(HWND, UINT, WPARAM, LPARAM);
	LRESULT CALLBACK WindowProc(HWND, UINT, WPARAM, LPARAM);

	void DrawAxes(const wta::Rectangle_t&);
	void DrawGraph(const wta::Rectangle_t&, LONG);
	void DrawPeano(const wta::iPolygon_t&);
	wta::iPolygon_t GeneratePeano(const wta::iPoint_t&);

	extern HINSTANCE hInstance;
	extern WCHAR szWindowClass[];
	extern WCHAR szWindowTitle[];
}
