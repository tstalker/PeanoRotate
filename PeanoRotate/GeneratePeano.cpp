#include "Main.hpp"

constexpr auto line_length(100l);

auto glob::GeneratePeano(const wta::iPoint_t& start)
-> wta::iPolygon_t
{
	wta::iPolygon_t vp{start};
	auto next(start);

	next.addy(2 * line_length);
	vp.push_back(next);
	next.addx(line_length);
	vp.push_back(next);
	next.suby(2 * line_length);
	vp.push_back(next);
	next.addx(line_length);
	vp.push_back(next);
	next.addy(2 * line_length);
	vp.push_back(next);
	return vp;
}
