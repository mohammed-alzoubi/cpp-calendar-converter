/**	@file vulcan.cpp
	@author Garth Santor
	@date 2014-09-29

	Vulcan calendar class implementation.
	*/

#include <cmath>
#include <iomanip>
#include <khronos/timeofday.hpp>
#include <khronos/vulcan_calendar.hpp>
#include <sstream>
namespace khronos
{
namespace
{
long long serial(year_t y, month_t m, day_t d)
{
	return (y - 1) * VULCAN_DAYS_PER_YEAR + (m - 1) * 21 + d - 1;
}
void split(jd_t j, year_t &y, month_t &m, day_t &d, hour_t &h, minute_t &mi, second_t &s)
{
	jd_to_vulcan(j, y, m, d, h, mi, s);
}
} // namespace
jd_t vulcan_to_jd(year_t y, month_t m, day_t d)
{
	return VULCAN_EPOCH + serial(y, m, d) * VULCAN_DAY;
}
jd_t vulcan_to_jd(year_t y, month_t m, day_t d, hour_t h, minute_t mi, second_t s)
{
	return vulcan_to_jd(y, m, d) + tod(h, mi, s) * VULCAN_DAY;
}
void jd_to_vulcan(jd_t j, year_t &y, month_t &m, day_t &d)
{
	auto n = (long long)std::floor((j - VULCAN_EPOCH) / VULCAN_DAY + 1e-12L);
	y = (year_t)std::floor((long double)n / VULCAN_DAYS_PER_YEAR) + 1;
	auto r = n - (y - 1) * VULCAN_DAYS_PER_YEAR;
	if (r < 0)
	{
		--y;
		r += VULCAN_DAYS_PER_YEAR;
	}
	m = (month_t)(r / 21 + 1);
	d = (day_t)(r % 21 + 1);
}
void jd_to_vulcan(jd_t j, year_t &y, month_t &m, day_t &d, hour_t &h, minute_t &mi, second_t &s)
{
	jd_to_vulcan(j, y, m, d);
	auto total = (j - vulcan_to_jd(y, m, d)) / VULCAN_DAY * SECONDS_PER_DAY;
	h = (hour_t)(total / 3600);
	total -= h * 3600;
	mi = (minute_t)(total / 60);
	s = total - mi * 60;
}
year_t Vulcan::year() const
{
	if (literal_)
		return literalYear_;
	year_t y;
	month_t m;
	day_t d;
	jd_to_vulcan(jd_.jd(), y, m, d);
	return y;
}
month_t Vulcan::month() const
{
	if (literal_)
		return literalMonth_;
	year_t y;
	month_t m;
	day_t d;
	jd_to_vulcan(jd_.jd(), y, m, d);
	return m;
}
day_t Vulcan::day() const
{
	if (literal_)
		return literalDay_;
	year_t y;
	month_t m;
	day_t d;
	jd_to_vulcan(jd_.jd(), y, m, d);
	return d;
}
hour_t Vulcan::hour() const
{
	if (literal_)
		return literalHour_;
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	split(jd_.jd(), y, m, d, h, mi, s);
	return h;
}
minute_t Vulcan::minute() const
{
	if (literal_)
		return literalMinute_;
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	split(jd_.jd(), y, m, d, h, mi, s);
	return mi;
}
second_t Vulcan::second() const
{
	if (literal_)
		return literalSecond_;
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	split(jd_.jd(), y, m, d, h, mi, s);
	return std::round(s);
}
Vulcan operator+(Vulcan const &v, months x)
{
	int m = v.month() + x.value;
	auto y = v.year() + (m - 1) / 12;
	m = (m - 1) % 12 + 1;
	if (m <= 0)
	{
		m += 12;
		--y;
	}
	return Vulcan(y, m, v.day(), v.hour(), v.minute(), v.second());
}
Vulcan operator-(Vulcan const &v, months x)
{
	return v + months(-x.value);
}
Vulcan operator+(Vulcan const &v, years x)
{
	return Vulcan(v.year() + (year_t)x.value, v.month(), v.day(), v.hour(), v.minute(), v.second());
}
Vulcan operator-(Vulcan const &v, years x)
{
	return v + years(-x.value);
}
std::string Vulcan::to_string() const
{
	std::ostringstream o;
	o << vulcan_month_name(month()) << " " << day() << ", " << year() << " " << hour() << ":"
	  << std::setw(2) << std::setfill('0') << minute() << ":" << std::setw(2) << second();
	return o.str();
}
} // namespace khronos
