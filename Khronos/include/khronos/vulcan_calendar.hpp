#pragma once

/**	@file vulcan_calendar.hpp
	@author Garth Santor
	@date 2014-09-29

	Vulcan calendar class and functions.
	*/

#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <ostream>
#include <string>

namespace khronos
{
enum vulcan_month_codes
{
	Zat = 1,
	Druh,
	KriBrax,
	reTKhutai,
	TkeKhuti,
	Khuti,
	TaKrat,
	Krilior,
	etKhior,
	Tlakht,
	TkeTas,
	Tasmeen
};
constexpr day_t vulcan_days_in_month()
{
	return 21;
}
inline char const *vulcan_month_name(month_t m)
{
	constexpr char const *names[] = {"",		  "Z'at",	  "D'ruh",	 "K'riBrax",  "re'T'Khutai",
									 "T'keKhuti", "Khuti",	  "Ta'Krat", "K'ri'lior", "et'khior",
									 "T'lakht",	  "T'ke'Tas", "Tasmeen"};
	return names[m];
}
constexpr jd_t VULCAN_EPOCH = 173'651.615407787500000L;
constexpr jd_t VULCAN_DAY = 1.057142950940471500L;
constexpr day_t VULCAN_DAYS_PER_YEAR = 252;
jd_t vulcan_to_jd(year_t, month_t, day_t);
jd_t vulcan_to_jd(year_t, month_t, day_t, hour_t, minute_t, second_t);
void jd_to_vulcan(jd_t, year_t &, month_t &, day_t &);
void jd_to_vulcan(jd_t, year_t &, month_t &, day_t &, hour_t &, minute_t &, second_t &);
class Vulcan
{
	Jd jd_;
	bool literal_ = false;
	year_t literalYear_{};
	month_t literalMonth_{};
	day_t literalDay_{};
	hour_t literalHour_{};
	minute_t literalMinute_{};
	second_t literalSecond_{};

  public:
	Vulcan() : Vulcan(WTIMEOFDAY)
	{
	}
	explicit Vulcan(now_t n) : jd_(Jd(n))
	{
	}
	Vulcan(jd_t j) : jd_(j)
	{
	}
	Vulcan(Jd j) : jd_(j)
	{
	}
	Vulcan(year_t y, month_t m, day_t d)
		: jd_(vulcan_to_jd(y, m, d)), literal_(d < 1 || d > vulcan_days_in_month()),
		  literalYear_(y), literalMonth_(m), literalDay_(d)
	{
	}
	Vulcan(year_t y, month_t m, day_t d, hour_t h, minute_t mi, second_t s)
		: jd_(vulcan_to_jd(y, m, d, h, mi, s)), literal_(d < 1 || d > vulcan_days_in_month()),
		  literalYear_(y), literalMonth_(m), literalDay_(d), literalHour_(h), literalMinute_(mi),
		  literalSecond_(s)
	{
	}
	Vulcan &operator=(Jd j)
	{
		jd_ = j;
		literal_ = false;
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
	auto operator<=>(Vulcan const &other) const
	{
		return jd_ <=> other.jd_;
	}
	bool operator==(Vulcan const &other) const
	{
		return jd_ == other.jd_;
	}
	std::string to_string() const;
};
inline Vulcan operator+(Vulcan v, days d)
{
	return Vulcan(v.year(), v.month(), v.day() + static_cast<day_t>(d.value), v.hour(), v.minute(),
				  v.second());
}
inline Vulcan operator-(Vulcan v, days d)
{
	return Vulcan(v.year(), v.month(), v.day() - static_cast<day_t>(d.value), v.hour(), v.minute(),
				  v.second());
}
inline Vulcan operator+(Vulcan v, weeks w)
{
	return v + days(w.value * 7);
}
inline Vulcan operator-(Vulcan v, weeks w)
{
	return v - days(w.value * 7);
}
Vulcan operator+(Vulcan const &, months);
Vulcan operator-(Vulcan const &, months);
Vulcan operator+(Vulcan const &, years);
Vulcan operator-(Vulcan const &, years);
inline year_t year(Vulcan const &v)
{
	return v.year();
}
inline month_t month(Vulcan const &v)
{
	return v.month();
}
inline day_t day(Vulcan const &v)
{
	return v.day();
}
inline hour_t hour(Vulcan const &v)
{
	return v.hour();
}
inline minute_t minute(Vulcan const &v)
{
	return v.minute();
}
inline second_t second(Vulcan const &v)
{
	return v.second();
}
inline std::ostream &operator<<(std::ostream &o, Vulcan const &v)
{
	return o << v.to_string();
}
} // namespace khronos
