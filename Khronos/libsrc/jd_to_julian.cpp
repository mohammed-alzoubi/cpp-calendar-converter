#include <khronos/julian_calendar.hpp>
#include <khronos/timeofday.hpp>
namespace khronos
{
void jd_to_julian(jd_t jd, year_t &y, month_t &m, day_t &d)
{
	auto c = jd_to_jdn(jd) + 32082;
	auto dd = (4 * c + 3) / 1461;
	auto e = c - (1461 * dd) / 4;
	auto mm = (5 * e + 2) / 153;
	d = e - (153 * mm + 2) / 5 + 1;
	m = mm + 3 - 12 * (mm / 10);
	y = dd - 4800 + mm / 10;
}
void jd_to_julian(jd_t j, year_t &y, month_t &m, day_t &d, hour_t &h, minute_t &mi, second_t &s)
{
	jd_to_julian(j, y, m, d);
	tod_to_hms(j - std::floor(j + 0.5L) + 0.5L, h, mi, s);
}
} // namespace khronos
