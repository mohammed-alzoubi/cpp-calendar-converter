#pragma once

/*
khronos.hpp
(c) Garth Santor
Created: 2015-09-19
Last Updated: 2015-09-20

Khronos library header.
*/


#include <khronos/def.hpp>
#include <khronos/julian_day.hpp>
#include <khronos/timeofday.hpp>
#include <khronos/gregorian_calendar.hpp>
#include <khronos/julian_calendar.hpp>
#include <khronos/islamic_calendar.hpp>
#include <khronos/hebrew_calendar.hpp>
#include <khronos/vulcan_calendar.hpp>

namespace khronos {
	inline bool operator==(Gregorian const& gregorian, Julian const& julian) { return static_cast<Jd>(gregorian) == static_cast<Jd>(julian); }
	inline bool operator==(Julian const& julian, Gregorian const& gregorian) { return gregorian == julian; }
	inline bool operator==(Gregorian const& gregorian, Jd const& jd) { return static_cast<Jd>(gregorian) == jd; }
	inline bool operator==(Jd const& jd, Gregorian const& gregorian) { return gregorian == jd; }
	inline bool operator==(Julian const& julian, Jd const& jd) { return static_cast<Jd>(julian) == jd; }
	inline bool operator==(Jd const& jd, Julian const& julian) { return julian == jd; }
	inline bool operator==(Islamic const& islamic, Hebrew const& hebrew) { return static_cast<Jd>(islamic) == static_cast<Jd>(hebrew); }
	inline bool operator==(Hebrew const& hebrew, Islamic const& islamic) { return islamic == hebrew; }
	inline jd_t operator-(Jd const& jd, Gregorian const& gregorian) { return jd - static_cast<Jd>(gregorian); }
	inline jd_t operator-(Gregorian const& gregorian, Jd const& jd) { return static_cast<Jd>(gregorian) - jd; }
	inline jd_t operator-(Julian const& julian, Gregorian const& gregorian) { return static_cast<Jd>(julian) - static_cast<Jd>(gregorian); }
	inline jd_t operator-(Gregorian const& gregorian, Julian const& julian) { return static_cast<Jd>(gregorian) - static_cast<Jd>(julian); }
	inline bool operator<(Gregorian const& gregorian, Jd const& jd) { return static_cast<Jd>(gregorian) < jd; }
	inline bool operator<(Jd const& jd, Gregorian const& gregorian) { return jd < static_cast<Jd>(gregorian); }
	inline bool operator<=(Gregorian const& gregorian, Julian const& julian) { return static_cast<Jd>(gregorian) <= static_cast<Jd>(julian); }
	inline bool operator>=(Jd const& jd, Gregorian const& gregorian) { return jd >= static_cast<Jd>(gregorian); }
	inline bool operator>(Jd const& jd, Gregorian const& gregorian) { return jd > static_cast<Jd>(gregorian); }
	inline bool operator!=(Jd const& jd, Gregorian const& gregorian) { return !(jd == gregorian); }
}
