#pragma once
#include "priQueue.h"
#include "../Car.h"

// VipWaitQueue: Bonus: VIP waiting list, highest level first
class VipWaitQueue : public priQueue<Car*> {
private:
	int totalServiceTime;

public:
	VipWaitQueue()
		: totalServiceTime(0) {
	}

	void enqueue(Car* const& car) {
		totalServiceTime += car->GetNextServiceDuration();
		priQueue<Car*>::enqueue(car, car->GetVipPriority());
	}

	bool dequeue(Car*& car) {
		int pri;
		if (!priQueue<Car*>::dequeue(car, pri)) {
			return false;
		}
		totalServiceTime -= car->GetNextServiceDuration();
		return true;
	}

	int GetTotalServiceTime() const {
		return totalServiceTime;
	}
};
