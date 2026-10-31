/**	@file Islamic_to_jd.cpp
	@author Garth Santor
	@date 2013-09-19

	Islamic calendar conversion implementations.
	*/

#include <khronos/islamic_calendar.hpp>
#include <khronos/timeofday.hpp>
namespace khronos
{
jd_t islamic_to_jd(year_t y, month_t m, day_t d)
{
	return d + std::ceil(29.5L * (m - 1)) + (y - 1) * 354 + std::floor((3 + 11 * y) / 30.0L) +
		   ISLAMIC_EPOCH - 1;
}
jd_t islamic_to_jd(year_t y, month_t m, day_t d, hour_t h, minute_t mi, second_t s)
{
	return islamic_to_jd(y, m, d) + tod(h, mi, s) - (h >= 12 ? 1.0 : 0.0);
}
} // namespace khronos
