#pragma once
#include "DEFS.h"
#include <iostream>
using namespace std;

// Service: one service: its type and how long it takes
class Service {
private:
	UnitType type;
	int duration;

public:
	Service(UnitType type, int duration);

	UnitType GetType() const;
	int GetDuration() const;

	void Print(ostream& out) const;
};

ostream& operator<<(ostream& out, const Service* service);
