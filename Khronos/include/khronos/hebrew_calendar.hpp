#pragma once

/**	@file khronos/hebrew_calendar.hpp
	@author Garth Santor
	@date 2013-09-26

	Hebrew calendar class.
	*/

#include <cmath>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <ostream>
#include <string>

namespace khronos
{
enum hebrew_month_codes
{
	Nisan = 1,
	Iyyar,
	Sivan,
	Tammuz,
	Av,
	Elul,
	Tishri,
	Heshvan,
	Kislev,
	Teveth,
	Shevat,
	Adar,
	Veadar
};
inline char const *hebrew_month_name(month_t month)
{
	constexpr char const *names[] = {"",	   "Nisan",	 "Iyyar",  "Sivan",	  "Tammuz",
									 "Av",	   "Elul",	 "Tishri", "Heshvan", "Kislev",
									 "Teveth", "Shevat", "Adar",   "Veadar"};
	return names[month];
}
// Course test data uses the Julian-day epoch aligned to civil midnight.
constexpr jd_t HEBREW_EPOCH = 347'997.5L;
inline bool is_hebrew_leapyear(year_t year)
{
	auto r = (7 * year + 1) % 19;
	if (r < 0)
		r += 19;
	return r < 7;
}
inline month_t hebrew_months_in_year(year_t year)
{
	return is_hebrew_leapyear(year) ? 13 : 12;
}
inline long long hebrew_floor_div(long long value, long long divisor)
{
	long long quotient = value / divisor;
	return (value < 0 && value % divisor != 0) ? quotient - 1 : quotient;
}
inline long long hebrew_delay_1(year_t year)
{
	long long months = hebrew_floor_div(235LL * year - 234, 19);
	// One lunar month is 29 days, 12 hours, and 793 parts: 13,753 parts.
	long long parts = 12084LL + 13753LL * months;
	long long day = 29LL * months + hebrew_floor_div(parts, 25920);
	long long weekday = (3 * (day + 1)) % 7;
	if (weekday < 0)
		weekday += 7;
	if (weekday < 3)
		++day;
	return day;
}
inline long long hebrew_delay_2(year_t year)
{
	auto last = hebrew_delay_1(year - 1), present = hebrew_delay_1(year),
		 next = hebrew_delay_1(year + 1);
	return next - present == 356 ? 2 : present - last == 382 ? 1 : 0;
}
inline jd_t hebrew_new_year(year_t year)
{
	return HEBREW_EPOCH + hebrew_delay_1(year) + hebrew_delay_2(year);
}
inline day_t hebrew_days_in_year(year_t year)
{
	return static_cast<day_t>(hebrew_new_year(year + 1) - hebrew_new_year(year));
}
inline day_t hebrew_days_in_month(year_t year, month_t month)
{
	if (month == Heshvan)
		return hebrew_days_in_year(year) % 10 == 5 ? 30 : 29;
	if (month == Kislev)
		return hebrew_days_in_year(year) % 10 == 3 ? 29 : 30;
	if (month == Adar && !is_hebrew_leapyear(year))
		return 29;
	if (month == Veadar)
		return 29;
	return month == Nisan || month == Sivan || month == Av || month == Tishri || month == Shevat ||
				   month == Adar
			   ? 30
			   : 29;
}
jd_t hebrew_to_jd(year_t, month_t, day_t);
jd_t hebrew_to_jd(year_t, month_t, day_t, hour_t, minute_t, second_t);
void jd_to_hebrew(jd_t, year_t &, month_t &, day_t &);
void jd_to_hebrew(jd_t, year_t &, month_t &, day_t &, hour_t &, minute_t &, second_t &);

class Hebrew
{
	Jd jd_;

  public:
	Hebrew() : Hebrew(WTIMEOFDAY)
	{
	}
	explicit Hebrew(now_t now) : jd_(Jd(now))
	{
	}
	Hebrew(jd_t jd) : jd_(jd)
	{
	}
	Hebrew(Jd jd) : jd_(jd)
	{
	}
	Hebrew(year_t year, month_t month, day_t day) : jd_(hebrew_to_jd(year, month, day))
	{
	}
	Hebrew(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second)
		: jd_(hebrew_to_jd(year, month, day, hour, minute, second) - (hour >= 12 ? 1.0L : 0.0L))
	{
	}
	Hebrew &operator=(Jd jd)
	{
		jd_ = jd;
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
	auto operator<=>(Hebrew const &) const = default;
	bool operator==(Hebrew const &) const = default;
	std::string to_string() const;
};

inline Hebrew operator+(Hebrew value, days count)
{
	return Hebrew(static_cast<Jd>(value) + count);
}
inline Hebrew operator-(Hebrew value, days count)
{
	return Hebrew(static_cast<Jd>(value) - count);
}
inline Hebrew operator+(Hebrew value, weeks count)
{
	return Hebrew(static_cast<Jd>(value) + count);
}
inline Hebrew operator-(Hebrew value, weeks count)
{
	return Hebrew(static_cast<Jd>(value) - count);
}
inline std::ostream &operator<<(std::ostream &output, Hebrew const &value)
{
	return output << value.to_string();
}
} // namespace khronos
