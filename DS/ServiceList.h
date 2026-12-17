#pragma once
#include "LinkedQueue.h"
#include "../Service.h"

// ServiceList: the list of services of one car
class ServiceList : public LinkedQueue<Service*> {
public:
	~ServiceList() {
		Service* s;
		while (dequeue(s)) {
			delete s;
		}
	}

	void AddService(UnitType type, int duration) {
		enqueue(new Service(type, duration));
	}

	int TotalDuration() const {
		int total = 0;
		for (Node<Service*>* p = frontPtr; p; p = p->getNext()) {
			total += p->getItem()->GetDuration();
		}
		return total;
	}

	bool HasType(UnitType type) const {
		for (Node<Service*>* p = frontPtr; p; p = p->getNext()) {
			if (p->getItem()->GetType() == type) {
				return true;
			}
		}
		return false;
	}

	bool MoveTypeToFront(UnitType type) {
		if (isEmpty()) {
			return false;
		}
		if (frontPtr->getItem()->GetType() == type) {
			return true;
		}

		Node<Service*>* prev = frontPtr;
		while (prev->getNext() && prev->getNext()->getItem()->GetType() != type) {
			prev = prev->getNext();
		}

		Node<Service*>* target = prev->getNext();
		if (!target) {
			return false;
		}

		prev->setNext(target->getNext());
		if (target == backPtr) {
			backPtr = prev;
		}

		target->setNext(frontPtr);
		frontPtr = target;
		return true;
	}
};
