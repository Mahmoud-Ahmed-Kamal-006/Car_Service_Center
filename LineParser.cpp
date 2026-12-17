#include "LineParser.h"

// LineParser: keep the line we are going to read
LineParser::LineParser(const char* line) {
	pos = line;
}

// SkipSpaces: skip the spaces
void LineParser::SkipSpaces() {
	while (*pos == ' ' || *pos == '\t' || *pos == '\r' || *pos == '\n') {
		pos++;
	}
}

// AtEnd: is the line finished?
bool LineParser::AtEnd() {
	SkipSpaces();
	return *pos == '\0';
}

// NextIsNumber: is the next thing a number?
bool LineParser::NextIsNumber() {
	SkipSpaces();
	const char* p = pos;
	if (*p == '-' || *p == '+') {
		p++;
	}
	return *p >= '0' && *p <= '9';
}

// ReadInt: read a number
bool LineParser::ReadInt(int& value) {
	if (!NextIsNumber()) {
		return false;
	}

	bool negative = false;
	if (*pos == '-' || *pos == '+') {
		negative = (*pos == '-');
		pos++;
	}

	int result = 0;
	while (*pos >= '0' && *pos <= '9') {
		result = result * 10 + (*pos - '0');
		pos++;
	}

	value = negative ? -result : result;
	return true;
}

// ReadCarID: read a car ID (it can start with C)
bool LineParser::ReadCarID(int& id) {
	SkipSpaces();
	if (*pos == 'C' || *pos == 'c') {
		pos++;
	}
	return ReadInt(id);
}

// ReadWord: read a word
bool LineParser::ReadWord(char* word, int size) {
	SkipSpaces();
	if (*pos == '\0') {
		return false;
	}

	int len = 0;
	while (*pos != '\0' && *pos != ' ' && *pos != '\t' && *pos != '\r' && *pos != '\n') {
		if (len < size - 1) {
			word[len++] = *pos;
		}
		pos++;
	}
	word[len] = '\0';
	return true;
}

// SameWord: are the two words the same? (capital or small letters do not matter)
bool LineParser::SameWord(const char* a, const char* b) {
	while (*a && *b) {
		char ca = (*a >= 'a' && *a <= 'z') ? (char)(*a - 'a' + 'A') : *a;
		char cb = (*b >= 'a' && *b <= 'z') ? (char)(*b - 'a' + 'A') : *b;
		if (ca != cb) {
			return false;
		}
		a++;
		b++;
	}
	return *a == *b;
}
