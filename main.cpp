#include "Center.h"

// main: start of the program: with 2 file names on the command line it runs silent, otherwise it opens the menu
int main(int argc, char* argv[]) {
	Center center;

	if (argc == 3) {
		return center.Simulate(argv[1], argv[2], SILENT_MODE) ? 0 : 1;
	}

	center.Run();
	return 0;
}
