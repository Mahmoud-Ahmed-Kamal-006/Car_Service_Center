#pragma once
#include "DEFS.h"
#include "Car.h"
#include "Bay.h"
#include <iostream>
using namespace std;

// Statistics: collects the numbers written at the end of the output file
class Statistics {
private:
	int totalCars;
	int simulationTime;

	int finishedCars;
	int cancelledCars;
	int rescheduledCars;
	int rescheduleEvents;

	long long sumTW;
	long long sumTS;

	int ssFinished;
	long long ssSumTW;
	int fsFinished;
	long long fsSumTW;

	int kindFinished[REMOTE_CAR + 1];
	long long kindSumTW[REMOTE_CAR + 1];
	bool bonusUsed;

	long long bayBusyTime[UNIT_TYPES_COUNT];
	long long baySlots[UNIT_TYPES_COUNT];

	static double Percent(double part, double whole);
	static double Average(long long sum, int count);

public:
	Statistics();

	void Reset();
	void SetTotalCars(int count);
	void SetSimulationTime(int time);
	void SetBonusUsed(bool used);

	void RecordFinished(const Car* car);
	void RecordCancelled(const Car* car);
	void RecordReschedule(const Car* car);
	void RecordBay(const Bay* bay);

	int GetFinishedCars() const;
	int GetCancelledCars() const;
	double GetAvgTW() const;
	double GetAvgTS() const;
	double GetBayUtilization(UnitType type) const;

	void Print(ostream& out) const;
};
