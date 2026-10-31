#pragma once

/*
khronos\timeofday.hpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22

Khronos library 'time-of-day' declarations.
*/


#include <khronos/def.hpp>
#include <cmath>


namespace khronos {
	// LITERALS
	constexpr hour_t operator"" _am(unsigned long long hour) { return hour == 12 ? 0 : static_cast<hour_t>(hour); }




	constexpr hour_t operator"" _pm(unsigned long long hour) { return hour == 12 ? 12 : static_cast<hour_t>(hour + 12); }


	constexpr second_t SECONDS_PER_DAY = 24 * 60 * 60;



	constexpr tod_t tod(hour_t hour, minute_t minute, second_t seconds) { return ((hour * 60 + minute) * 60 + seconds) / SECONDS_PER_DAY; }


	/**	Convert Time-of-day (TOD) to hours, minutes, seconds.  Civil days run from midnight to midnight.
		@param tod [in] a time-of-day [0..1)
		@param hours [out] 0-23
		@param minutes [out] 0-59
		@param seconds [out] [0.0..60.0)
	*/
	inline void tod_to_hms(tod_t value, hour_t& hours, minute_t& minutes, second_t& seconds) {
		// Julian-date arithmetic can leave an intended whole second as
		// 0.999995.  Calendar values are stored to the nearest second.
		second_t total = std::round(value * SECONDS_PER_DAY);
		if (total >= SECONDS_PER_DAY) total = 0;
		hours = static_cast<hour_t>(total / 3600); total -= hours * 3600;
		minutes = static_cast<minute_t>(total / 60); seconds = total - minutes * 60;
	}

} // end-of-namespace khronos
