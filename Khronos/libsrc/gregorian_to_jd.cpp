/*
khronos\gregorian_to_jdn.cpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22

Khronos library 'gregorian::to_jdn' implementation.
*/

#include <khronos/gregorian_calendar.hpp>
#include <khronos/timeofday.hpp>

namespace khronos {
jd_t gregorian_to_jd(year_t year, month_t month, day_t day) {
	const year_t a = (14 - month) / 12;
	const year_t y = year + 4800 - a;
	const month_t m = static_cast<month_t>(month + 12 * a - 3);
	return static_cast<jd_t>(day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045) - 0.5L;
}
jd_t gregorian_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) {
	return gregorian_to_jd(year, month, day) + tod(hour, minute, second);
}
}
