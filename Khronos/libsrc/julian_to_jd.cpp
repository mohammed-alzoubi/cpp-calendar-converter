/**	@file Julian_to_jd.cpp
	@author Garth Santor
	@date 2012-09-14

	Date and time library Julian conversion implementations.
	*/

#include <khronos/julian_calendar.hpp>
#include <khronos/timeofday.hpp>
namespace khronos
{
jd_t julian_to_jd(year_t y, month_t m, day_t d)
{
	auto a = (14 - m) / 12;
	auto yy = y + 4800 - a;
	auto mm = m + 12 * a - 3;
	return d + (153 * mm + 2) / 5 + 365 * yy + yy / 4 - 32083 - 0.5L;
}
jd_t julian_to_jd(year_t y, month_t m, day_t d, hour_t h, minute_t mi, second_t s)
{
	return julian_to_jd(y, m, d) + tod(h, mi, s);
}
} // namespace khronos
