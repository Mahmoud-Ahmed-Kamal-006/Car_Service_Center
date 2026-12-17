#pragma once

// LineParser: reads the numbers and words from one line of the file
class LineParser {
private:
	const char* pos;

	void SkipSpaces();

public:
	LineParser(const char* line);

	bool AtEnd();
	bool NextIsNumber();
	bool ReadInt(int& value);
	bool ReadCarID(int& id);
	bool ReadWord(char* word, int size);

	static bool SameWord(const char* a, const char* b);
};
