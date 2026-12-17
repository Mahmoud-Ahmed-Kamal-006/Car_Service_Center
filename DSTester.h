#pragma once
#include "UI.h"

// DSTester: small tests to make sure the lists work correctly
class DSTester {
private:
	static bool TestLinkedQueue();
	static bool TestPriQueue();
	static bool TestRemovableQueue();
	static bool TestRemovablePriQueue();
	static bool TestWaitQueue();
	static bool TestServiceList();
	static bool TestWashBay();
	static bool TestCarTimes();
	static bool TestNoCopy();
	static bool TestVipWaitQueue();
	static bool TestLineParser();
	static bool TestComboCar();

public:
	static void RunAll(const UI& ui);
};
