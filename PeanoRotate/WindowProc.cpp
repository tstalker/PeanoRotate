#include "Main.hpp"

constexpr auto TIMER_ID(1);
constexpr auto CIRCLE_ANGLE(360l);
constexpr auto LIM_ANGLE(CIRCLE_ANGLE);

LRESULT glob::WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret{};
	static LONG angle{};
	static auto again(true);

	switch(message)
	{
	case WM_COMMAND:
		ret = MenuProc(hwnd, message, wParam, lParam);
		break;

	case WM_CREATE:
		SetTimer(hwnd, TIMER_ID, 100, nullptr);
		break;

	case WM_DESTROY:
		KillTimer(hwnd, TIMER_ID);
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		const wta::Paint_t pnt(hwnd);
		auto hdc(pnt.getHDC());

		SetGraphicsMode(hdc, GM_ADVANCED);
		SetBkMode(hdc, TRANSPARENT);
		auto pen(GetStockObject(DC_PEN));
		SelectObject(hdc, pen);

		while(std::abs(angle) >= CIRCLE_ANGLE)
		{
			if(angle > 0)
			{
				again = false;
				angle -= CIRCLE_ANGLE;
			}
			else
			{
				again = false;
				angle += CIRCLE_ANGLE;
			}
		}

		const wta::Rectangle_t rect(pnt);
		DrawGraph(rect, angle);
		break;
	}

	case WM_SIZE:
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	case WM_TIMER:
		if(wParam == TIMER_ID && angle < LIM_ANGLE && again)
		{
			angle++;
			PostMessageW(hwnd, WM_SIZE, wParam, lParam);
		}
		break;

	default:
		ret = DefWindowProcW(hwnd, message, wParam, lParam);
	}

	return ret;
}
