#ifndef SUBTITLE_H
#define SUBTITLE_H

#include "subtitle_time.h"

#include <string>

struct SubtitleEntry
{
	int index;
	Time start, end;
	std::string text;
};

class Subtitle
{
  protected:
	static const int MAX_ENTRIES = 1000;
	SubtitleEntry entries[MAX_ENTRIES];
	int entry_count;

  public:
	Subtitle();
	virtual ~Subtitle() = default;

	virtual bool read(const std::string& filename) = 0;
	virtual bool write(const std::string& filename) const = 0;

	void add_entry(const SubtitleEntry& entry);	   // Перенесено в public
	void remove_formatting();
	void set_default_style();
	void shift_time(int delta_ms, bool start_only, bool end_only);
	Subtitle* find_collisions() const;

	const SubtitleEntry* get_entries() const;
	int get_entry_count() const;
};

#endif
