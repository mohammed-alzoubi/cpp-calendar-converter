/**	@file Hebrew.cpp
	@author Garth Santor
	@date 2013-10-20

	Hebrew calendar class implementation.
	*/

#include <khronos/hebrew_calendar.hpp>
#include <iomanip>
#include <sstream>

namespace khronos {
	namespace {
		void split(jd_t jd, year_t& year, month_t& month, day_t& day,
			hour_t& hour, minute_t& minute, second_t& second) {
			jd_to_hebrew(jd, year, month, day, hour, minute, second);
		}
	}

	year_t Hebrew::year() const { year_t y; month_t m; day_t d; jd_to_hebrew(jd_.jd(), y, m, d); return y; }
	month_t Hebrew::month() const { year_t y; month_t m; day_t d; jd_to_hebrew(jd_.jd(), y, m, d); return m; }
	day_t Hebrew::day() const { year_t y; month_t m; day_t d; jd_to_hebrew(jd_.jd(), y, m, d); return d; }
	hour_t Hebrew::hour() const { year_t y; month_t m; day_t d; hour_t h; minute_t mi; second_t s; split(jd_.jd(), y, m, d, h, mi, s); return h; }
	minute_t Hebrew::minute() const { year_t y; month_t m; day_t d; hour_t h; minute_t mi; second_t s; split(jd_.jd(), y, m, d, h, mi, s); return mi; }
	second_t Hebrew::second() const { year_t y; month_t m; day_t d; hour_t h; minute_t mi; second_t s; split(jd_.jd(), y, m, d, h, mi, s); return s; }

	std::string Hebrew::to_string() const {
		int display_hour = hour() % 12;
		if (!display_hour) display_hour = 12;
		std::ostringstream output;
		output << hebrew_month_name(month()) << " " << day() << " " << year() << ", "
			<< display_hour << ":" << std::setw(2) << std::setfill('0') << minute()
			<< ":" << std::setw(2) << second() << (hour() < 12 ? " am" : " pm");
		return output.str();
	}
}
