#include <khronos/hebrew_calendar.hpp>
#include <khronos/timeofday.hpp>
namespace khronos
{
void jd_to_hebrew(jd_t j, year_t &y, month_t &m, day_t &d)
{
	j = std::floor(j) + 0.5L;
	y = static_cast<year_t>(std::floor((j - HEBREW_EPOCH) / 365.2468L));
	while (hebrew_new_year(y + 1) <= j)
		++y;
	while (hebrew_new_year(y) > j)
		--y;
	m = 7;
	while (j >= hebrew_to_jd(y, m, hebrew_days_in_month(y, m)) + 1)
	{
		++m;
		if (m > hebrew_months_in_year(y))
			m = 1;
	}
	while (m < 7 && j >= hebrew_to_jd(y, m, hebrew_days_in_month(y, m)) + 1)
		++m;
	d = static_cast<day_t>(j - hebrew_to_jd(y, m, 1) + 1);
}
void jd_to_hebrew(jd_t j, year_t &y, month_t &m, day_t &d, hour_t &h, minute_t &mi, second_t &s)
{
	jd_to_hebrew(std::floor(j - 0.5L) + 0.5L, y, m, d);
	tod_to_hms(j - std::floor(j + 0.5L) + 0.5L, h, mi, s);
	s = std::round(s);
	if (s >= 60)
	{
		s -= 60;
		++mi;
		if (mi >= 60)
		{
			mi = 0;
			++h;
			if (h >= 24)
				h = 0;
		}
	}
}
} // namespace khronos
