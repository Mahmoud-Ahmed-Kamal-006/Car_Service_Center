#pragma once
#include "DEFS.h"
#include <iostream>
using namespace std;

// Bay: a work place (diagnosis, MB, EB, WB or RB)
class Bay {
private:
	int id;
	UnitType type;
	int capacity;
	int occupied;
	int busyTime;
	int carsServed;

public:
	Bay(int id, UnitType type, int capacity = 1);

	int GetID() const;
	UnitType GetType() const;
	int GetCapacity() const;
	int GetOccupied() const;
	int GetRemainingCapacity() const;
	int GetBusyTime() const;
	int GetCarsServed() const;
	bool IsAvailable() const;

	bool Occupy(int duration);
	void Release();

	void PrintID(ostream& out) const;
	void Print(ostream& out) const;
};

ostream& operator<<(ostream& out, const Bay* bay);
