#pragma once
#include "LinkedQueue.h"
#include "../Car.h"

// WaitQueue: a waiting queue that also knows the total service time of its cars
class WaitQueue : public LinkedQueue<Car*> {
private:
	int totalServiceTime;

public:
	WaitQueue()
		: totalServiceTime(0) {
	}

	bool enqueue(Car* const& car) {
		totalServiceTime += car->GetNextServiceDuration();
		return LinkedQueue<Car*>::enqueue(car);
	}

	bool dequeue(Car*& car) {
		if (!LinkedQueue<Car*>::dequeue(car)) {
			return false;
		}
		totalServiceTime -= car->GetNextServiceDuration();
		return true;
	}

	int GetTotalServiceTime() const {
		return totalServiceTime;
	}
};
