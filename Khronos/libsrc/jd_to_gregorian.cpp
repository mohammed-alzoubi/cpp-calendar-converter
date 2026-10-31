/*
khronos\jdn_to_gregorian.cpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22

Khronos library 'gregorian::from_jdn' implementation.
*/

#include <khronos/gregorian_calendar.hpp>
#include <khronos/timeofday.hpp>

namespace khronos {
void jd_to_gregorian(jd_t jd, year_t& year, month_t& month, day_t& day) {
	const jdn_t z = jd_to_jdn(jd); const jdn_t a = z + 32044;
	const jdn_t b = (4 * a + 3) / 146097; const jdn_t c = a - (146097 * b) / 4;
	const jdn_t d = (4 * c + 3) / 1461; const jdn_t e = c - (1461 * d) / 4;
	const jdn_t m = (5 * e + 2) / 153;
	day = static_cast<day_t>(e - (153 * m + 2) / 5 + 1);
	month = static_cast<month_t>(m + 3 - 12 * (m / 10));
	year = static_cast<year_t>(100 * b + d - 4800 + m / 10);
}

void jd_to_gregorian(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second) {
	jd_to_gregorian(jd, year, month, day);
	tod_t fraction = static_cast<tod_t>(jd - std::floor(jd + 0.5L) + 0.5L);
	if (fraction >= 1.0) fraction = 0.0;
	tod_to_hms(fraction, hour, minute, second);
}
}
