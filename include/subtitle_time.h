#ifndef TIME_H
#define TIME_H

#include <string>

struct Time
{
	int hours, minutes, seconds, milliseconds;
	Time();
	Time(const std::string& time_str);
	std::string to_string() const;
	Time operator+(const Time& other) const;
	Time operator-(const Time& other) const;
	bool operator<(const Time& other) const;
	bool operator>(const Time& other) const;
};

#endif
