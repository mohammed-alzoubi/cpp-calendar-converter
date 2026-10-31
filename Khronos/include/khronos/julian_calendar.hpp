#pragma once

/**	@file khronos/julian_calendar.hpp
	@author Garth Santor
	@date 2013-09-19

	Julian calendar functions and class declaration.
	*/

#include <algorithm>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>

namespace khronos
{
constexpr year_t operator"" _BC(unsigned long long year)
{
	return 1 - static_cast<year_t>(year);
}
constexpr jd_t JULIAN_EPOCH = 1'721'423.5L;
constexpr bool is_julian_leapyear(year_t year)
{
	return year % 4 == 0;
}
constexpr day_t julian_days_in_month(month_t m, bool leap)
{
	return civil::days_in_month(m, leap);
}
constexpr char const *julian_month_name(month_t m)
{
	return civil::month_name_long(m);
}
constexpr char const *julian_short_month_name(month_t m)
{
	return civil::month_name_short(m);
}
jd_t julian_to_jd(year_t, month_t, day_t);
jd_t julian_to_jd(year_t, month_t, day_t, hour_t, minute_t, second_t);
void jd_to_julian(jd_t, year_t &, month_t &, day_t &);
void jd_to_julian(jd_t, year_t &, month_t &, day_t &, hour_t &, minute_t &, second_t &);
class Julian
{
	Jd jd_;

  public:
	Julian();
	explicit Julian(now_t);
	Julian(jd_t j) : jd_(j)
	{
	}
	Julian(year_t y, month_t m, day_t d) : jd_(julian_to_jd(y, m, d))
	{
	}
	Julian(year_t y, month_t m, day_t d, hour_t h, minute_t mi, second_t s)
		: jd_(julian_to_jd(y, m, d, h, mi, s))
	{
	}
	Julian(Jd j) : jd_(j)
	{
	}
	Julian &operator=(Jd j)
	{
		jd_ = j;
		return *this;
	}
	operator Jd() const
	{
		return jd_;
	}
	year_t year() const;
	month_t month() const;
	day_t day() const;
	hour_t hour() const;
	minute_t minute() const;
	second_t second() const;
	auto operator<=>(Julian const &) const = default;
	bool operator==(Julian const &) const = default;
	std::string to_string() const;
};
inline jd_t operator-(Julian const &a, Julian const &b)
{
	return static_cast<Jd>(a) - static_cast<Jd>(b);
}
inline Julian operator+(Julian j, days d)
{
	return Julian(static_cast<Jd>(j) + d);
}
inline Julian operator-(Julian j, days d)
{
	return Julian(static_cast<Jd>(j) - d);
}
inline Julian operator+(Julian j, weeks w)
{
	return Julian(static_cast<Jd>(j) + w);
}
inline Julian operator-(Julian j, weeks w)
{
	return Julian(static_cast<Jd>(j) - w);
}
Julian operator+(Julian const &, months);
Julian operator-(Julian const &, months);
Julian operator+(Julian const &, years);
Julian operator-(Julian const &, years);
inline year_t year(Julian const &j)
{
	return j.year();
}
inline month_t month(Julian const &j)
{
	return j.month();
}
inline day_t day(Julian const &j)
{
	return j.day();
}
inline hour_t hour(Julian const &j)
{
	return j.hour();
}
inline minute_t minute(Julian const &j)
{
	return j.minute();
}
inline second_t second(Julian const &j)
{
	return j.second();
}
inline std::ostream &operator<<(std::ostream &o, Julian const &j)
{
	return o << j.to_string();
}
} // namespace khronos
