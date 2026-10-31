#pragma once
/*
khronos\gregorian_calendar.hpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22

Khronos library 'Gregorian calendar' declarations.
*/


#include <khronos/def.hpp>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <string>
#include <algorithm>
#include <cmath>


namespace khronos {
	// LITERALS
	constexpr year_t operator"" _CE(unsigned long long year) { return static_cast<year_t>(year); }


	constexpr year_t operator"" _BCE(unsigned long long year) { return 1 - static_cast<year_t>(year); }



	// VALUES



	constexpr jd_t GREGORIAN_EPOCH = 1'721'425.5L;
	/**	Leap year test for Proleptic Gregorian Calendar.
		@return 'true' if leap year, 'false' if not.
		@param year [in] Astronomical Gregorian year (1 CE = 1, 1 BCE = 0, 2 BCE = -1, etc.)
		*/
	constexpr bool is_gregorian_leapyear(year_t year) { return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0); }


		/** Provide the number of days in the month of the Gregorian Calendar. */
	constexpr day_t gregorian_days_in_month(month_t month, bool isLeapYear) {
		return civil::days_in_month(month, isLeapYear);
	}


	/** Provide the name of the given month in the Gregorian calendar. */
	constexpr char const* gregorian_month_name(month_t month) {
		return civil::month_name_long(month);
	}


	/** Provide the short name of the given month in the Gregorian calendar. */
	constexpr char const* gregorian_short_month_name(month_t month) {
		return civil::month_name_short(month);
	}
	jd_t gregorian_to_jd(year_t year, month_t month, day_t day);
	jd_t gregorian_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);
	void jd_to_gregorian(jd_t jd, year_t& year, month_t& month, day_t& day);
	void jd_to_gregorian(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second);
	class Gregorian {
		Jd jd_;
	public:
		Gregorian(); explicit Gregorian(now_t now);
		Gregorian(jd_t jd) : jd_(jd) {}
		Gregorian(year_t year, month_t month, day_t day) : jd_(gregorian_to_jd(year, month, day)) {}
		Gregorian(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) : jd_(gregorian_to_jd(year, month, day, hour, minute, second)) {}
		Gregorian(Jd jd) : jd_(jd) {}
		Gregorian& operator=(Jd jd) { jd_ = jd; return *this; }
		operator Jd() const { return jd_; }
		year_t year() const; month_t month() const; day_t day() const; hour_t hour() const; minute_t minute() const; second_t second() const;
		auto operator<=>(Gregorian const&) const = default; bool operator==(Gregorian const&) const = default;
		std::string to_string() const;
	};
	inline jd_t operator-(Gregorian const& a, Gregorian const& b) { return static_cast<Jd>(a) - static_cast<Jd>(b); }
	inline Gregorian operator+(Gregorian g, days d) { return Gregorian(static_cast<Jd>(g) + d); }
	inline Gregorian operator-(Gregorian g, days d) { return Gregorian(static_cast<Jd>(g) - d); }
	inline Gregorian operator+(Gregorian g, weeks w) { return Gregorian(static_cast<Jd>(g) + w); }
	inline Gregorian operator-(Gregorian g, weeks w) { return Gregorian(static_cast<Jd>(g) - w); }
	Gregorian operator+(Gregorian const&, months); Gregorian operator-(Gregorian const&, months);
	Gregorian operator+(Gregorian const&, years); Gregorian operator-(Gregorian const&, years);
	inline year_t year(Gregorian const& g) { return g.year(); } inline month_t month(Gregorian const& g) { return g.month(); }
	inline day_t day(Gregorian const& g) { return g.day(); } inline hour_t hour(Gregorian const& g) { return g.hour(); }
	inline minute_t minute(Gregorian const& g) { return g.minute(); } inline second_t second(Gregorian const& g) { return g.second(); }
	inline day_t day_of_week(jd_t jd) { return static_cast<day_t>(utility::mod(std::floor(jd + 1.5) + 6, 7)); }
	inline day_t day_of_week(Gregorian const& date) { return day_of_week(static_cast<Jd>(date).jd()); }
	inline std::ostream& operator<<(std::ostream& out, Gregorian const& g) { return out << g.to_string(); }



	// CLASSES
	// --------------------------------------------------------------------------------------

	/**	Proleptic Gregorian Calendar Date class. */



	// OPERATORS
	// ====================


} // end-of-namespace khronos
