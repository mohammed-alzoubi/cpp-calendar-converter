/**	@file Jd.cpp
	@author Garth Santor
	@date 2012-09-16

	Date and time library to_string method implementations.
	*/


#include <khronos/julian_day.hpp>
#include <khronos/gregorian_calendar.hpp>
#include <ctime>
#include <sstream>

namespace khronos {
Jd::Jd(now_t now) {
	time_t current = time(nullptr); tm local{}; localtime_s(&local, &current);
	value_ = now == WTIMEOFDAY
		? gregorian_to_jd(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday, local.tm_hour, local.tm_min, local.tm_sec)
		: gregorian_to_jd(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}
std::string Jd::to_string() const { std::ostringstream out; out << "JD " << value_; return out.str(); }
}
