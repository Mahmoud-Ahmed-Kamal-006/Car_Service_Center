#pragma once
#include "LinkedQueue.h"

template <typename T>
// RemovableQueue: a normal queue, but we can remove a car from the middle (LATE)
class RemovableQueue : public LinkedQueue<T> {
public:
	bool RemoveAt(int index, T& item) {
		if (index < 0 || index >= this->count) {
			return false;
		}

		if (index == 0) {
			return this->dequeue(item);
		}

		Node<T>* prev = this->frontPtr;
		for (int i = 0; i < index - 1; i++) {
			prev = prev->getNext();
		}

		Node<T>* target = prev->getNext();
		item = target->getItem();
		prev->setNext(target->getNext());

		if (target == this->backPtr) {
			this->backPtr = prev;
		}

		delete target;
		this->count--;
		return true;
	}
};
