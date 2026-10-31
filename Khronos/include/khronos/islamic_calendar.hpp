#pragma once

/**	@file khronos/Islamic_calendar.hpp
	@author Garth Santor
	@date 2013-09-19

	Islamic calendar class and functions.
	*/

#include <algorithm>
#include <cmath>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>

namespace khronos
{
enum islamic_month_codes
{
	Muharram = 1,
	Safar,
	RabialAwwal,
	RabiathThani,
	JumadaI,
	JumadatTania,
	Rajab,
	Shaban,
	Ramadan,
	Shawwal,
	DhulQadah,
	DhulHijja
};
constexpr jd_t ISLAMIC_EPOCH = 1'948'439.5L;
inline bool is_islamic_leapyear(year_t year)
{
	return (11 * year + 14) % 30 < 11;
}
inline char const *islamic_month_name(month_t m)
{
	constexpr char const *names[] = {"",
									 "Muharram",
									 "Safar",
									 "Rabi'al-Awwal",
									 "Rabi'ath-Thani",
									 "Jumada I-Ula",
									 "Jumada t-Tania",
									 "Rajab",
									 "Sha'ban",
									 "Ramadan",
									 "Shawwal",
									 "Dhu I-Qa'da",
									 "Dhu I-Hijja"};
	return names[m];
}
jd_t islamic_to_jd(year_t, month_t, day_t);
jd_t islamic_to_jd(year_t, month_t, day_t, hour_t, minute_t, second_t);
void jd_to_islamic(jd_t, year_t &, month_t &, day_t &);
void jd_to_islamic(jd_t, year_t &, month_t &, day_t &, hour_t &, minute_t &, second_t &);
inline day_t islamic_days_in_month(month_t m, bool leap)
{
	return m == 12 ? (leap ? 30 : 29) : (m % 2 ? 30 : 29);
}
class Islamic
{
	Jd jd_;

  public:
	Islamic() : Islamic(WTIMEOFDAY)
	{
	}
	explicit Islamic(now_t n) : jd_(Jd(n))
	{
	}
	Islamic(jd_t j) : jd_(j)
	{
	}
	Islamic(Jd j) : jd_(j)
	{
	}
	Islamic(year_t y, month_t m, day_t d) : jd_(islamic_to_jd(y, m, d))
	{
	}
	Islamic(year_t y, month_t m, day_t d, hour_t h, minute_t mi, second_t s)
		: jd_(islamic_to_jd(y, m, d, h, mi, s))
	{
	}
	Islamic &operator=(Jd j)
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
	auto operator<=>(Islamic const &) const = default;
	bool operator==(Islamic const &) const = default;
	std::string to_string() const;
};
inline Islamic operator+(Islamic i, days d)
{
	return Islamic(static_cast<Jd>(i) + d);
}
inline Islamic operator-(Islamic i, days d)
{
	return Islamic(static_cast<Jd>(i) - d);
}
inline Islamic operator+(Islamic i, weeks w)
{
	return Islamic(static_cast<Jd>(i) + w);
}
inline Islamic operator-(Islamic i, weeks w)
{
	return Islamic(static_cast<Jd>(i) - w);
}
Islamic operator+(Islamic const &, months);
Islamic operator-(Islamic const &, months);
Islamic operator+(Islamic const &, years);
Islamic operator-(Islamic const &, years);
inline std::ostream &operator<<(std::ostream &o, Islamic const &i)
{
	return o << i.to_string();
}
} // namespace khronos
