/**	@file Julian.cpp
	@author Garth Santor
	@date 2013-09-19

	Julian calendar class implementation.
	*/

#include <iomanip>
#include <khronos/gregorian_calendar.hpp>
#include <khronos/julian_calendar.hpp>
#include <sstream>
namespace khronos
{
Julian::Julian() : Julian(WTIMEOFDAY)
{
}
Julian::Julian(now_t n) : jd_(Jd(n))
{
}
void getj(jd_t j, year_t &y, month_t &m, day_t &d, hour_t &h, minute_t &mi, second_t &s)
{
	jd_to_julian(j, y, m, d, h, mi, s);
}
year_t Julian::year() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_julian(jd_.jd(), y, m, d);
	return y;
}
month_t Julian::month() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_julian(jd_.jd(), y, m, d);
	return m;
}
day_t Julian::day() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_julian(jd_.jd(), y, m, d);
	return d;
}
hour_t Julian::hour() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	getj(jd_.jd(), y, m, d, h, mi, s);
	return h;
}
minute_t Julian::minute() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	getj(jd_.jd(), y, m, d, h, mi, s);
	return mi;
}
second_t Julian::second() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	getj(jd_.jd(), y, m, d, h, mi, s);
	return std::round(s);
}
Julian operator+(Julian const &g, months x)
{
	int m = g.month() + x.value;
	auto y = g.year() + (m - 1) / 12;
	m = (m - 1) % 12 + 1;
	if (m <= 0)
	{
		m += 12;
		--y;
	}
	return Julian(y, m, std::min(g.day(), julian_days_in_month(m, is_julian_leapyear(y))), g.hour(),
				  g.minute(), g.second());
}
Julian operator-(Julian const &g, months x)
{
	return g + months(-x.value);
}
Julian operator+(Julian const &g, years x)
{
	auto y = g.year() + static_cast<year_t>(x.value);
	return Julian(y, g.month(),
				  std::min(g.day(), julian_days_in_month(g.month(), is_julian_leapyear(y))),
				  g.hour(), g.minute(), g.second());
}
Julian operator-(Julian const &g, years x)
{
	return g + years(-x.value);
}
std::string Julian::to_string() const
{
	int h = hour() % 12;
	if (!h)
		h = 12;
	std::ostringstream o;
	o << civil::day_name(day_of_week(jd_.jd())) << ", " << julian_month_name(month()) << " "
	  << day() << " "
	  << (year() > 0 ? std::to_string(year()) + " AD" : std::to_string(1 - year()) + " BC") << ", "
	  << h << ":" << std::setw(2) << std::setfill('0') << minute() << ":" << std::setw(2)
	  << second() << " " << (hour() < 12 ? "am" : "pm");
	return o.str();
}
} // namespace khronos
