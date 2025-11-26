#include "Main.hpp"

void glob::DrawPeano(const wta::iPolygon_t& vp)
{
	auto first(true);

	for(const auto& pt : vp)
	{
		auto hdc(pt.getHDC());

		if(first)
		{
			first = false;
			MoveToEx(hdc, pt.getx(), pt.gety(), nullptr);
		}
		else
		{
			LineTo(hdc, pt.getx(), pt.gety());
		}
	}
}
