#include "ass.h"

#include <fstream>

bool ASS::read(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
		return false;

	entry_count = 0;
	std::string line;
	bool in_events = false;
	while (std::getline(file, line))
	{
		if (line.find("[Events]") != std::string::npos)
			in_events = true;
		if (!in_events)
			continue;
		if (line.find("Dialogue:") != std::string::npos)
		{
			SubtitleEntry entry;
			entry.index = entry_count + 1;
			size_t pos = line.find("Dialogue: ");
			std::string rest = line.substr(pos + 10);
			size_t comma1 = rest.find(",");
			size_t comma2 = rest.find(",", comma1 + 1);
			entry.start = Time(rest.substr(0, comma1));
			entry.end = Time(rest.substr(comma1 + 1, comma2 - comma1 - 1));
			entry.text = rest.substr(rest.rfind(",") + 1);
			entries[entry_count++] = entry;
		}
	}
	file.close();
	return true;
}

bool ASS::write(const std::string& filename) const
{
	std::ofstream file(filename);
	if (!file.is_open())
		return false;

	file << "[Script Info]\nTitle: Converted Subtitles\n\n[Styles]\nFormat: Name, Fontname, Fontsize\nStyle: "
			"Default,Arial,20\n\n[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, "
			"Text\n";
	for (int i = 0; i < entry_count; ++i)
	{
		file << "Dialogue: 0," << entries[i].start.to_string() << "," << entries[i].end.to_string()
			 << ",Default,,0,0,0,," << entries[i].text << "\n";
	}
	file.close();
	return true;
}
