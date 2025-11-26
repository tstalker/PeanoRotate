#include "Main.hpp"

INT_PTR glob::About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);

	INT_PTR ret(FALSE);

	switch(message)
	{
	case WM_COMMAND:
		if(const auto lword(LOWORD(wParam));
			lword == IDOK || lword == IDCANCEL)
		{
			ret = TRUE;
			EndDialog(hDlg, lword);
		}
		break;

	case WM_INITDIALOG:
		ret = TRUE;
	}

	return ret;
}
