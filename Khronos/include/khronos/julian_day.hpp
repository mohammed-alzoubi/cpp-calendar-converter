#pragma once
/*	julian_day.hpp

	Khronos library Julian Day class declaration.

=============================================================
Revision History
-------------------------------------------------------------

Version 2021.09.25
	Repaced relational operators with <=>

Version 2016.09.30
	Added: Phase List

Version 2015.09.21
	Initial Release


=============================================================

Copyright Garth Santor/Trinh Han

The copyright to the computer program(s) herein
is the property of Garth Santor/Trinh Han, Canada.
The program(s) may be used and/or copied only with
the written permission of Garth Santor/Trinh Han
or in accordance with the terms and conditions
stipulated in the agreement/contract under which
the program(s) have been supplied.
=============================================================*/

#include <cmath>
#include <string>
#include <ostream>
#include <compare>

#include <khronos/def.hpp>
#include <khronos/timeofday.hpp>
#include <khronos/utility.hpp>



namespace khronos {
	// TYPES
	// --------------------------------------------------------------------------------------

	using jd_t = long double;		// with the fractions of a day.
	using jdn_t = long long;		// without the fraction of a day.
	inline jdn_t jd_to_jdn(jd_t jd) { return static_cast<jdn_t>(std::floor(jd + 0.5L)); }
	struct days { double value; explicit constexpr days(double v) : value(v) {} };
	struct weeks { double value; explicit constexpr weeks(double v) : value(v) {} };
	struct years { double value; explicit constexpr years(double v) : value(v) {} };
	struct months { int value; explicit constexpr months(int v) : value(v) {} };

	class Jd {
		jd_t value_;
	public:
		Jd() : Jd(WTIMEOFDAY) {}
		explicit Jd(now_t now);
		Jd(jd_t value) : value_(value) {}
		jd_t jd() const { return value_; }
		operator jd_t() const { return value_; }
		auto operator<=>(Jd const&) const = default;
		bool operator==(Jd const&) const = default;
		std::string to_string() const;
	};
	inline jd_t operator-(Jd const& a, Jd const& b) { return a.jd() - b.jd(); }
	inline bool operator==(jd_t value, Jd const& jd) { return value == jd.jd(); }
	inline bool operator==(Jd const& jd, jd_t value) { return jd.jd() == value; }
	inline bool operator==(double value, Jd const& jd) { return static_cast<jd_t>(value) == jd.jd(); }
	inline bool operator==(Jd const& jd, double value) { return jd.jd() == static_cast<jd_t>(value); }
	inline Jd operator+(Jd j, days d) { return Jd(j.jd() + d.value); }
	inline Jd operator-(Jd j, days d) { return Jd(j.jd() - d.value); }
	inline Jd operator+(Jd j, weeks w) { return j + days(w.value * 7); }
	inline Jd operator-(Jd j, weeks w) { return j - days(w.value * 7); }
	inline Jd operator+(Jd j, years y) { return Jd(j.jd() + y.value * EARTH_ORBITAL_PERIOD_DAYS); }
	inline Jd operator-(Jd j, years y) { return Jd(j.jd() - y.value * EARTH_ORBITAL_PERIOD_DAYS); }
	inline std::ostream& operator<<(std::ostream& out, Jd const& j) { return out << j.to_string(); }



} // end-of-namespace khronos
