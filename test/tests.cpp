#include "ass.h"
#include "sami.h"
#include "subrip.h"
#include "webvtt.h"

#include <gtest/gtest.h>

#include <fstream>
#include <string>

// Вспомогательная функция для создания временных файлов
void create_temp_file(const std::string& filename, const std::string& content)
{
	std::ofstream file(filename);
	ASSERT_TRUE(file.is_open()) << "Failed to create temp file: " << filename;
	file << content;
	file.close();
}

// Вспомогательная функция для чтения файла
std::string read_file(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
		return "";
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}

// Тесты для Time
TEST(TimeTest, DefaultConstructor)
{
	Time t;
	EXPECT_EQ(t.hours, 0);
	EXPECT_EQ(t.minutes, 0);
	EXPECT_EQ(t.seconds, 0);
	EXPECT_EQ(t.milliseconds, 0);
	EXPECT_EQ(t.to_string(), "00:00:00,000");
}

TEST(TimeTest, StringConstructor)
{
	Time t1("01:30:45,123");
	EXPECT_EQ(t1.hours, 1);
	EXPECT_EQ(t1.minutes, 30);
	EXPECT_EQ(t1.seconds, 45);
	EXPECT_EQ(t1.milliseconds, 123);
	EXPECT_EQ(t1.to_string(), "01:30:45,123");

	Time t2("00:00:01.000");
	EXPECT_EQ(t2.hours, 0);
	EXPECT_EQ(t2.minutes, 0);
	EXPECT_EQ(t2.seconds, 1);
	EXPECT_EQ(t2.milliseconds, 0);
	EXPECT_EQ(t2.to_string(), "00:00:01,000");
}

TEST(TimeTest, InvalidStringConstructor)
{
	Time t("invalid");
	EXPECT_EQ(t.hours, 0);
	EXPECT_EQ(t.minutes, 0);
	EXPECT_EQ(t.seconds, 0);
	EXPECT_EQ(t.milliseconds, 0);
	EXPECT_EQ(t.to_string(), "00:00:00,000");

	Time t2("");
	EXPECT_EQ(t2.hours, 0);
	EXPECT_EQ(t2.minutes, 0);
	EXPECT_EQ(t2.seconds, 0);
	EXPECT_EQ(t2.milliseconds, 0);
}

TEST(TimeTest, Arithmetic)
{
	Time t1("00:01:00,500");
	Time t2("00:00:01,500");
	Time sum = t1 + t2;
	EXPECT_EQ(sum.to_string(), "00:01:02,000");

	Time diff = t1 - t2;
	EXPECT_EQ(diff.to_string(), "00:00:59,000");

	Time t3("00:00:00,500");
	Time negative_diff = t3 - t1;
	EXPECT_EQ(negative_diff.to_string(), "00:00:00,000");
}

TEST(TimeTest, Comparison)
{
	Time t1("00:01:00,000");
	Time t2("00:01:00,001");
	Time t3("00:01:00,000");
	EXPECT_TRUE(t2 > t1);
	EXPECT_TRUE(t1 < t2);
	EXPECT_FALSE(t1 < t3);
	EXPECT_FALSE(t1 > t3);
	EXPECT_FALSE(t1 > t2);
	EXPECT_FALSE(t2 < t1);
}

// Тесты для Subtitle
TEST(SubtitleTest, AddAndGetEntry)
{
	SubRip srt;
	SubtitleEntry entry1 = { 1, Time("00:00:01,000"), Time("00:00:02,000"), "Test" };
	SubtitleEntry entry2 = { 2, Time("00:00:03,000"), Time("00:00:04,000"), "Another" };
	srt.add_entry(entry1);
	srt.add_entry(entry2);
	EXPECT_EQ(srt.get_entry_count(), 2);
	EXPECT_EQ(srt.get_entries()[0].text, "Test");
	EXPECT_EQ(srt.get_entries()[1].text, "Another");
	EXPECT_EQ(srt.get_entries()[0].start.to_string(), "00:00:01,000");
}

TEST(SubtitleTest, RemoveFormatting)
{
	SubRip srt;
	SubtitleEntry entry = { 1, Time("00:00:01,000"), Time("00:00:02,000"), "<b>Hello</b> <i>World</i>" };
	srt.add_entry(entry);
	srt.remove_formatting();
	EXPECT_EQ(srt.get_entries()[0].text, "Hello World");

	// Проверка с пустым форматированием
	srt.add_entry({ 2, Time("00:00:03,000"), Time("00:00:04,000"), "Plain text" });
	srt.remove_formatting();
	EXPECT_EQ(srt.get_entries()[1].text, "Plain text");
}

TEST(SubtitleTest, ShiftTime)
{
	SubRip srt;
	SubtitleEntry entry = { 1, Time("00:00:01,000"), Time("00:00:02,000"), "Test" };
	srt.add_entry(entry);

	srt.shift_time(1000, false, false);
	EXPECT_EQ(srt.get_entries()[0].start.to_string(), "00:00:02,000");
	EXPECT_EQ(srt.get_entries()[0].end.to_string(), "00:00:03,000");

	srt.shift_time(1000, true, false);
	EXPECT_EQ(srt.get_entries()[0].start.to_string(), "00:00:03,000");
	EXPECT_EQ(srt.get_entries()[0].end.to_string(), "00:00:03,000");

	srt.shift_time(1000, false, true);
	EXPECT_EQ(srt.get_entries()[0].start.to_string(), "00:00:03,000");
	EXPECT_EQ(srt.get_entries()[0].end.to_string(), "00:00:04,000");

	// Проверка отрицательного сдвига
	srt.shift_time(-2000, false, false);
	EXPECT_EQ(srt.get_entries()[0].start.to_string(), "00:00:01,000");
	EXPECT_EQ(srt.get_entries()[0].end.to_string(), "00:00:02,000");
}

TEST(SubtitleTest, FindCollisions)
{
	SubRip srt;
	srt.add_entry({ 1, Time("00:00:01,000"), Time("00:00:03,000"), "First" });
	srt.add_entry({ 2, Time("00:00:02,000"), Time("00:00:04,000"), "Second" });
	srt.add_entry({ 3, Time("00:00:05,000"), Time("00:00:06,000"), "Third" });

	Subtitle* collisions = srt.find_collisions();
	EXPECT_EQ(collisions->get_entry_count(), 2);
	EXPECT_EQ(collisions->get_entries()[0].text, "First");
	EXPECT_EQ(collisions->get_entries()[1].text, "Second");
	delete collisions;

	// Проверка без коллизий
	SubRip srt2;
	srt2.add_entry({ 1, Time("00:00:01,000"), Time("00:00:02,000"), "First" });
	srt2.add_entry({ 2, Time("00:00:03,000"), Time("00:00:04,000"), "Second" });
	collisions = srt2.find_collisions();
	EXPECT_EQ(collisions->get_entry_count(), 0);
	delete collisions;
}

TEST(SubtitleTest, SetDefaultStyle)
{
	SubRip srt;
	SubtitleEntry entry = { 1, Time("00:00:01,000"), Time("00:00:02,000"), "<b>Test</b>" };
	srt.add_entry(entry);
	srt.set_default_style();
	EXPECT_EQ(srt.get_entries()[0].text, "<b>Test</b>");

	ASS ass;
	ass.add_entry(entry);
	ass.set_default_style();
	EXPECT_EQ(ass.get_entries()[0].text, "<b>Test</b>");
}

// Тесты для SubRip
TEST(SubRipTest, ReadWriteCorrectFile)
{
	create_temp_file(
		"test.srt",
		"1\n00:00:01,000 --> 00:00:02,000\nHello\n\n"
		"2\n00:00:03,000 --> 00:00:04,000\nWorld\n\n");

	SubRip srt;
	EXPECT_TRUE(srt.read("test.srt"));
	EXPECT_EQ(srt.get_entry_count(), 2);
	EXPECT_EQ(srt.get_entries()[0].text, "Hello");
	EXPECT_EQ(srt.get_entries()[0].start.to_string(), "00:00:01,000");
	EXPECT_EQ(srt.get_entries()[1].text, "World");

	EXPECT_TRUE(srt.write("test_out.srt"));
	SubRip srt2;
	EXPECT_TRUE(srt2.read("test_out.srt"));
	EXPECT_EQ(srt2.get_entry_count(), 2);
	EXPECT_EQ(srt2.get_entries()[0].text, "Hello");
}

TEST(SubRipTest, EdgeCases)
{
	// Некорректные таймкоды
	create_temp_file("bad_time.srt", "1\n00:00:01,abc --> 00:00:02,000\nHello\n\n");
	SubRip srt;
	EXPECT_TRUE(srt.read("bad_time.srt"));
	EXPECT_EQ(srt.get_entry_count(), 1);

	// Пустой текст
	create_temp_file("empty_text.srt", "1\n00:00:01,000 --> 00:00:02,000\n\n\n");
	EXPECT_TRUE(srt.read("empty_text.srt"));
	EXPECT_EQ(srt.get_entry_count(), 1);
	EXPECT_EQ(srt.get_entries()[0].text, "");
}

// Тесты для SAMI
TEST(SAMITest, ReadWriteCorrectFile)
{
	create_temp_file(
		"test.smi",
		"<SAMI><BODY>\n"
		"<SYNC Start=1000 End=2000><P>Hello</P></SYNC>\n"
		"<SYNC Start=3000 End=4000><P>World</P></SYNC>\n"
		"</BODY></SAMI>");

	SAMI sami;
	EXPECT_TRUE(sami.read("test.smi"));
	EXPECT_EQ(sami.get_entry_count(), 2);
	EXPECT_EQ(sami.get_entries()[0].text, "Hello");
	EXPECT_EQ(sami.get_entries()[0].start.to_string(), "00:00:01,000");
	EXPECT_EQ(sami.get_entries()[1].text, "World");

	EXPECT_TRUE(sami.write("test_out.smi"));
	SAMI sami2;
	EXPECT_TRUE(sami2.read("test_out.smi"));
	EXPECT_EQ(sami2.get_entry_count(), 2);
	EXPECT_EQ(sami2.get_entries()[0].text, "Hello");

	// Конвертация в SRT
	SubRip srt;
	for (int i = 0; i < sami.get_entry_count(); ++i)
	{
		srt.add_entry(sami.get_entries()[i]);
	}
	EXPECT_TRUE(srt.write("test_srt.srt"));
	SubRip srt2;
	EXPECT_TRUE(srt2.read("test_srt.srt"));
	EXPECT_EQ(srt2.get_entry_count(), 2);
	EXPECT_EQ(srt2.get_entries()[0].text, "Hello");
}

TEST(SAMITest, InvalidFile)
{
	SAMI sami;
	EXPECT_FALSE(sami.read("nonexistent.smi"));
	EXPECT_EQ(sami.get_entry_count(), 0);

	create_temp_file("invalid.smi", "Invalid content");
	EXPECT_TRUE(sami.read("invalid.smi"));
	EXPECT_EQ(sami.get_entry_count(), 0);

	create_temp_file("empty.smi", "");
	EXPECT_TRUE(sami.read("empty.smi"));
	EXPECT_EQ(sami.get_entry_count(), 0);
}

// Тесты для ASS
TEST(ASSTest, ReadWriteCorrectFile)
{
	create_temp_file(
		"test.ass",
		"[Script Info]\nTitle: Test\n\n"
		"[Styles]\nFormat: Name, Fontname\nStyle: Default,Arial\n\n"
		"[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n"
		"Dialogue: 0,0:00:01.00,0:00:02.00,Default,,0,0,0,,Hello\n"
		"Dialogue: 0,0:00:03.00,0:00:04.00,Default,,0,0,0,,World\n");

	ASS ass;
	EXPECT_TRUE(ass.read("test.ass"));
	EXPECT_EQ(ass.get_entry_count(), 2);
	EXPECT_EQ(ass.get_entries()[0].text, "Hello");
	EXPECT_EQ(ass.get_entries()[0].start.to_string(), "00:00:00,000");
	EXPECT_EQ(ass.get_entries()[1].text, "World");

	EXPECT_TRUE(ass.write("test_out.ass"));
	ASS ass2;
	EXPECT_TRUE(ass2.read("test_out.ass"));
	EXPECT_EQ(ass2.get_entry_count(), 2);
	EXPECT_EQ(ass2.get_entries()[0].text, "Hello");

	// Конвертация в SRT
	SubRip srt;
	for (int i = 0; i < ass.get_entry_count(); ++i)
	{
		srt.add_entry(ass.get_entries()[i]);
	}
	EXPECT_TRUE(srt.write("test_srt.srt"));
	SubRip srt2;
	EXPECT_TRUE(srt2.read("test_srt.srt"));
	EXPECT_EQ(srt2.get_entry_count(), 2);
	EXPECT_EQ(srt2.get_entries()[0].text, "Hello");
}

TEST(ASSTest, InvalidFile)
{
	ASS ass;
	EXPECT_FALSE(ass.read("nonexistent.ass"));
	EXPECT_EQ(ass.get_entry_count(), 0);

	create_temp_file("invalid.ass", "Invalid content");
	EXPECT_TRUE(ass.read("invalid.ass"));
	EXPECT_EQ(ass.get_entry_count(), 0);

	create_temp_file("empty.ass", "");
	EXPECT_TRUE(ass.read("empty.ass"));
	EXPECT_EQ(ass.get_entry_count(), 0);
}

TEST(ASSTest, EdgeCases)
{
	// Некорректный формат времени
	create_temp_file("bad_time.ass", "[Script Info]\n[Events]\nDialogue: 0,invalid,0:00:02.00,Default,,0,0,0,,Hello\n");
	ASS ass;
	EXPECT_TRUE(ass.read("bad_time.ass"));
	EXPECT_EQ(ass.get_entry_count(), 1);

	// Пустой текст
	create_temp_file(
		"empty_text.ass",
		"[Script Info]\n[Styles]\nFormat: Name, Fontname\nStyle: Default,Arial\n"
		"[Events]\nDialogue: 0,0:00:01.00,0:00:02.00,Default,,0,0,0,,\n");
	EXPECT_TRUE(ass.read("empty_text.ass"));
	EXPECT_EQ(ass.get_entry_count(), 1);
	EXPECT_EQ(ass.get_entries()[0].text, "");
}

// Тесты для WebVTT
TEST(WebVTTTest, ReadWriteCorrectFile)
{
	create_temp_file(
		"test.vtt",
		"WEBVTT\n\n"
		"1\n00:00:01.000 --> 00:00:02.000\nHello\n\n"
		"2\n00:00:03.000 --> 00:00:04.000\nWorld\n\n");

	WebVTT vtt;
	EXPECT_TRUE(vtt.read("test.vtt"));
	EXPECT_EQ(vtt.get_entry_count(), 2);
	EXPECT_EQ(vtt.get_entries()[0].text, "Hello");
	EXPECT_EQ(vtt.get_entries()[0].start.to_string(), "00:00:01,000");
	EXPECT_EQ(vtt.get_entries()[1].text, "World");

	EXPECT_TRUE(vtt.write("test_out.vtt"));
	WebVTT vtt2;
	EXPECT_TRUE(vtt2.read("test_out.vtt"));
	EXPECT_EQ(vtt2.get_entry_count(), 2);
	EXPECT_EQ(vtt2.get_entries()[0].text, "Hello");

	// Конвертация в SRT
	SubRip srt;
	for (int i = 0; i < vtt.get_entry_count(); ++i)
	{
		srt.add_entry(vtt.get_entries()[i]);
	}
	EXPECT_TRUE(srt.write("test_srt.srt"));
	SubRip srt2;
	EXPECT_TRUE(srt2.read("test_srt.srt"));
	EXPECT_EQ(srt2.get_entry_count(), 2);
	EXPECT_EQ(srt2.get_entries()[0].text, "Hello");
}

TEST(WebVTTTest, InvalidFile)
{
	WebVTT vtt;
	EXPECT_FALSE(vtt.read("nonexistent.vtt"));
	EXPECT_EQ(vtt.get_entry_count(), 0);

	create_temp_file("invalid.vtt", "Invalid content");
	EXPECT_FALSE(vtt.read("invalid.vtt"));
	EXPECT_EQ(vtt.get_entry_count(), 0);

	create_temp_file("empty.vtt", "");
	EXPECT_TRUE(vtt.read("empty.vtt"));
	EXPECT_EQ(vtt.get_entry_count(), 0);
}

// Тесты конвертации между форматами
TEST(ConversionTest, SRTtoOthers)
{
	create_temp_file(
		"test.srt",
		"1\n00:00:01,000 --> 00:00:02,000\nHello\n\n"
		"2\n00:00:03,000 --> 00:00:04,000\nWorld\n\n");

	SubRip srt;
	EXPECT_TRUE(srt.read("test.srt"));
	EXPECT_EQ(srt.get_entry_count(), 2);

	// SRT -> SAMI
	SAMI sami;
	for (int i = 0; i < srt.get_entry_count(); ++i)
	{
		sami.add_entry(srt.get_entries()[i]);
	}
	EXPECT_TRUE(sami.write("test.smi"));
	SAMI sami2;
	EXPECT_TRUE(sami2.read("test.smi"));
	EXPECT_EQ(sami2.get_entry_count(), 2);
	EXPECT_EQ(sami2.get_entries()[0].text, "Hello");

	// SRT -> ASS
	ASS ass;
	for (int i = 0; i < srt.get_entry_count(); ++i)
	{
		ass.add_entry(srt.get_entries()[i]);
	}
	EXPECT_TRUE(ass.write("test.ass"));
	ASS ass2;
	EXPECT_TRUE(ass2.read("test.ass"));
	EXPECT_EQ(ass2.get_entry_count(), 2);
	EXPECT_EQ(ass2.get_entries()[0].text, "Hello");

	// SRT -> WebVTT
	WebVTT vtt;
	for (int i = 0; i < srt.get_entry_count(); ++i)
	{
		vtt.add_entry(srt.get_entries()[i]);
	}
	EXPECT_TRUE(vtt.write("test.vtt"));
	WebVTT vtt2;
	EXPECT_TRUE(vtt2.read("test.vtt"));
	EXPECT_EQ(vtt2.get_entry_count(), 2);
	EXPECT_EQ(vtt2.get_entries()[0].text, "Hello");
}

TEST(ConversionTest, SAMItoOthers)
{
	create_temp_file(
		"test.smi",
		"<SAMI><BODY>\n"
		"<SYNC Start=1000 End=2000><P>Hello</P></SYNC>\n"
		"<SYNC Start=3000 End=4000><P>World</P></SYNC>\n"
		"</BODY></SAMI>");

	SAMI sami;
	EXPECT_TRUE(sami.read("test.smi"));
	EXPECT_EQ(sami.get_entry_count(), 2);

	// SAMI -> SRT
	SubRip srt;
	for (int i = 0; i < sami.get_entry_count(); ++i)
	{
		srt.add_entry(sami.get_entries()[i]);
	}
	EXPECT_TRUE(srt.write("test.srt"));
	SubRip srt2;
	EXPECT_TRUE(srt2.read("test.srt"));
	EXPECT_EQ(srt2.get_entry_count(), 2);
	EXPECT_EQ(srt2.get_entries()[0].text, "Hello");

	// SAMI -> ASS
	ASS ass;
	for (int i = 0; i < sami.get_entry_count(); ++i)
	{
		ass.add_entry(sami.get_entries()[i]);
	}
	EXPECT_TRUE(ass.write("test.ass"));
	ASS ass2;
	EXPECT_TRUE(ass2.read("test.ass"));
	EXPECT_EQ(ass2.get_entry_count(), 2);
	EXPECT_EQ(ass2.get_entries()[0].text, "Hello");

	// SAMI -> WebVTT
	WebVTT vtt;
	for (int i = 0; i < sami.get_entry_count(); ++i)
	{
		vtt.add_entry(sami.get_entries()[i]);
	}
	EXPECT_TRUE(vtt.write("test.vtt"));
	WebVTT vtt2;
	EXPECT_TRUE(vtt2.read("test.vtt"));
	EXPECT_EQ(vtt2.get_entry_count(), 2);
	EXPECT_EQ(vtt2.get_entries()[0].text, "Hello");
}

TEST(ConversionTest, ASStoOthers)
{
	create_temp_file(
		"test.ass",
		"[Script Info]\nTitle: Test\n\n"
		"[Styles]\nFormat: Name, Fontname\nStyle: Default,Arial\n\n"
		"[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n"
		"Dialogue: 0,0:00:01.00,0:00:02.00,Default,,0,0,0,,Hello\n"
		"Dialogue: 0,0:00:03.00,0:00:04.00,Default,,0,0,0,,World\n");

	ASS ass;
	EXPECT_TRUE(ass.read("test.ass"));
	EXPECT_EQ(ass.get_entry_count(), 2);

	// ASS -> SRT
	SubRip srt;
	for (int i = 0; i < ass.get_entry_count(); ++i)
	{
		srt.add_entry(ass.get_entries()[i]);
	}
	EXPECT_TRUE(srt.write("test.srt"));
	SubRip srt2;
	EXPECT_TRUE(srt2.read("test.srt"));
	EXPECT_EQ(srt2.get_entry_count(), 2);
	EXPECT_EQ(srt2.get_entries()[0].text, "Hello");

	// ASS -> SAMI
	SAMI sami;
	for (int i = 0; i < ass.get_entry_count(); ++i)
	{
		sami.add_entry(ass.get_entries()[i]);
	}
	EXPECT_TRUE(sami.write("test.smi"));
	SAMI sami2;
	EXPECT_TRUE(sami2.read("test.smi"));
	EXPECT_EQ(sami2.get_entry_count(), 2);
	EXPECT_EQ(sami2.get_entries()[0].text, "Hello");

	// ASS -> WebVTT
	WebVTT vtt;
	for (int i = 0; i < ass.get_entry_count(); ++i)
	{
		vtt.add_entry(ass.get_entries()[i]);
	}
	EXPECT_TRUE(vtt.write("test.vtt"));
	WebVTT vtt2;
	EXPECT_TRUE(vtt2.read("test.vtt"));
	EXPECT_EQ(vtt2.get_entry_count(), 2);
	EXPECT_EQ(vtt2.get_entries()[0].text, "Hello");
}

TEST(ConversionTest, WebVTTtoOthers)
{
	create_temp_file(
		"test.vtt",
		"WEBVTT\n\n"
		"1\n00:00:01.000 --> 00:00:02.000\nHello\n\n"
		"2\n00:00:03.000 --> 00:00:04.000\nWorld\n\n");

	WebVTT vtt;
	EXPECT_TRUE(vtt.read("test.vtt"));
	EXPECT_EQ(vtt.get_entry_count(), 2);

	// WebVTT -> SRT
	SubRip srt;
	for (int i = 0; i < vtt.get_entry_count(); ++i)
	{
		srt.add_entry(vtt.get_entries()[i]);
	}
	EXPECT_TRUE(srt.write("test.srt"));
	SubRip srt2;
	EXPECT_TRUE(srt2.read("test.srt"));
	EXPECT_EQ(srt2.get_entry_count(), 2);
	EXPECT_EQ(srt2.get_entries()[0].text, "Hello");

	// WebVTT -> SAMI
	SAMI sami;
	for (int i = 0; i < vtt.get_entry_count(); ++i)
	{
		sami.add_entry(vtt.get_entries()[i]);
	}
	EXPECT_TRUE(sami.write("test.smi"));
	SAMI sami2;
	EXPECT_TRUE(sami2.read("test.smi"));
	EXPECT_EQ(sami2.get_entry_count(), 2);
	EXPECT_EQ(sami2.get_entries()[0].text, "Hello");

	// WebVTT -> ASS
	ASS ass;
	for (int i = 0; i < vtt.get_entry_count(); ++i)
	{
		ass.add_entry(vtt.get_entries()[i]);
	}
	EXPECT_TRUE(ass.write("test.ass"));
	ASS ass2;
	EXPECT_TRUE(ass2.read("test.ass"));
	EXPECT_EQ(ass2.get_entry_count(), 2);
	EXPECT_EQ(ass2.get_entries()[0].text, "Hello");
}

int main(int argc, char** argv)
{
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
