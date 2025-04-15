#include "sami.h"

#include <fstream>

bool SAMI::read(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
		return false;

	entry_count = 0;
	std::string line;
	bool in_body = false;
	while (std::getline(file, line))
	{
		if (line.find("<BODY>") != std::string::npos)
			in_body = true;
		if (!in_body)
			continue;
		if (line.find("<SYNC") != std::string::npos)
		{
			SubtitleEntry entry;
			entry.index = entry_count + 1;
			size_t start_pos = line.find("Start=");
			size_t end_pos = line.find("End=");
			if (start_pos != std::string::npos)
			{
				int start_ms = std::stoi(line.substr(start_pos + 6));
				entry.start.seconds = start_ms / 1000;
				entry.start.milliseconds = start_ms % 1000;
			}
			if (end_pos != std::string::npos)
			{
				int end_ms = std::stoi(line.substr(end_pos + 4));
				entry.end.seconds = end_ms / 1000;
				entry.end.milliseconds = end_ms % 1000;
			}
			size_t text_pos = line.find("<P>");
			if (text_pos != std::string::npos)
			{
				entry.text = line.substr(text_pos + 3, line.find("</P>") - text_pos - 3);
			}
			entries[entry_count++] = entry;
		}
	}
	file.close();
	return true;
}

bool SAMI::write(const std::string& filename) const
{
	std::ofstream file(filename);
	if (!file.is_open())
		return false;

	file << "<SAMI>\n<BODY>\n";
	for (int i = 0; i < entry_count; ++i)
	{
		int start_ms = (entries[i].start.seconds + entries[i].start.minutes * 60 + entries[i].start.hours * 3600) * 1000 +
					   entries[i].start.milliseconds;
		int end_ms =
			(entries[i].end.seconds + entries[i].end.minutes * 60 + entries[i].end.hours * 3600) * 1000 + entries[i].end.milliseconds;
		file << "<SYNC Start=" << start_ms << " End=" << end_ms << "><P>" << entries[i].text << "</P></SYNC>\n";
	}
	file << "</BODY>\n</SAMI>\n";
	file.close();
	return true;
}
