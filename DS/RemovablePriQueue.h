#pragma once
#include "priQueue.h"

template <typename T>
// RemovablePriQueue: a priQueue, but we can remove a car from the middle (ERLY)
class RemovablePriQueue : public priQueue<T> {
public:
	bool GetAt(int index, T& item) const {
		if (index < 0 || index >= this->count) {
			return false;
		}

		priNode<T>* ptr = this->head;
		for (int i = 0; i < index; i++) {
			ptr = ptr->getNext();
		}

		int pri;
		item = ptr->getItem(pri);
		return true;
	}

	bool RemoveAt(int index, T& item, int& pri) {
		if (index < 0 || index >= this->count) {
			return false;
		}

		if (index == 0) {
			return this->dequeue(item, pri);
		}

		priNode<T>* prev = this->head;
		for (int i = 0; i < index - 1; i++) {
			prev = prev->getNext();
		}

		priNode<T>* target = prev->getNext();
		item = target->getItem(pri);
		prev->setNext(target->getNext());

		delete target;
		this->count--;
		return true;
	}
};
