#pragma once
#include <cstdlib>
#include <ctime>

// Random: random numbers
class Random {
public:
	static void Seed() {
		srand((unsigned int)time(nullptr));
	}

	static int Int(int low, int high) {
		if (high <= low) {
			return low;
		}
		return low + rand() % (high - low + 1);
	}

	static bool Chance(int percent) {
		return Int(1, 100) <= percent;
	}
};
