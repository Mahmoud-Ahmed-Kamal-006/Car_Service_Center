#pragma once
#include "DEFS.h"
#include "Car.h"
#include "Bay.h"
#include "Statistics.h"
#include "DS/LinkedQueue.h"
#include "DS/priQueue.h"
#include "DS/RemovableQueue.h"
#include "DS/RemovablePriQueue.h"
#include "DS/WaitQueue.h"
#include "DS/VipWaitQueue.h"

// UI: everything printed on the screen and read from the user
class UI {
private:
	void PrintHeader(const char* title, char lineChar) const;

public:
	int ReadMenuChoice() const;
	bool ReadFileName(const char* prompt, char* buffer, int size) const;
	void WaitForNextStep() const;

	void PrintWelcome() const;
	void PrintInputFileError(const char* fileName) const;
	void PrintSilentStart() const;
	void PrintSilentEnd(const char* outputFile, bool done) const;

	void PrintTimestep(int time,
		const priQueue<Car*>& idleList,
		const RemovablePriQueue<Car*>& erlyList,
		const RemovableQueue<Car*>& lateList,
		const LinkedQueue<Car*>& redyList,
		const LinkedQueue<Bay*> freeBays[],
		const priQueue<Car*>& diagList,
		const WaitQueue waitLists[],
		const priQueue<Car*>& servList,
		const priQueue<Car*>& cnclList,
		const priQueue<Car*>& fnshList) const;

	void PrintBonusLists(const priQueue<Car*>& vipRedyList,
		const VipWaitQueue vipWaitLists[],
		const LinkedQueue<Car*>& comboWaitList,
		const LinkedQueue<Car*>& rmotList,
		const LinkedQueue<Bay*>& freeRescueBays,
		const priQueue<Car*>& rescueList) const;

	void PrintSimulationEnd(const Statistics& stats, const char* outputFile, bool done) const;

	void PrintTestTitle() const;
	void PrintTestResult(const char* testName, bool passed) const;
	void PrintTestSummary(int passed, int total) const;
};
