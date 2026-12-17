#include "DSTester.h"
#include "DS/VipWaitQueue.h"
#include "LineParser.h"

// TestLinkedQueue: test: LinkedQueue gives items back in order (first in, first out)
bool DSTester::TestLinkedQueue() {
	Car a(1, 1, 1, 1), b(2, 1, 1, 1), c(3, 1, 1, 1);
	LinkedQueue<Car*> q;
	q.enqueue(&a);
	q.enqueue(&b);
	q.enqueue(&c);

	Car* x;
	bool ok = q.GetCount() == 3;
	ok = ok && q.dequeue(x) && x == &a;
	ok = ok && q.dequeue(x) && x == &b;
	ok = ok && q.GetCount() == 1;
	ok = ok && q.dequeue(x) && x == &c;
	ok = ok && q.isEmpty() && q.GetCount() == 0 && !q.dequeue(x);

	q.enqueue(&b);
	ok = ok && q.peek(x) && x == &b && q.GetCount() == 1;
	return ok;
}

// TestPriQueue: test: priQueue gives the highest priority first
bool DSTester::TestPriQueue() {
	Car a(1, 5, 5, 1), b(2, 2, 2, 1), c(3, 5, 5, 1), d(4, 9, 9, 1);
	priQueue<Car*> q;
	q.enqueue(&a, -a.GetVT());
	q.enqueue(&b, -b.GetVT());
	q.enqueue(&c, -c.GetVT());
	q.enqueue(&d, -d.GetVT());

	Car* x;
	int p;
	bool ok = q.GetCount() == 4;
	ok = ok && q.dequeue(x, p) && x == &b;
	ok = ok && q.dequeue(x, p) && x == &a;
	ok = ok && q.dequeue(x, p) && x == &c;
	ok = ok && q.dequeue(x, p) && x == &d;
	ok = ok && q.isEmpty() && q.GetCount() == 0;
	return ok;
}

// TestRemovableQueue: test: we can remove a car from the middle of LATE
bool DSTester::TestRemovableQueue() {
	Car c1(1, 1, 1, 1), c2(2, 1, 1, 1), c3(3, 1, 1, 1), c4(4, 1, 1, 1), c5(5, 1, 1, 1);
	RemovableQueue<Car*> q;
	q.enqueue(&c1);
	q.enqueue(&c2);
	q.enqueue(&c3);
	q.enqueue(&c4);

	Car* x;
	bool ok = q.RemoveAt(1, x) && x == &c2 && q.GetCount() == 3;
	ok = ok && q.RemoveAt(2, x) && x == &c4 && q.GetCount() == 2;
	ok = ok && !q.RemoveAt(5, x) && !q.RemoveAt(-1, x);

	q.enqueue(&c5);
	ok = ok && q.RemoveAt(0, x) && x == &c1;
	ok = ok && q.dequeue(x) && x == &c3;
	ok = ok && q.dequeue(x) && x == &c5;
	ok = ok && q.isEmpty() && q.GetCount() == 0;
	return ok;
}

// TestRemovablePriQueue: test: we can remove a car from the middle of ERLY and the order stays right
bool DSTester::TestRemovablePriQueue() {
	Car a(1, 1, 10, 1), b(2, 1, 20, 1), c(3, 1, 30, 1);
	RemovablePriQueue<Car*> q;
	q.enqueue(&c, -c.GetPT());
	q.enqueue(&a, -a.GetPT());
	q.enqueue(&b, -b.GetPT());

	Car* x;
	int p;
	bool ok = q.GetAt(1, x) && x == &b && q.GetCount() == 3 && !q.GetAt(3, x);
	ok = ok && q.RemoveAt(1, x, p) && x == &b && p == -20 && q.GetCount() == 2;
	ok = ok && q.dequeue(x, p) && x == &a;
	ok = ok && q.dequeue(x, p) && x == &c;
	ok = ok && q.isEmpty() && !q.RemoveAt(0, x, p);
	return ok;
}

// TestWaitQueue: test: the total waiting time is correct
bool DSTester::TestWaitQueue() {
	Car a(1, 1, 1, 1), b(2, 1, 1, 1);
	a.AddService(MU, 4);
	b.AddService(MU, 7);

	WaitQueue q;
	q.enqueue(&a);
	q.enqueue(&b);

	Car* x;
	bool ok = q.GetTotalServiceTime() == 11 && q.GetCount() == 2;
	ok = ok && q.dequeue(x) && x == &a && q.GetTotalServiceTime() == 7;
	ok = ok && q.dequeue(x) && q.GetTotalServiceTime() == 0 && q.isEmpty();
	return ok;
}

// TestServiceList: test: SS keeps the order and FS can change it
bool DSTester::TestServiceList() {
	Car car(1, 1, 1, 1);
	car.AddService(MU, 3);
	car.AddService(EU, 5);
	car.AddService(WU, 2);

	bool ok = car.GetPendingServicesCount() == 3 && car.GetPendingServicesDuration() == 10;
	ok = ok && car.GetNextServiceType() == MU;

	car.SetSeqType(SS);
	ok = ok && !car.SelectNextService(WU);

	car.SetSeqType(FS);
	ok = ok && car.SelectNextService(WU);
	ok = ok && car.GetNextServiceType() == WU && car.GetNextServiceDuration() == 2;
	ok = ok && !car.SelectNextService(DU);

	car.AddService(MU, 1);
	ok = ok && car.GetPendingServicesCount() == 4 && car.GetPendingServicesDuration() == 11;

	Bay bay(1, WU, 2);
	ok = ok && car.StartService(&bay, 10) && car.GetOpEndTime() == 12;
	ok = ok && car.EndService() == &bay && car.GetTS() == 2;
	ok = ok && car.GetNextServiceType() == MU && car.GetPendingServicesCount() == 3;
	return ok;
}

// TestWashBay: test: a wash bay only holds a set number of cars
bool DSTester::TestWashBay() {
	Bay wash(1, WU, 3), mech(1, MU);

	bool ok = wash.Occupy(4) && wash.Occupy(4) && wash.Occupy(4);
	ok = ok && !wash.IsAvailable() && !wash.Occupy(4);
	wash.Release();
	ok = ok && wash.IsAvailable() && wash.GetRemainingCapacity() == 1;

	ok = ok && mech.Occupy(4) && !mech.IsAvailable() && !mech.Occupy(4);
	mech.Release();
	ok = ok && mech.IsAvailable();
	ok = ok && mech.GetCarsServed() == 1 && mech.GetBusyTime() == 4;
	return ok;
}

// TestCarTimes: test: FT = VT + TW + TS
bool DSTester::TestCarTimes() {
	Car car(7, 10, 12, 3);
	Bay diag(1, DU), mech(1, MU);

	car.StartDiagnosis(&diag, 11, 3);
	bool ok = car.GetStatus() == DIAG && car.GetOpEndTime() == 14 && car.EndDiagnosis() == &diag;

	car.AddService(MU, 4);
	ok = ok && car.StartService(&mech, 15) && car.GetStatus() == SERV;
	ok = ok && car.EndService() == &mech;

	car.Finish(19);
	ok = ok && car.GetFT() == 19 && car.GetTS() == 4 && car.GetTW() == 5;
	ok = ok && car.GetStatus() == FNSH;

	Car other(8, 1, 1, 1);
	other.Cancel(33);
	ok = ok && other.GetCT() == 33 && other.GetFT() == 33 && other.GetTW() == 32;
	ok = ok && other.GetTS() == 0 && other.GetStatus() == CNCL;
	return ok;
}

// TestNoCopy: test: the same car moves between lists without being copied
bool DSTester::TestNoCopy() {
	Car* car = new Car(99, 1, 1, 1);
	Car* original = car;

	priQueue<Car*> idle;
	RemovableQueue<Car*> late;
	LinkedQueue<Car*> redy;
	priQueue<Car*> fnsh;
	int p;

	idle.enqueue(car, -car->GetVT());
	idle.dequeue(car, p);
	late.enqueue(car);
	late.dequeue(car);
	redy.enqueue(car);
	redy.dequeue(car);
	fnsh.enqueue(car, 5);
	fnsh.dequeue(car, p);

	bool ok = (car == original);
	delete car;
	return ok;
}

// TestVipWaitQueue: test: the highest VIP level is served first
bool DSTester::TestVipWaitQueue() {
	Car low(1, 5, 5, 1), high(2, 9, 9, 1), highEarly(3, 8, 8, 1);
	low.MakeVIP(1);
	high.MakeVIP(5);
	highEarly.MakeVIP(5);
	low.AddService(MU, 3);
	high.AddService(MU, 4);
	highEarly.AddService(MU, 6);

	VipWaitQueue q;
	q.enqueue(&low);
	q.enqueue(&high);
	q.enqueue(&highEarly);

	Car* x;
	bool ok = q.GetTotalServiceTime() == 13 && q.GetCount() == 3;
	ok = ok && q.dequeue(x) && x == &highEarly && q.GetTotalServiceTime() == 7;
	ok = ok && q.dequeue(x) && x == &high;
	ok = ok && q.dequeue(x) && x == &low && q.GetTotalServiceTime() == 0 && q.isEmpty();
	return ok;
}

// TestLineParser: test: reading numbers and words from a line
bool DSTester::TestLineParser() {
	LineParser p("  12 C190 7 3 vip 4  ");
	int vt = 0, id = 0, pt = 0, dd = 0, tier = 0;
	char word[16];

	bool ok = p.ReadInt(vt) && p.ReadCarID(id) && p.ReadInt(pt) && p.ReadInt(dd);
	ok = ok && vt == 12 && id == 190 && pt == 7 && dd == 3;
	ok = ok && p.ReadWord(word, 16) && LineParser::SameWord(word, "VIP");
	ok = ok && p.NextIsNumber() && p.ReadInt(tier) && tier == 4 && p.AtEnd();

	LineParser q("COMBO");
	ok = ok && q.ReadWord(word, 16) && LineParser::SameWord(word, "COMBO") && !q.ReadInt(tier);
	return ok;
}

// TestComboCar: test: a COMBO car holds an MB and an EB for the same time
bool DSTester::TestComboCar() {
	Car car(5, 1, 1, 2);
	car.MakeCombo(6);
	car.AddService(MU, car.GetComboDuration());

	Bay mb(1, MU), eb(1, EU);
	car.StartCombo(&mb, &eb, 10);
	bool ok = car.GetOpEndTime() == 16 && car.GetStatus() == SERV;
	ok = ok && car.EndService() == &mb && car.TakeSecondBay() == &eb && car.TakeSecondBay() == nullptr;
	ok = ok && car.GetTS() == 6 && !car.HasPendingServices();
	return ok;
}

// RunAll: run all the tests and print the result
void DSTester::RunAll(const UI& ui) {
	int passed = 0;
	int total = 12;

	ui.PrintTestTitle();

	bool r1 = TestLinkedQueue();
	ui.PrintTestResult("LinkedQueue: FIFO order and count", r1);

	bool r2 = TestPriQueue();
	ui.PrintTestResult("priQueue: priority order, FIFO for equal priority", r2);

	bool r3 = TestRemovableQueue();
	ui.PrintTestResult("RemovableQueue: RemoveAt front/middle/back (LATE)", r3);

	bool r4 = TestRemovablePriQueue();
	ui.PrintTestResult("RemovablePriQueue: GetAt / RemoveAt keep order (ERLY)", r4);

	bool r5 = TestWaitQueue();
	ui.PrintTestResult("WaitQueue: total waiting service time", r5);

	bool r6 = TestServiceList();
	ui.PrintTestResult("ServiceList: SS order and FS reordering", r6);

	bool r7 = TestWashBay();
	ui.PrintTestResult("Bay: wash bay capacity", r7);

	bool r8 = TestCarTimes();
	ui.PrintTestResult("Car: FT = VT + TW + TS, cancelled car FT = CT", r8);

	bool r9 = TestNoCopy();
	ui.PrintTestResult("Same car pointer moves through IDLE->LATE->REDY->FNSH", r9);

	bool r10 = TestVipWaitQueue();
	ui.PrintTestResult("Bonus VipWaitQueue: tier, then PT order; total service time", r10);

	bool r11 = TestLineParser();
	ui.PrintTestResult("Bonus LineParser: numbers, C-prefixed IDs, optional tags", r11);

	bool r12 = TestComboCar();
	ui.PrintTestResult("Bonus COMBO car: MB and EB held for the same time", r12);

	passed = r1 + r2 + r3 + r4 + r5 + r6 + r7 + r8 + r9 + r10 + r11 + r12;
	ui.PrintTestSummary(passed, total);
}
