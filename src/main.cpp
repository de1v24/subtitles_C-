#include "ass.h"
#include "sami.h"
#include "subrip.h"
#include "webvtt.h"

#include <iostream>
#include <string>

Subtitle* create_subtitle(const std::string& extension)
{
	if (extension == ".srt")
		return new SubRip();
	if (extension == ".smi")
		return new SAMI();
	if (extension == ".ass" || extension == ".ssa")
		return new ASS();
	if (extension == ".vtt")
		return new WebVTT();
	return nullptr;
}

int main(int argc, char* argv[])
{
	if (argc != 3)
	{
		std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>\n";
		return 1;
	}

	std::string in_file = argv[1];
	std::string out_file = argv[2];
	std::string out_ext = out_file.substr(out_file.rfind("."));

	// Попробуем все форматы для чтения
	Subtitle* subtitle = nullptr;
	Subtitle* formats[] = { new SubRip(), new SAMI(), new ASS(), new WebVTT() };
	for (Subtitle* fmt : formats)
	{
		if (fmt->read(in_file))
		{
			subtitle = fmt;
			break;
		}
		delete fmt;
	}

	if (!subtitle)
	{
		std::cerr << "Failed to read input file\n";
		return 1;
	}

	Subtitle* output = create_subtitle(out_ext);
	if (!output)
	{
		std::cerr << "Unsupported output format\n";
		delete subtitle;
		return 1;
	}

	// Копируем данные через публичные методы
	for (int i = 0; i < subtitle->get_entry_count(); ++i)
	{
		output->add_entry(subtitle->get_entries()[i]);
	}

	if (!output->write(out_file))
	{
		std::cerr << "Failed to write output file\n";
		delete subtitle;
		delete output;
		return 1;
	}

	delete subtitle;
	delete output;
	return 0;
}
