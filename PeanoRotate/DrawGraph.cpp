#include "Main.hpp"

void glob::DrawGraph(const wta::Rectangle_t& rect, LONG angle)
{
	auto hdc(rect.getHDC());

	DrawAxes(rect);

	const auto center(rect.getCenter());
	auto vg(GeneratePeano(wta::iPoint_t(hdc)));
	auto vr(wta::rotateg(vg, angle));

	vg = vg + center;
	SetDCPenColor(hdc, wta::GREEN);
	DrawPeano(vg);

	vr = vr + center;
	SetDCPenColor(hdc, wta::LIGHTBLUE);
	DrawPeano(vr);
}
