#include "subtitle_time.h"

#include <iomanip>
#include <sstream>

Time::Time() : hours(0), minutes(0), seconds(0), milliseconds(0) {}

Time::Time(const std::string& str)
{
	hours = minutes = seconds = milliseconds = 0;
	if (str.empty())
		return;

	// Копируем строку и заменяем точку на запятую для унификации
	std::string clean_str = str;
	if (clean_str.find('.') != std::string::npos)
	{
		clean_str.replace(clean_str.find('.'), 1, ",");
	}

	std::stringstream ss(clean_str);
	char delim;
	// Читаем часы, минуты, секунды
	if (!(ss >> hours >> delim) || delim != ':')
		return;
	if (!(ss >> minutes >> delim) || delim != ':')
		return;
	if (!(ss >> seconds >> delim) || (delim != ',' && delim != '.'))
		return;
	if (!(ss >> milliseconds))
		return;

	// Проверка корректности значений
	if (hours < 0 || minutes < 0 || minutes >= 60 || seconds < 0 || seconds >= 60 || milliseconds < 0 || milliseconds >= 1000)
	{
		hours = minutes = seconds = milliseconds = 0;
	}
}

std::string Time::to_string() const
{
	std::stringstream ss;
	ss << std::setfill('0') << std::setw(2) << hours << ":" << std::setw(2) << minutes << ":" << std::setw(2) << seconds
	   << "," << std::setw(3) << milliseconds;
	return ss.str();
}

Time Time::operator+(const Time& other) const
{
	Time result;
	int total_ms = milliseconds + other.milliseconds + (seconds + other.seconds) * 1000 +
				   (minutes + other.minutes) * 60 * 1000 + (hours + other.hours) * 3600 * 1000;
	if (total_ms < 0)
		return result;
	result.milliseconds = total_ms % 1000;
	total_ms /= 1000;
	result.seconds = total_ms % 60;
	total_ms /= 60;
	result.minutes = total_ms % 60;
	result.hours = total_ms / 60;
	return result;
}

Time Time::operator-(const Time& other) const
{
	Time result;
	int total_ms = (milliseconds - other.milliseconds) + (seconds - other.seconds) * 1000 +
				   (minutes - other.minutes) * 60 * 1000 + (hours - other.hours) * 3600 * 1000;
	if (total_ms < 0)
		return result;
	result.milliseconds = total_ms % 1000;
	total_ms /= 1000;
	result.seconds = total_ms % 60;
	total_ms /= 60;
	result.minutes = total_ms % 60;
	result.hours = total_ms / 60;
	return result;
}

bool Time::operator<(const Time& other) const
{
	if (hours != other.hours)
		return hours < other.hours;
	if (minutes != other.minutes)
		return minutes < other.minutes;
	if (seconds != other.seconds)
		return seconds < other.seconds;
	return milliseconds < other.milliseconds;
}

bool Time::operator>(const Time& other) const
{
	return other < *this;
}
