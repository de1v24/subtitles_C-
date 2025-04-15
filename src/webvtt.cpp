#include "webvtt.h"

#include <fstream>

bool WebVTT::read(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
		return false;

	entry_count = 0;
	std::string line;
	if (std::getline(file, line) && line != "WEBVTT")
		return false;
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;
		SubtitleEntry entry;
		entry.index = entry_count + 1;
		std::getline(file, line);
		std::string start_str = line.substr(0, 12);
		std::string end_str = line.substr(17, 12);
		entry.start = Time(start_str);
		entry.end = Time(end_str);
		entry.text = "";
		while (std::getline(file, line) && !line.empty())
		{
			entry.text += line + "\n";
		}
		if (!entry.text.empty() && entry.text.back() == '\n')
			entry.text.pop_back();
		entries[entry_count++] = entry;
	}
	file.close();
	return true;
}

bool WebVTT::write(const std::string& filename) const
{
	std::ofstream file(filename);
	if (!file.is_open())
		return false;

	file << "WEBVTT\n\n";
	for (int i = 0; i < entry_count; ++i)
	{
		file << entries[i].index << "\n";
		file << entries[i].start.to_string() << " --> " << entries[i].end.to_string() << "\n";
		file << entries[i].text << "\n\n";
	}
	file.close();
	return true;
}
