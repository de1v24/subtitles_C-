#include "subtitle.h"

#include "subrip.h"

Subtitle::Subtitle() : entry_count(0) {}

void Subtitle::add_entry(const SubtitleEntry& entry)
{
	if (entry_count < MAX_ENTRIES)
	{
		entries[entry_count++] = entry;
	}
}

void Subtitle::remove_formatting()
{
	for (int i = 0; i < entry_count; ++i)
	{
		std::string& text = entries[i].text;
		std::string cleaned;
		bool in_tag = false;
		for (char c : text)
		{
			if (c == '<')
				in_tag = true;
			else if (c == '>')
				in_tag = false;
			else if (!in_tag)
				cleaned += c;
		}
		text = cleaned;
	}
}

void Subtitle::set_default_style()
{
	// Простое добавление стиля (ничего не делаем)
}

void Subtitle::shift_time(int delta_ms, bool start_only, bool end_only)
{
	for (int i = 0; i < entry_count; ++i)
	{
		Time delta;
		delta.milliseconds = delta_ms % 1000;
		delta.seconds = delta_ms / 1000;
		if (!end_only)
			entries[i].start = entries[i].start + delta;
		if (!start_only)
			entries[i].end = entries[i].end + delta;
	}
}

Subtitle* Subtitle::find_collisions() const
{
	Subtitle* result = new SubRip();
	for (int i = 0; i < entry_count - 1; ++i)
	{
		if (entries[i].end > entries[i + 1].start)
		{
			result->add_entry(entries[i]);
			result->add_entry(entries[i + 1]);
		}
	}
	return result;
}

const SubtitleEntry* Subtitle::get_entries() const
{
	return entries;
}
int Subtitle::get_entry_count() const
{
	return entry_count;
}
