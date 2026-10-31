#include <khronos/islamic_calendar.hpp>
#include <khronos/timeofday.hpp>
namespace khronos
{
void jd_to_islamic(jd_t j, year_t &y, month_t &m, day_t &d)
{
	j = std::floor(j) + 0.5L;
	y = static_cast<year_t>(std::floor((30 * (j - ISLAMIC_EPOCH) + 10646) / 10631));
	m = std::min(12, static_cast<int>(std::ceil((j - (29 + islamic_to_jd(y, 1, 1))) / 29.5L) + 1));
	d = static_cast<day_t>(j - islamic_to_jd(y, m, 1) + 1);
}
void jd_to_islamic(jd_t j, year_t &y, month_t &m, day_t &d, hour_t &h, minute_t &mi, second_t &s)
{
	jd_to_islamic(j, y, m, d);
	tod_to_hms(j - std::floor(j + 0.5L) + 0.5L, h, mi, s);
}
} // namespace khronos
