#include "Center.h"
#include "Random.h"
#include "DSTester.h"

// Center: start the center empty, with every number at zero
Center::Center() {
	currentTime = 0;
	totalCars = 0;
	pCancel = 0;
	pResc = 0;
	rbSpeed = DEFAULT_RB_SPEED;
	hasBonus = false;
	idleNonLate = 0;
	onTimeEntered = 0;
	onTimeArrivedNow = 0;

	for (int type = DU; type < UNIT_TYPES_COUNT; type++) {
		numBays[type] = 0;
	}
}

// ~Center: when the program ends, delete all cars and bays from memory
Center::~Center() {
	Clear();
}

// CreateBays: create the bays (work places) of each type: D, MB, EB, WB and RB
void Center::CreateBays(int diagBays, int mbBays, int ebBays, int wbBays, int wbCapacity, int rescueBays) {
	numBays[DU] = diagBays;
	numBays[MU] = mbBays;
	numBays[EU] = ebBays;
	numBays[WU] = wbBays;
	numBays[RU] = rescueBays;

	for (int i = 1; i <= diagBays; i++) {
		freeBays[DU].enqueue(new Bay(i, DU));
	}

	for (int i = 1; i <= mbBays; i++) {
		freeBays[MU].enqueue(new Bay(i, MU));
	}

	for (int i = 1; i <= ebBays; i++) {
		freeBays[EU].enqueue(new Bay(i, EU));
	}

	for (int i = 1; i <= wbBays; i++) {
		freeBays[WU].enqueue(new Bay(i, WU, wbCapacity));
	}

	for (int i = 1; i <= rescueBays; i++) {
		freeBays[RU].enqueue(new Bay(i, RU));
	}
}

// ReadNextLine: read the next line of the file and skip empty lines
bool Center::ReadNextLine(ifstream& in, char* line, int size) const {
	while (in.getline(line, size)) {
		LineParser parser(line);
		if (!parser.AtEnd()) {
			return true;
		}
	}
	return false;
}

// ReadBonusTag: if a car line ends with an extra word (VIP, COMBO or REMOTE), read it here
bool Center::ReadBonusTag(LineParser& parser, Car* car) const {
	char word[WORD_LEN];
	if (!parser.ReadWord(word, WORD_LEN)) {
		return true;
	}

	int value;
	if (LineParser::SameWord(word, "VIP")) {
		if (!parser.ReadInt(value)) {
			value = DEFAULT_VIP_TIER;
		}
		car->MakeVIP(value);
	}
	else if (LineParser::SameWord(word, "COMBO")) {
		if (!parser.ReadInt(value)) {
			value = DEFAULT_COMBO_TIME;
		}
		car->MakeCombo(value);
	}
	else if (LineParser::SameWord(word, "REMOTE")) {
		if (!parser.ReadInt(value)) {
			value = DEFAULT_REMOTE_KM;
		}
		car->MakeRemote(value);
	}
	else {
		return false;
	}

	return parser.AtEnd();
}

// CountsAsOnTime: check if this car counts as coming on time (not VIP, not remote, not late)
bool Center::CountsAsOnTime(const Car* car) const {
	return !car->IsVIP() && !car->IsRemote() && car->GetVT() <= car->GetPT();
}

// Clear: empty all the lists and delete everything so we can start again
void Center::Clear() {
	Car* car = nullptr;
	Bay* bay = nullptr;
	int pri;

	while (idleList.dequeue(car, pri)) {
		delete car;
	}
	while (erlyList.dequeue(car, pri)) {
		delete car;
	}
	while (lateList.dequeue(car)) {
		delete car;
	}
	while (redyList.dequeue(car)) {
		delete car;
	}

	while (diagList.dequeue(car, pri)) {
		ReturnBay(car->EndDiagnosis());
		delete car;
	}

	while (servList.dequeue(car, pri)) {
		ReturnBay(car->EndService());
		ReturnBay(car->TakeSecondBay());
		delete car;
	}

	while (rescueList.dequeue(car, pri)) {
		ReturnBay(car->EndService());
		delete car;
	}

	for (int type = MU; type <= WU; type++) {
		while (waitLists[type].dequeue(car)) {
			delete car;
		}
		while (vipWaitLists[type].dequeue(car)) {
			delete car;
		}
	}

	while (vipRedyList.dequeue(car, pri)) {
		delete car;
	}
	while (comboWaitList.dequeue(car)) {
		delete car;
	}
	while (rmotList.dequeue(car)) {
		delete car;
	}

	while (cnclList.dequeue(car, pri)) {
		delete car;
	}
	while (fnshList.dequeue(car, pri)) {
		delete car;
	}

	for (int type = DU; type < UNIT_TYPES_COUNT; type++) {
		while (freeBays[type].dequeue(bay)) {
			delete bay;
		}
		numBays[type] = 0;
	}

	totalCars = 0;
	currentTime = 0;
	pCancel = 0;
	pResc = 0;
	rbSpeed = DEFAULT_RB_SPEED;
	hasBonus = false;
	idleNonLate = 0;
	onTimeEntered = 0;
	onTimeArrivedNow = 0;
	stats.Reset();
}

// AddToIdle: put the car in IDLE (not arrived yet); the list is sorted by arrival time VT
void Center::AddToIdle(Car* car) {
	car->SetStatus(IDLE);
	idleList.enqueue(car, -car->GetVT());

	if (CountsAsOnTime(car)) {
		idleNonLate++;
	}
}

// MoveToErly: the car came before its appointment, so it goes to ERLY (sorted by appointment PT)
void Center::MoveToErly(Car* car) {
	car->SetStatus(ERLY);
	erlyList.enqueue(car, -car->GetPT());
}

// MoveToLate: the car came late, so it goes to LATE; we remember how many on-time cars entered REDY so far
void Center::MoveToLate(Car* car) {
	car->SetStatus(LATE);
	car->SetOnTimeRef(onTimeEntered);
	lateList.enqueue(car);
}

// MoveToRedy: the car is ready for diagnosis, so it goes to REDY
void Center::MoveToRedy(Car* car) {
	if (car->GetStatus() != LATE) {
		onTimeEntered++;
	}

	car->SetStatus(REDY);
	redyList.enqueue(car);
}

// MoveToDiag: give the car a diagnosis bay and work out when it will finish
void Center::MoveToDiag(Car* car, Bay* bay) {
	bay->Occupy(car->GetDD());
	car->StartDiagnosis(bay, currentTime, car->GetDD());
	diagList.enqueue(car, -car->GetOpEndTime());
}

// MoveToServ: the car enters a service bay; a wash bay that still has room goes back to the free list
void Center::MoveToServ(Car* car, Bay* bay) {
	car->StartService(bay, currentTime);
	bay->Occupy(car->GetOpEndTime() - currentTime);
	servList.enqueue(car, -car->GetOpEndTime());

	if (bay->IsAvailable()) {
		freeBays[bay->GetType()].enqueue(bay);
	}
}

// MoveToCancel: the car cancelled: save the cancel time and put it in CNCL
void Center::MoveToCancel(Car* car) {
	car->Cancel(currentTime);
	stats.RecordCancelled(car);
	cnclList.enqueue(car, car->GetCT());
}

// MoveToFinish: the car finished all its services: save FT and put it in FNSH
void Center::MoveToFinish(Car* car) {
	car->Finish(currentTime);
	stats.RecordFinished(car);
	fnshList.enqueue(car, car->GetFT());
}

// ReturnBay: give the bay back to its free list after the car leaves it
void Center::ReturnBay(Bay* bay) {
	if (!bay) {
		return;
	}

	// if the bay was full, it had left the free list, so we put it back
	// if it still had room (wash bay), it is already in the free list, so we do not add it again
	bool full = !bay->IsAvailable();
	bay->Release();

	if (full) {
		freeBays[bay->GetType()].enqueue(bay);
	}
}

// MoveToVipRedy: Bonus: a VIP car goes straight to VIP REDY, without ERLY or LATE
void Center::MoveToVipRedy(Car* car) {
	car->SetStatus(REDY);
	vipRedyList.enqueue(car, car->GetVipPriority());
}

// MoveToRmot: Bonus: a far-away car asked for help; it waits in RMOT until a rescue bay is free
void Center::MoveToRmot(Car* car) {
	car->SetStatus(RMOT);
	rmotList.enqueue(car);
}

// MoveToCombo: Bonus: a COMBO car takes an MB and an EB at the same time, for the same length of time
void Center::MoveToCombo(Car* car, Bay* mb, Bay* eb) {
	car->StartCombo(mb, eb, currentTime);
	int duration = car->GetOpEndTime() - currentTime;
	mb->Occupy(duration);
	eb->Occupy(duration);
	servList.enqueue(car, -car->GetOpEndTime());
}

// MoveToRescue: Bonus: the rescue bay drives to the car (travel = distance / speed), then repairs it
void Center::MoveToRescue(Car* car, Bay* rb) {
	int travel = (car->GetDistance() + rbSpeed - 1) / rbSpeed;
	if (travel < 1) {
		travel = 1;
	}

	car->StartRescue(rb, currentTime, travel);
	rb->Occupy(car->GetOpEndTime() - currentTime);
	rescueList.enqueue(car, -car->GetOpEndTime());
}

// LoadInputFile: read the input file: number of bays, chances, and all the cars; put the cars in IDLE
bool Center::LoadInputFile(const char* fileName) {
	ifstream in(fileName);
	if (!in.is_open()) {
		return false;
	}

	char line[LINE_LEN] = "";
	if (!ReadNextLine(in, line, LINE_LEN)) {
		return false;
	}

	// first line: number of bays of each type (and for the bonus: number of RBs and their speed)
	int nDU, nMU, nEU, nWU, nRU = 0;
	LineParser header(line);
	if (!header.ReadInt(nDU) || !header.ReadInt(nMU) || !header.ReadInt(nEU) || !header.ReadInt(nWU)) {
		return false;
	}
	if (header.ReadInt(nRU) && !header.ReadInt(rbSpeed)) {
		rbSpeed = DEFAULT_RB_SPEED;
	}
	if (!header.AtEnd()) {
		return false;
	}

	// then: wash bay capacity, chance to cancel, chance to reschedule, and number of cars
	int wbCap, m;
	if (!(in >> wbCap >> pCancel >> pResc >> m)) {
		return false;
	}

	// if the numbers are wrong, the file cannot be used
	if (nDU < 1 || nMU < 0 || nEU < 0 || nWU < 0 || nMU + nEU + nWU < 1 || m < 0) {
		return false;
	}
	if ((nWU > 0 && wbCap < 1) || nRU < 0 || rbSpeed < 1) {
		return false;
	}

	if (pCancel < 0) {
		pCancel = 0;
	}
	if (pCancel > 100) {
		pCancel = 100;
	}
	if (pResc < 0) {
		pResc = 0;
	}
	if (pResc > 100) {
		pResc = 100;
	}

	CreateBays(nDU, nMU, nEU, nWU, wbCap, nRU);
	hasBonus = (nRU > 0);

	// each line after that is a car: VT, ID, PT, DD (and maybe VIP, COMBO or REMOTE)
	for (int i = 0; i < m; i++) {
		int VT, id, PT, DD;
		bool ok = ReadNextLine(in, line, LINE_LEN);

		LineParser parser(line);
		ok = ok && parser.ReadInt(VT) && parser.ReadCarID(id) && parser.ReadInt(PT) && parser.ReadInt(DD);

		Car* car = ok ? new Car(id, VT, PT, DD) : nullptr;
		ok = ok && ReadBonusTag(parser, car);

		// a COMBO car needs an MB and an EB, a REMOTE car needs an RB
		if (ok && car->IsCombo() && (nMU < 1 || nEU < 1)) {
			ok = false;
		}
		if (ok && car->IsRemote() && nRU < 1) {
			ok = false;
		}

		if (!ok) {
			delete car;
			Clear();
			return false;
		}

		if (car->GetKind() != NORMAL_CAR) {
			hasBonus = true;
		}

		AddToIdle(car);
		totalCars++;
	}

	stats.SetTotalCars(totalCars);
	stats.SetBonusUsed(hasBonus);
	return true;
}

// MoveArrivedCars: every car that arrives at this timestep leaves IDLE and goes to ERLY, LATE or REDY
void Center::MoveArrivedCars() {
	Car* car = nullptr;
	int pri;
	onTimeArrivedNow = 0;

	while (idleList.peek(car, pri) && car->GetVT() <= currentTime) {
		idleList.dequeue(car, pri);

		if (CountsAsOnTime(car)) {
			idleNonLate--;
		}

		if (car->IsRemote()) {
			MoveToRmot(car);
		}
		else if (car->IsVIP()) {
			MoveToVipRedy(car);
		}
		else if (car->GetVT() < car->GetPT()) {
			MoveToErly(car);
		}
		else if (car->GetVT() > car->GetPT()) {
			MoveToLate(car);
		}
		else {
			onTimeArrivedNow++;
			MoveToRedy(car);
		}
	}
}

// MoveEarlyToReady: an early car goes to REDY when its appointment comes; if REDY is empty, take up to 3 early cars
void Center::MoveEarlyToReady() {
	Car* car = nullptr;
	int pri;

	// every car whose appointment has come goes to REDY
	while (erlyList.peek(car, pri) && car->GetPT() <= currentTime) {
		erlyList.dequeue(car, pri);
		MoveToRedy(car);
	}

	// if REDY is empty and nobody arrived on time now, let up to 3 early cars in
	if (redyList.isEmpty() && onTimeArrivedNow == 0) {
		for (int i = 0; i < MAX_EARLY_PULL && erlyList.dequeue(car, pri); i++) {
			MoveToRedy(car);
		}
	}
}

// MoveLateToReady: a late car must wait for 3 on-time cars to enter REDY; at most 2 late cars move per timestep
void Center::MoveLateToReady() {
	Car* car = nullptr;
	// if no more on-time cars will come, late cars do not have to wait
	bool noOnTime = (idleNonLate == 0 && erlyList.isEmpty());

	for (int moved = 0; moved < MAX_LATE_PER_STEP && lateList.peek(car); moved++) {
		// have 3 on-time cars entered REDY since this car arrived?
		bool waited = onTimeEntered - car->GetOnTimeRef() >= ON_TIME_BEFORE_LATE;
		if (!waited && !noOnTime) {
			break;
		}

		lateList.dequeue(car);
		MoveToRedy(car);
	}
}

// HandleLateCancellation: with chance Pcancel, a random car in LATE cancels
void Center::HandleLateCancellation() {
	if (lateList.isEmpty() || !Random::Chance(pCancel)) {
		return;
	}

	Car* car = nullptr;
	int index = Random::Int(0, lateList.GetCount() - 1);
	if (lateList.RemoveAt(index, car)) {
		MoveToCancel(car);
	}
}

// CancelAfterDiagnosis: with chance Pcancel, the car may cancel after diagnosis because it cannot pay
bool Center::CancelAfterDiagnosis(Car* car) {
	if (!Random::Chance(pCancel)) {
		return false;
	}

	MoveToCancel(car);
	return true;
}

// HandleRescheduling: with chance Presc, an early car moves its appointment later and goes back to IDLE
void Center::HandleRescheduling() {
	if (erlyList.isEmpty() || !Random::Chance(pResc)) {
		return;
	}

	Car* car = nullptr;
	int pri;
	// pick a random car; if it already changed its appointment twice, it will not change again
	int index = Random::Int(0, erlyList.GetCount() - 1);
	if (!erlyList.GetAt(index, car) || car->GetRescheduleCount() >= MAX_RESCHEDULES) {
		return;
	}
	if (!erlyList.RemoveAt(index, car, pri)) {
		return;
	}

	// the new appointment must be after the old one, and the new arrival after now
	int newVT = currentTime + Random::Int(1, RESC_MAX_DELAY);
	int newPT = car->GetPT() + 1;
	if (newPT < newVT) {
		newPT = newVT;
	}
	newPT += Random::Int(0, RESC_MAX_DELAY);

	stats.RecordReschedule(car);
	car->Reschedule(newPT, newVT);
	AddToIdle(car);
}

// AssignReadyToDiagBays: each free diagnosis bay takes a car from REDY (VIP cars first)
void Center::AssignReadyToDiagBays() {
	Car* car = nullptr;
	Bay* bay = nullptr;
	int pri;

	while (!vipRedyList.isEmpty() && freeBays[DU].dequeue(bay)) {
		vipRedyList.dequeue(car, pri);
		MoveToDiag(car, bay);
	}

	while (!redyList.isEmpty() && freeBays[DU].dequeue(bay)) {
		redyList.dequeue(car);
		MoveToDiag(car, bay);
	}
}

// CheckFinishedDiagnosis: cars that finished diagnosis either cancel, or get a service list and go wait
void Center::CheckFinishedDiagnosis() {
	Car* car = nullptr;
	int pri;

	while (diagList.peek(car, pri) && car->GetOpEndTime() <= currentTime) {
		diagList.dequeue(car, pri);
		ReturnBay(car->EndDiagnosis());

		if (!car->IsVIP() && CancelAfterDiagnosis(car)) {
			continue;
		}

		if (car->IsCombo()) {
			car->AddService(MU, car->GetComboDuration());
			car->SetStatus(WAIT);
			comboWaitList.enqueue(car);
			continue;
		}

		GenerateServiceList(car);
		MoveToNextWaitList(car);
	}
}

// GenerateServiceList: randomly pick 1 to 3 services for the car and how long each takes, and pick SS or FS
void Center::GenerateServiceList(Car* car) {
	int types[UNIT_TYPES_COUNT];
	int avail = 0;

	// only services that have bays
	for (int type = MU; type <= WU; type++) {
		if (numBays[type] > 0) {
			types[avail++] = type;
		}
	}

	// shuffle the order randomly
	for (int i = avail - 1; i > 0; i--) {
		int j = Random::Int(0, i);
		int tmp = types[i];
		types[i] = types[j];
		types[j] = tmp;
	}

	// how many services: 1 to 3
	int maxNum = (avail < MAX_SERVICES) ? avail : MAX_SERVICES;
	int count = Random::Int(1, maxNum);

	for (int i = 0; i < count; i++) {
		UnitType type = (UnitType)types[i];
		int duration;

		if (type == MU) {
			duration = Random::Int(MB_MIN_TIME, MB_MAX_TIME);
		}
		else if (type == EU) {
			duration = Random::Int(EB_MIN_TIME, EB_MAX_TIME);
		}
		else {
			duration = Random::Int(WB_MIN_TIME, WB_MAX_TIME);
		}

		car->AddService(type, duration);
	}

	// half the cars are SS (in order) and half are FS (any order)
	car->SetSeqType(Random::Chance(FS_PCT) ? FS : SS);
}

// MoveToNextWaitList: send the car to the waiting list of its next service
void Center::MoveToNextWaitList(Car* car) {
	UnitType type;

	if (car->GetSeqType() == SS) {
		type = car->GetNextServiceType();
	}
	else {
		type = ChooseFSWaitList(car);
	}

	car->SelectNextService(type);
	car->SetStatus(WAIT);

	if (car->IsVIP()) {
		vipWaitLists[type].enqueue(car);
	}
	else {
		waitLists[type].enqueue(car);
	}
}

// ChooseFSWaitList: an FS car picks the waiting list with the least waiting time
UnitType Center::ChooseFSWaitList(const Car* car) const {
	int best = -1;
	int minTime = 0;

	for (int type = MU; type <= WU; type++) {
		if (!car->HasPendingService((UnitType)type)) {
			continue;
		}

		int time = WaitingTimeAhead(car, (UnitType)type);
		if (best == -1 || time < minTime) {
			best = type;
			minTime = time;
		}
	}

	return (best == -1) ? car->GetNextServiceType() : (UnitType)best;
}

// WaitingTimeAhead: add up the service time of the cars that are ahead of this car in that list
int Center::WaitingTimeAhead(const Car* car, UnitType type) const {
	int time = vipWaitLists[type].GetTotalServiceTime();
	if (!car->IsVIP()) {
		time += waitLists[type].GetTotalServiceTime();
	}
	return time;
}

// AssignWaitingToServiceBays: each free service bay takes the first waiting car (first come, first served)
void Center::AssignWaitingToServiceBays() {
	Car* car = nullptr;
	Bay* bay = nullptr;

	for (int type = MU; type <= WU; type++) {
		while (!waitLists[type].isEmpty() && freeBays[type].dequeue(bay)) {
			waitLists[type].dequeue(car);
			MoveToServ(car, bay);
		}
	}
}

// CheckFinishedServices: cars that finished a service: if services are left they wait again, if not they go to FNSH
void Center::CheckFinishedServices() {
	Car* car = nullptr;
	int pri;

	while (servList.peek(car, pri) && car->GetOpEndTime() <= currentTime) {
		servList.dequeue(car, pri);
		ReturnBay(car->EndService());
		ReturnBay(car->TakeSecondBay());

		if (car->HasPendingServices()) {
			MoveToNextWaitList(car);
		}
		else {
			MoveToFinish(car);
		}
	}
}

// AssignVipServiceBays: Bonus: VIP cars are served before any normal car in MB, EB and WB
void Center::AssignVipServiceBays() {
	Car* car = nullptr;
	Bay* bay = nullptr;

	for (int type = MU; type <= WU; type++) {
		while (!vipWaitLists[type].isEmpty() && freeBays[type].dequeue(bay)) {
			vipWaitLists[type].dequeue(car);
			MoveToServ(car, bay);
		}
	}
}

// AssignComboBays: Bonus: a COMBO car only starts when an MB and an EB are both free at the same time
void Center::AssignComboBays() {
	Car* car = nullptr;
	Bay* mb = nullptr;
	Bay* eb = nullptr;

	while (!comboWaitList.isEmpty() && !freeBays[MU].isEmpty() && !freeBays[EU].isEmpty()) {
		comboWaitList.dequeue(car);
		freeBays[MU].dequeue(mb);
		freeBays[EU].dequeue(eb);
		MoveToCombo(car, mb, eb);
	}
}

// AssignRescueBays: Bonus: each free rescue bay goes to the first far-away car that is waiting
void Center::AssignRescueBays() {
	Car* car = nullptr;
	Bay* bay = nullptr;

	while (!rmotList.isEmpty() && freeBays[RU].dequeue(bay)) {
		rmotList.dequeue(car);
		MoveToRescue(car, bay);
	}
}

// CheckFinishedRescues: Bonus: a car the rescue bay finished repairing is done, and the rescue bay is free again
void Center::CheckFinishedRescues() {
	Car* car = nullptr;
	int pri;

	while (rescueList.peek(car, pri) && car->GetOpEndTime() <= currentTime) {
		rescueList.dequeue(car, pri);
		ReturnBay(car->EndService());
		MoveToFinish(car);
	}
}

// CollectBayStatistics: go over all the bays and collect how long each one was busy
void Center::CollectBayStatistics() {
	for (int type = DU; type < UNIT_TYPES_COUNT; type++) {
		int n = freeBays[type].GetCount();
		for (int i = 0; i < n; i++) {
			Bay* bay = nullptr;
			freeBays[type].dequeue(bay);
			stats.RecordBay(bay);
			freeBays[type].enqueue(bay);
		}
	}
}

// WriteOutputFile: write the output file: one line per car (newest first), then the statistics
bool Center::WriteOutputFile(const char* fileName) {
	ofstream out(fileName);
	if (!out.is_open()) {
		return false;
	}

	// first line: the column names
	out.setf(ios::left, ios::adjustfield);
	out.width(6);
	out << "FT";
	out.width(8);
	out << "CID";
	out.width(6);
	out << "PT";
	out.width(6);
	out << "VT";
	out.width(6);
	out << "TW";
	out.width(6);
	out << "TS";
	out << "State\n";

	LinkedQueue<Car*> done;
	Car* car = nullptr;
	Car* fcar = nullptr;
	Car* ccar = nullptr;
	int fpri, cpri;

	// FNSH and CNCL are both sorted from newest to oldest
	// so each time we take the newest of the two and write it
	while (true) {
		bool haveF = fnshList.peek(fcar, fpri);
		bool haveC = cnclList.peek(ccar, cpri);
		if (!haveF && !haveC) {
			break;
		}

		if (haveF && (!haveC || fpri >= cpri)) {
			fnshList.dequeue(car, fpri);
		}
		else {
			cnclList.dequeue(car, cpri);
		}

		out.width(6);
		out << car->GetFT();
		out << "C";
		out.width(7);
		out << car->GetID();
		out.width(6);
		out << car->GetPT();
		out.width(6);
		out << car->GetVT();
		out.width(6);
		out << car->GetTW();
		out.width(6);
		out << car->GetTS();
		out << (car->GetStatus() == FNSH ? "F" : "C");

		if (car->IsVIP()) {
			out << "  VIP";
		}
		else if (car->IsCombo()) {
			out << "  COMBO";
		}
		else if (car->IsRemote()) {
			out << "  REMOTE";
		}
		out << "\n";

		done.enqueue(car);
	}

	// put the cars back in their lists so nothing is lost
	while (done.dequeue(car)) {
		if (car->GetStatus() == FNSH) {
			fnshList.enqueue(car, car->GetFT());
		}
		else {
			cnclList.enqueue(car, car->GetCT());
		}
	}

	stats.Print(out);
	return true;
}

// AllCarsDone: check if every car has finished or cancelled
bool Center::AllCarsDone() const {
	return fnshList.GetCount() + cnclList.GetCount() == totalCars;
}

// PrintCurrentTimestep: print all the lists on the screen for this timestep
void Center::PrintCurrentTimestep() const {
	ui.PrintTimestep(currentTime, idleList, erlyList, lateList, redyList,
		freeBays, diagList, waitLists, servList, cnclList, fnshList);

	if (hasBonus) {
		ui.PrintBonusLists(vipRedyList, vipWaitLists, comboWaitList,
			rmotList, freeBays[RU], rescueList);
	}
}

// Simulate: the main loop: every timestep we do all the steps until all cars are done
bool Center::Simulate(const char* inputFile, const char* outputFile, ProgramMode mode) {
	Clear();
	Random::Seed();

	if (!LoadInputFile(inputFile)) {
		ui.PrintInputFileError(inputFile);
		return false;
	}

	if (mode == SILENT_MODE) {
		ui.PrintSilentStart();
	}

	currentTime = 0;
	while (!AllCarsDone()) {
		currentTime++;

		// first: the cars that arrived, and the moves out of ERLY and LATE
		MoveArrivedCars();
		HandleRescheduling();
		HandleLateCancellation();
		MoveEarlyToReady();
		MoveLateToReady();

		// next: free the bays that finished their work
		CheckFinishedDiagnosis();
		CheckFinishedServices();
		CheckFinishedRescues();

		// last: give the free bays to new cars
		AssignReadyToDiagBays();
		AssignVipServiceBays();
		AssignComboBays();
		AssignWaitingToServiceBays();
		AssignRescueBays();

		// print the screen (except in silent mode)
		if (mode != SILENT_MODE) {
			PrintCurrentTimestep();
			if (mode == INTERACTIVE_MODE && !AllCarsDone()) {
				ui.WaitForNextStep();
			}
		}
	}

	// the simulation is over: collect the statistics and write the output file
	stats.SetSimulationTime(currentTime);
	CollectBayStatistics();
	bool done = WriteOutputFile(outputFile);

	if (mode == SILENT_MODE) {
		ui.PrintSilentEnd(outputFile, done);
	}
	else {
		ui.PrintSimulationEnd(stats, outputFile, done);
	}

	return done;
}

// Run: the menu: the user picks the mode and the file names
void Center::Run() {
	ui.PrintWelcome();

	while (true) {
		int choice = ui.ReadMenuChoice();

		if (choice == 4) {
			DSTester::RunAll(ui);
			continue;
		}
		if (choice != 1 && choice != 2 && choice != 3) {
			break;
		}

		ProgramMode mode = INTERACTIVE_MODE;
		if (choice == 2) {
			mode = STEP_MODE;
		}
		else if (choice == 3) {
			mode = SILENT_MODE;
		}

		char inputFile[FILE_NAME_LEN];
		char outputFile[FILE_NAME_LEN];

		if (!ui.ReadFileName("Enter input file name: ", inputFile, FILE_NAME_LEN)) {
			break;
		}
		if (!ui.ReadFileName("Enter output file name: ", outputFile, FILE_NAME_LEN)) {
			break;
		}

		Simulate(inputFile, outputFile, mode);
	}
}
