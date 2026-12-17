#include "Bay.h"

// Bay: make a new bay with its ID, type and capacity (a wash bay can take more than one car)
Bay::Bay(int id, UnitType type, int capacity) {
	this->id = id;
	this->type = type;
	this->capacity = (capacity > 0) ? capacity : 1;
	occupied = 0;
	busyTime = 0;
	carsServed = 0;
}

// GetID: returns the bay number
int Bay::GetID() const {
	return id;
}

// GetType: returns the bay type
UnitType Bay::GetType() const {
	return type;
}

// GetCapacity: how many cars the bay can hold
int Bay::GetCapacity() const {
	return capacity;
}

// GetOccupied: how many cars are in it now
int Bay::GetOccupied() const {
	return occupied;
}

// GetRemainingCapacity: how many more cars fit
int Bay::GetRemainingCapacity() const {
	return capacity - occupied;
}

// GetBusyTime: how long the bay has been working
int Bay::GetBusyTime() const {
	return busyTime;
}

// GetCarsServed: how many cars have used the bay
int Bay::GetCarsServed() const {
	return carsServed;
}

// IsAvailable: is there a free place?
bool Bay::IsAvailable() const {
	return occupied < capacity;
}

// Occupy: a car enters the bay
bool Bay::Occupy(int duration) {
	if (!IsAvailable()) {
		return false;
	}

	occupied++;
	carsServed++;
	busyTime += duration;
	return true;
}

// Release: a car leaves the bay
void Bay::Release() {
	if (occupied > 0) {
		occupied--;
	}
}

// PrintID: print the bay name, like MB3
void Bay::PrintID(ostream& out) const {
	switch (type) {
		case DU:
			out << "D";
			break;
		case MU:
			out << "MB";
			break;
		case EU:
			out << "EB";
			break;
		case WU:
			out << "WB";
			break;
		case RU:
			out << "RB";
			break;
		default:
			break;
	}
	out << id;
}

// Print: print the name, and for a wash bay also the free places left
void Bay::Print(ostream& out) const {
	PrintID(out);
	if (type == WU) {
		out << "(cap " << GetRemainingCapacity() << ")";
	}
}

// operator<<: so we can write cout << bay
ostream& operator<<(ostream& out, const Bay* bay) {
	bay->Print(out);
	return out;
}
