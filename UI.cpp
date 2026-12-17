#include "UI.h"

// ReadMenuChoice: print the menu and read what the user picks
int UI::ReadMenuChoice() const {
	int choice = 0;

	while (true) {
		cout << "\nSelect program mode:\n";
		cout << "  1) Interactive mode  (print each timestep, press ENTER to continue)\n";
		cout << "  2) Step-by-step mode (print each timestep without stopping)\n";
		cout << "  3) Silent mode       (produce the output file only)\n";
		cout << "  4) Run data structure tests\n";
		cout << "  5) Exit\n";
		cout << "Your choice: ";

		if (cin >> choice && choice >= 1 && choice <= 5) {
			break;
		}

		if (cin.eof()) {
			return 5;
		}

		cin.clear();
		cin.ignore(10000, '\n');
		cout << "Invalid choice, try again.\n";
	}

	cin.ignore(10000, '\n');
	return choice;
}

// ReadFileName: read a file name from the user
bool UI::ReadFileName(const char* prompt, char* buffer, int size) const {
	while (true) {
		cout << prompt;
		cin.getline(buffer, size);

		if (cin.eof() && buffer[0] == '\0') {
			return false;
		}
		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "File name is too long, try again.\n";
			continue;
		}

		int len = 0;
		while (buffer[len] != '\0') {
			len++;
		}
		while (len > 0 && (buffer[len - 1] == ' ' || buffer[len - 1] == '\r' || buffer[len - 1] == '\t')) {
			buffer[--len] = '\0';
		}

		if (len > 0) {
			return true;
		}
	}
}

// WaitForNextStep: wait for the user to press Enter
void UI::WaitForNextStep() const {
	cout << "PRESS ENTER TO MOVE TO NEXT STEP !";
	cin.get();
}

// PrintHeader: print a title between lines
void UI::PrintHeader(const char* title, char lineChar) const {
	for (int i = 0; i < 15; i++) {
		cout << lineChar;
	}

	cout << "  " << title << "  ";

	for (int i = 0; i < 15; i++) {
		cout << lineChar;
	}

	cout << "\n";
}

// PrintWelcome: the welcome message
void UI::PrintWelcome() const {
	cout << "=====================================================\n";
	cout << "       Smart Car Service & Repair Center\n";
	cout << "       CMPS103 Project - Phase 2\n";
	cout << "=====================================================\n";
}

// PrintInputFileError: the file is missing or has a mistake
void UI::PrintInputFileError(const char* fileName) const {
	cout << "\nCould not load \"" << fileName << "\": the file is missing or its format is wrong.\n";
}

// PrintSilentStart: message at the start of silent mode
void UI::PrintSilentStart() const {
	cout << "Simulation Starts in Silent mode ...\n";
}

// PrintSilentEnd: message at the end of silent mode
void UI::PrintSilentEnd(const char* outputFile, bool done) const {
	if (done) {
		cout << "Simulation ends, Output file created (" << outputFile << ")\n";
	}
	else {
		cout << "Simulation ends, but the output file \"" << outputFile << "\" could not be created\n";
	}
}

// PrintTimestep: print the timestep screen: all the lists
void UI::PrintTimestep(int time,
	const priQueue<Car*>& idleList,
	const RemovablePriQueue<Car*>& erlyList,
	const RemovableQueue<Car*>& lateList,
	const LinkedQueue<Car*>& redyList,
	const LinkedQueue<Bay*> freeBays[],
	const priQueue<Car*>& diagList,
	const WaitQueue waitLists[],
	const priQueue<Car*>& servList,
	const priQueue<Car*>& cnclList,
	const priQueue<Car*>& fnshList) const {
	cout << "\nCurrent Timestep:" << time << "\n";

	PrintHeader("IDLE Cars [CarID, VT, PT]", '=');
	cout << idleList.GetCount() << " cars: ";
	idleList.Print(" ", 15);
	if (idleList.GetCount() > 15) {
		cout << " ..... and so on";
	}
	cout << "\n\n";

	PrintHeader("ERLY & LATE & REDY Cars [CarID, VT, PT]", '=');
	cout << erlyList.GetCount() << " ERLY: ";
	erlyList.Print();
	cout << "\n";
	cout << lateList.GetCount() << " LATE: ";
	lateList.Print();
	cout << "\n";
	cout << redyList.GetCount() << " REDY: ";
	redyList.Print();
	cout << "\n\n";

	PrintHeader("Free Diagnosis Bays IDs", '-');
	cout << freeBays[DU].GetCount() << " Diag Bays: ";
	freeBays[DU].Print(", ");
	cout << "\n\n";

	PrintHeader("DIAG Cars [CarID, Diag Bay ID]", '=');
	cout << diagList.GetCount() << " Cars in Diag: ";
	diagList.Print();
	cout << "\n\n";

	PrintHeader("Cars waiting for Service [CarID, next Serv Time]", '=');
	cout << waitLists[MU].GetCount() << " MB cars waiting: ";
	waitLists[MU].Print();
	cout << "\n";
	cout << waitLists[EU].GetCount() << " EB cars waiting: ";
	waitLists[EU].Print();
	cout << "\n";
	cout << waitLists[WU].GetCount() << " WB cars waiting: ";
	waitLists[WU].Print();
	cout << "\n\n";

	PrintHeader("Free Bays IDs", '-');
	cout << freeBays[MU].GetCount() << " MB free: ";
	freeBays[MU].Print(", ");
	cout << "\n";
	cout << freeBays[EU].GetCount() << " EB free: ";
	freeBays[EU].Print(", ");
	cout << "\n";
	cout << freeBays[WU].GetCount() << " WB free: ";
	freeBays[WU].Print(", ");
	cout << "\n\n";

	PrintHeader("In-Service Cars [CarID, Bay ID]", '=');
	cout << servList.GetCount() << " Cars in Serv: ";
	servList.Print();
	cout << "\n\n";

	PrintHeader("CNCL Cars [CarID, CancelTime]", '=');
	cout << cnclList.GetCount() << " cancelled: ";
	cnclList.Print();
	cout << "\n\n";

	PrintHeader("FNSH Cars [CarID, FinishTime]", '=');
	cout << fnshList.GetCount() << " DONE: ";
	fnshList.Print();
	cout << "\n";
}

// PrintBonusLists: print the bonus lists
void UI::PrintBonusLists(const priQueue<Car*>& vipRedyList,
	const VipWaitQueue vipWaitLists[],
	const LinkedQueue<Car*>& comboWaitList,
	const LinkedQueue<Car*>& rmotList,
	const LinkedQueue<Bay*>& freeRescueBays,
	const priQueue<Car*>& rescueList) const {
	cout << "\n";
	PrintHeader("BONUS: VIP REDY Cars [CarID, VT, PT]", '=');
	cout << vipRedyList.GetCount() << " VIP REDY: ";
	vipRedyList.Print();
	cout << "\n\n";

	PrintHeader("BONUS: VIP Cars waiting for Service [CarID, next Serv Time]", '=');
	cout << vipWaitLists[MU].GetCount() << " VIP MB waiting: ";
	vipWaitLists[MU].Print();
	cout << "\n";
	cout << vipWaitLists[EU].GetCount() << " VIP EB waiting: ";
	vipWaitLists[EU].Print();
	cout << "\n";
	cout << vipWaitLists[WU].GetCount() << " VIP WB waiting: ";
	vipWaitLists[WU].Print();
	cout << "\n\n";

	PrintHeader("BONUS: COMBO Cars waiting for MB + EB [CarID, Combo Time]", '=');
	cout << comboWaitList.GetCount() << " COMBO waiting: ";
	comboWaitList.Print();
	cout << "\n\n";

	PrintHeader("BONUS: RMOT Cars [CarID, Distance]", '=');
	cout << rmotList.GetCount() << " RMOT: ";
	rmotList.Print();
	cout << "\n";
	cout << freeRescueBays.GetCount() << " RB free: ";
	freeRescueBays.Print(", ");
	cout << "\n";
	cout << rescueList.GetCount() << " Cars in Rescue [CarID, RB ID]: ";
	rescueList.Print();
	cout << "\n";
}

// PrintSimulationEnd: print the statistics at the end
void UI::PrintSimulationEnd(const Statistics& stats, const char* outputFile, bool done) const {
	cout << "\n";
	stats.Print(cout);

	if (done) {
		cout << "Simulation ends, Output file created (" << outputFile << ")\n";
	}
	else {
		cout << "Simulation ends, but the output file \"" << outputFile << "\" could not be created\n";
	}
}

// PrintTestTitle: title for the tests
void UI::PrintTestTitle() const {
	cout << "\n---- Data structure tests ----\n";
}

// PrintTestResult: print the result of one test (PASS or FAIL)
void UI::PrintTestResult(const char* testName, bool passed) const {
	if (passed) {
		cout << "  [PASS] " << testName << "\n";
	}
	else {
		cout << "  [FAIL] " << testName << "\n";
	}
}

// PrintTestSummary: print how many tests passed
void UI::PrintTestSummary(int passed, int total) const {
	cout << "\n"
		 << passed << " / " << total << " tests passed\n";
}
