/**	@file Hebrew_to_jd.cpp
	@author Garth Santor
	@date 2012-09-14

	Hebrew calendar conversion implementations.
	*/

#include <khronos/hebrew_calendar.hpp>
#include <khronos/timeofday.hpp>
namespace khronos
{
jd_t hebrew_to_jd(year_t y, month_t m, day_t d)
{
	jd_t jd = hebrew_new_year(y) + d - 1;
	if (m < 7)
	{
		for (month_t i = 7; i <= hebrew_months_in_year(y); ++i)
			jd += hebrew_days_in_month(y, i);
		for (month_t i = 1; i < m; ++i)
			jd += hebrew_days_in_month(y, i);
	}
	else
		for (month_t i = 7; i < m; ++i)
			jd += hebrew_days_in_month(y, i);
	return jd;
}
jd_t hebrew_to_jd(year_t y, month_t m, day_t d, hour_t h, minute_t mi, second_t s)
{
	return hebrew_to_jd(y, m, d) + tod(h, mi, s);
}
} // namespace khronos
