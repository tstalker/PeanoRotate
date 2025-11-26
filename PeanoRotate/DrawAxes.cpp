#include "Main.hpp"
#include "wtaFont.hpp"
#include "wtaLine.hpp"

#include <cctype>

constexpr auto Arrow(10);
constexpr auto Divider(50);
constexpr auto lenMark(3);
constexpr auto Offset(10);

static void DrawXAxis(const wta::Line_t&, const wta::Font_t&);
static void DrawYAxis(const wta::Line_t&, const wta::Font_t&);
static void DrawXAxisArrow(const wta::iPoint_t&, const wta::Font_t&);
static void DrawYAxisArrow(const wta::iPoint_t&, const wta::Font_t&);
static void PrintAxisTitle(const std::wstring&, const wta::iPoint_t&, const wta::Font_t&);
static void DrawXAxisMark(const wta::Line_t&, const wta::Font_t&);
static void DrawYAxisMark(const wta::Line_t&, const wta::Font_t&);
static void DrawXAxisMark1(const wta::iPoint_t&, LONG, const wta::Font_t&);
static void DrawYAxisMark1(const wta::iPoint_t&, LONG, const wta::Font_t&);
static std::wstring stoupper(const std::wstring&);

void glob::DrawAxes(const wta::Rectangle_t& rect)
{
	auto hdc(rect.getHDC());
	SetDCPenColor(hdc, wta::WHITE);
	const wta::Font_t fnt(hdc, wta::WHITE);

	const auto center(rect.getCenter());
	auto startXAxis(center);
	startXAxis.setx(rect.getLeftTop().getx());
	auto finishXAxis(center);
	finishXAxis.setx(rect.getRightBottom().getx());
	const wta::Line_t xAxis(startXAxis, finishXAxis);
	DrawXAxis(xAxis, fnt);

	auto startYAxis(center);
	startYAxis.sety(rect.getLeftTop().gety());
	auto finishYAxis(center);
	finishYAxis.sety(rect.getRightBottom().gety());
	const wta::Line_t yAxis(startYAxis, finishYAxis);
	DrawYAxis(yAxis, fnt);
}

void DrawXAxis(const wta::Line_t& axis, const wta::Font_t& fnt)
{
	axis.draw();
	DrawXAxisMark(axis, fnt);
	DrawXAxisArrow(axis.getFinish(), fnt);
}

void DrawYAxis(const wta::Line_t& axis, const wta::Font_t& fnt)
{
	axis.draw();
	DrawYAxisMark(axis, fnt);
	DrawYAxisArrow(axis.getStart(), fnt);
}

void DrawXAxisArrow(const wta::iPoint_t& start, const wta::Font_t& fnt)
{
	const auto pleft(start - Arrow);
	auto pright(pleft);
	pright.addy(2 * Arrow);
	const wta::Line_t left(start, pleft);
	const wta::Line_t right(start, pright);
	left.draw();
	right.draw();

	using namespace std::string_literals;
	PrintAxisTitle(L"x"s, start, fnt);
}

void DrawYAxisArrow(const wta::iPoint_t& start, const wta::Font_t& fnt)
{
	const auto pright(start + Arrow);
	auto pleft(pright);
	pleft.subx(2 * Arrow);
	const wta::Line_t left(start, pleft);
	const wta::Line_t right(start, pright);
	left.draw();
	right.draw();

	using namespace std::string_literals;
	PrintAxisTitle(L"y"s, start, fnt);
}

void PrintAxisTitle(const std::wstring& src, const wta::iPoint_t& start, const wta::Font_t& fnt)
{
	const auto title(stoupper(src));
	auto pt(start);
	pt.subx(2 * Offset);
	pt.addy(Offset);
	fnt.print(pt, title);
}

void DrawXAxisMark(const wta::Line_t& axis, const wta::Font_t& fnt)
{
	LONG n{};
	const auto sn(std::to_wstring(n));
	const auto center(axis.centerx());
	auto pt(center + 3);
	pt.addx(3);
	fnt.print(pt, sn);

	for(auto current(center); current.getx() < axis.getFinish().getx() - Divider - 2;)
	{
		n++;
		current.addx(Divider);
		DrawXAxisMark1(current, n, fnt);
	}

	n = 0;

	for(auto current(center); current.getx() > axis.getStart().getx();)
	{
		n--;
		current.subx(Divider);
		DrawXAxisMark1(current, n, fnt);
	}
}

void DrawYAxisMark(const wta::Line_t& axis, const wta::Font_t& fnt)
{
	LONG n{};
	const auto center(axis.centery());

	for(auto current(center); current.gety() < axis.getFinish().gety();)
	{
		n--;
		current.addy(Divider);
		DrawYAxisMark1(current, n, fnt);
	}

	n = 0;

	for(auto current(center); current.gety() > axis.getStart().gety();)
	{
		n++;
		current.suby(Divider);
		DrawYAxisMark1(current, n, fnt);
	}
}

void DrawXAxisMark1(const wta::iPoint_t& pt, LONG n, const wta::Font_t& fnt)
{
	auto start(pt);
	start.addy(lenMark);

	auto finish(pt);
	finish.suby(lenMark + 1);

	const wta::Line_t mark(start, finish);
	mark.draw();

	const auto sn(std::to_wstring(n));
	auto po(pt);
	po.subx(static_cast<LONG>(sn.size()) + 4);
	po.addy(3);
	fnt.print(po, sn);
}

void DrawYAxisMark1(const wta::iPoint_t& pt, LONG n, const wta::Font_t& fnt)
{
	auto start(pt);
	start.addx(lenMark);

	auto finish(pt);
	finish.subx(lenMark + 1);

	const wta::Line_t mark(start, finish);
	mark.draw();

	const auto sn(std::to_wstring(n));
	auto po(pt);
	po.addx(6);
	po.suby(9);
	fnt.print(po, sn);
}

auto stoupper(const std::wstring& src)
-> std::wstring
{
	auto tgt(src);

	for(auto& c : tgt)
	{
		c = std::toupper(c);
	}

	return tgt;
}
