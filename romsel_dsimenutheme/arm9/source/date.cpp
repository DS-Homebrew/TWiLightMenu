#include "date.h"

#include <ctime>

#include "common/twlmenusettings.h"
#include "common/tonccpy.h"
#include "graphics/ThemeConfig.h"
#include "language.h"

tm iTimeParts;

/**
 * Get the current date formatted for the current language.
 * @return std::string containing the date
 */
std::string getDate(void)
{
	time_t raw;
	time(&raw);
	const struct tm *time = localtime(&raw);

	char buf[24];
	const std::string &fmt = tc().dateFormat().empty() ? STR_DATE_FORMAT : tc().dateFormat();
	strftime(buf, sizeof(buf), fmt.c_str(), time);
	return std::string(buf);
}

/**
 * Get the current time formatted for the top bar.
 * @return std::string containing the time.
 */
std::string retTime(void)
{
	time_t Raw;
	time(&Raw);
	const struct tm *Time = localtime(&Raw);

	char buf[24];
	const std::string &fmt = ms().show12hrClock
		? (tc().timeFormat12().empty() ? STR_TIME_FORMAT_12 : tc().timeFormat12())
		: (tc().timeFormat24().empty() ? STR_TIME_FORMAT_24 : tc().timeFormat24());
	strftime(buf, sizeof(buf), fmt.c_str(), Time);
	return std::string(buf);
}
