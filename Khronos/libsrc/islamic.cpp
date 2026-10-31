/**	@file Islamic.cpp
	@author Garth Santor
	@date 2013-09-20

	Islamic calendar class implementation.
	*/

#include <iomanip>
#include <khronos/gregorian_calendar.hpp>
#include <khronos/islamic_calendar.hpp>
#include <sstream>
namespace khronos
{
void vals(jd_t j, year_t &y, month_t &m, day_t &d, hour_t &h, minute_t &mi, second_t &s)
{
	jd_to_islamic(j, y, m, d, h, mi, s);
}
year_t Islamic::year() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_islamic(jd_.jd(), y, m, d);
	return y;
}
month_t Islamic::month() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_islamic(jd_.jd(), y, m, d);
	return m;
}
day_t Islamic::day() const
{
	year_t y;
	month_t m;
	day_t d;
	jd_to_islamic(jd_.jd(), y, m, d);
	return d;
}
hour_t Islamic::hour() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	vals(jd_.jd(), y, m, d, h, mi, s);
	return h;
}
minute_t Islamic::minute() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	vals(jd_.jd(), y, m, d, h, mi, s);
	return mi;
}
second_t Islamic::second() const
{
	year_t y;
	month_t m;
	day_t d;
	hour_t h;
	minute_t mi;
	second_t s;
	vals(jd_.jd(), y, m, d, h, mi, s);
	return std::round(s);
}
Islamic operator+(Islamic const &i, months x)
{
	int m = i.month() + x.value;
	auto y = i.year() + (m - 1) / 12;
	m = (m - 1) % 12 + 1;
	if (m <= 0)
	{
		m += 12;
		--y;
	}
	return Islamic(y, m, std::min(i.day(), islamic_days_in_month(m, is_islamic_leapyear(y))),
				   i.hour(), i.minute(), i.second());
}
Islamic operator-(Islamic const &i, months x)
{
	return i + months(-x.value);
}
Islamic operator+(Islamic const &i, years x)
{
	auto y = i.year() + static_cast<year_t>(x.value);
	return Islamic(y, i.month(),
				   std::min(i.day(), islamic_days_in_month(i.month(), is_islamic_leapyear(y))),
				   i.hour(), i.minute(), i.second());
}
Islamic operator-(Islamic const &i, years x)
{
	return i + years(-x.value);
}
std::string Islamic::to_string() const
{
	constexpr char const *names[] = {"al-ithnayn", "ath-thalatha'", "al-'arb`a'", "al-khamis",
									 "al-jum`a",   "as-sabt",		"al-ahad"};
	int h = hour() % 12;
	if (!h)
		h = 12;
	std::ostringstream o;
	o << names[day_of_week(jd_.jd())] << ", " << islamic_month_name(month()) << " " << day() << " "
	  << year() << ", " << h << ":" << std::setw(2) << std::setfill('0') << minute() << ":"
	  << std::setw(2) << second() << " " << (hour() < 12 ? "am" : "pm");
	return o.str();
}
} // namespace khronos
