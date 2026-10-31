/**	@file gregorian.cpp
	@author Garth Santor
	@date 2013-09-19

	Gregorian calendar class implementation.
	*/

#include <ctime>
#include <iomanip>
#include <khronos/gregorian_calendar.hpp>
#include <sstream>

namespace khronos
{
Gregorian::Gregorian() : Gregorian(WTIMEOFDAY)
{
}
Gregorian::Gregorian(now_t now) : jd_(Jd(now))
{
}
year_t Gregorian::year() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_gregorian(jd_.jd(), y, m, d);
	return y;
}
month_t Gregorian::month() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_gregorian(jd_.jd(), y, m, d);
	return m;
}
day_t Gregorian::day() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_gregorian(jd_.jd(), y, m, d);
	return d;
}
hour_t Gregorian::hour() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	jd_to_gregorian(jd_.jd(), y, m, d, h, mi, s);
	return h;
}
minute_t Gregorian::minute() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	jd_to_gregorian(jd_.jd(), y, m, d, h, mi, s);
	return mi;
}
second_t Gregorian::second() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	jd_to_gregorian(jd_.jd(), y, m, d, h, mi, s);
	return std::round(s);
}
Gregorian operator+(Gregorian const &g, months delta)
{
	year_t y = g.year();
	int m = g.month() + delta.value;
	y += (m - 1) / 12;
	m = (m - 1) % 12 + 1;
	if (m <= 0)
	{
		m += 12;
		--y;
	}
	day_t d = std::min(g.day(), gregorian_days_in_month(m, is_gregorian_leapyear(y)));
	return Gregorian(y, m, d, g.hour(), g.minute(), g.second());
}
Gregorian operator-(Gregorian const &g, months d)
{
	return g + months(-d.value);
}
Gregorian operator+(Gregorian const &g, years delta)
{
	auto y = g.year() + static_cast<year_t>(delta.value);
	auto d = std::min(g.day(), gregorian_days_in_month(g.month(), is_gregorian_leapyear(y)));
	return Gregorian(y, g.month(), d, g.hour(), g.minute(), g.second());
}
Gregorian operator-(Gregorian const &g, years d)
{
	return g + years(-d.value);
}
std::string Gregorian::to_string() const
{
	int h = hour() % 12;
	if (!h)
		h = 12;
	std::ostringstream out;
	out << civil::day_name(day_of_week(*this)) << ", " << gregorian_month_name(month()) << " "
		<< day() << " "
		<< (year() > 0 ? std::to_string(year()) + " CE" : std::to_string(1 - year()) + " BCE")
		<< ", " << h << ":" << std::setw(2) << std::setfill('0') << minute() << ":" << std::setw(2)
		<< second() << " " << (hour() < 12 ? "am" : "pm");
	return out.str();
}
} // namespace khronos
