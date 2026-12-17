#include "Car.h"

// Car: make a new car with its ID, VT, PT and DD; everything else starts at zero
Car::Car(int id, int VT, int PT, int DD) {
	this->id = id;
	this->VT = VT;
	this->PT = PT;
	this->DD = (DD > 0) ? DD : 1;

	seqType = SS;
	status = IDLE;
	assignedBay = nullptr;
	curService = nullptr;
	opEndTime = 0;

	TW = 0;
	TS = 0;
	FT = 0;
	CT = 0;
	servicesDone = 0;
	rescheduleCount = 0;
	onTimeRef = 0;

	kind = NORMAL_CAR;
	vipTier = 0;
	comboDuration = 0;
	distance = 0;
	secondBay = nullptr;
}

// ~Car: delete the service the car was doing, if any
Car::~Car() {
	delete curService;
}

// GetID: returns the car number
int Car::GetID() const {
	return id;
}

// GetPT: returns the appointment time
int Car::GetPT() const {
	return PT;
}

// GetVT: returns the arrival time
int Car::GetVT() const {
	return VT;
}

// GetDD: returns how long the diagnosis takes
int Car::GetDD() const {
	return DD;
}

// GetSeqType: returns SS or FS
SeqType Car::GetSeqType() const {
	return seqType;
}

// GetStatus: returns which state the car is in now
CarStatus Car::GetStatus() const {
	return status;
}

// GetAssignedBay: returns the bay the car is in
Bay* Car::GetAssignedBay() const {
	return assignedBay;
}

// GetOpEndTime: returns when the current work will finish
int Car::GetOpEndTime() const {
	return opEndTime;
}

// GetTW: returns the waiting time
int Car::GetTW() const {
	return TW;
}

// GetTS: returns the service time
int Car::GetTS() const {
	return TS;
}

// GetFT: returns the finish time
int Car::GetFT() const {
	return FT;
}

// GetCT: returns the cancel time
int Car::GetCT() const {
	return CT;
}

// GetServicesDone: returns how many services are done
int Car::GetServicesDone() const {
	return servicesDone;
}

// GetRescheduleCount: returns how many times the car changed its appointment
int Car::GetRescheduleCount() const {
	return rescheduleCount;
}

// GetOnTimeRef: returns how many on-time cars had entered REDY when this car arrived late
int Car::GetOnTimeRef() const {
	return onTimeRef;
}

// SetOnTimeRef: save that number
void Car::SetOnTimeRef(int count) {
	onTimeRef = count;
}

// GetKind: returns the type of car (normal, VIP, COMBO or REMOTE)
CarKind Car::GetKind() const {
	return kind;
}

// IsVIP: is the car VIP?
bool Car::IsVIP() const {
	return kind == VIP_CAR;
}

// IsCombo: is the car COMBO?
bool Car::IsCombo() const {
	return kind == COMBO_CAR;
}

// IsRemote: is the car far away (REMOTE)?
bool Car::IsRemote() const {
	return kind == REMOTE_CAR;
}

// GetVipTier: returns the VIP level
int Car::GetVipTier() const {
	return vipTier;
}

// GetComboDuration: returns how long the COMBO service takes
int Car::GetComboDuration() const {
	return comboDuration;
}

// GetDistance: returns the distance in km
int Car::GetDistance() const {
	return distance;
}

// MakeVIP: make the car VIP with a given level
void Car::MakeVIP(int tier) {
	kind = VIP_CAR;
	vipTier = (tier > 0) ? tier : 1;
}

// MakeCombo: make the car COMBO
void Car::MakeCombo(int duration) {
	kind = COMBO_CAR;
	comboDuration = (duration > 0) ? duration : 1;
}

// MakeRemote: make the car far away: PT = VT, and the repair on the spot takes DD
void Car::MakeRemote(int km) {
	kind = REMOTE_CAR;
	distance = (km > 0) ? km : 0;
	PT = VT;
	services.AddService(RU, DD);
}

// GetVipPriority: VIP priority: higher level first, then earlier appointment, then earlier arrival
int Car::GetVipPriority() const {
	return vipTier * 1000000 - PT * 1000 - VT;
}

// StartCombo: the COMBO car takes an MB and an EB together
void Car::StartCombo(Bay* mb, Bay* eb, int time) {
	StartService(mb, time);
	secondBay = eb;
}

// TakeSecondBay: returns the EB of the COMBO car and clears it
Bay* Car::TakeSecondBay() {
	Bay* bay = secondBay;
	secondBay = nullptr;
	return bay;
}

// StartRescue: the rescue bay starts driving to the car, then repairs it
void Car::StartRescue(Bay* rb, int time, int travelTime) {
	StartService(rb, time);
	opEndTime += travelTime;
	status = RESC;
}

// SetSeqType: set SS or FS
void Car::SetSeqType(SeqType type) {
	seqType = type;
}

// AddService: add a service to the car's list
void Car::AddService(UnitType type, int duration) {
	services.AddService(type, duration);
}

// HasPendingServices: are there services not done yet?
bool Car::HasPendingServices() const {
	return !services.isEmpty();
}

// GetPendingServicesCount: how many services are left
int Car::GetPendingServicesCount() const {
	return services.GetCount();
}

// GetPendingServicesDuration: total time of the services that are left
int Car::GetPendingServicesDuration() const {
	return services.TotalDuration();
}

// HasPendingService: does the car still need this service?
bool Car::HasPendingService(UnitType type) const {
	return services.HasType(type);
}

// GetNextServiceType: type of the next service
UnitType Car::GetNextServiceType() const {
	Service* next;
	if (services.peek(next)) {
		return next->GetType();
	}
	return DU;
}

// GetNextServiceDuration: how long the next service takes
int Car::GetNextServiceDuration() const {
	Service* next;
	if (services.peek(next)) {
		return next->GetDuration();
	}
	return 0;
}

// SelectNextService: FS: move this service to the front; SS: the order cannot change
bool Car::SelectNextService(UnitType type) {
	if (seqType == SS) {
		return GetNextServiceType() == type;
	}
	return services.MoveTypeToFront(type);
}

// SetStatus: change the state of the car
void Car::SetStatus(CarStatus newStatus) {
	status = newStatus;
}

// StartDiagnosis: the car starts diagnosis
void Car::StartDiagnosis(Bay* bay, int time, int duration) {
	assignedBay = bay;
	opEndTime = time + duration;
	status = DIAG;
}

// EndDiagnosis: diagnosis is over; returns the bay
Bay* Car::EndDiagnosis() {
	Bay* bay = assignedBay;
	assignedBay = nullptr;
	return bay;
}

// StartService: the car starts the first service in its list
bool Car::StartService(Bay* bay, int time) {
	Service* next;
	if (!services.dequeue(next)) {
		return false;
	}

	curService = next;
	assignedBay = bay;
	opEndTime = time + curService->GetDuration();
	status = SERV;
	return true;
}

// EndService: the service is over: add its time to TS and return the bay
Bay* Car::EndService() {
	if (curService) {
		TS += curService->GetDuration();
		servicesDone++;
		delete curService;
		curService = nullptr;
	}

	Bay* bay = assignedBay;
	assignedBay = nullptr;
	return bay;
}

// Cancel: the car cancelled: FT = CT and TW = CT - VT
void Car::Cancel(int time) {
	CT = time;
	FT = time;
	TW = CT - VT - TS;
	if (TW < 0) {
		TW = 0;
	}
	status = CNCL;
}

// Finish: the car is done: TW = FT - VT - TS
void Car::Finish(int time) {
	FT = time;
	TW = FT - VT - TS;
	if (TW < 0) {
		TW = 0;
	}
	status = FNSH;
}

// Reschedule: new appointment time and new arrival time
void Car::Reschedule(int newPT, int newVT) {
	PT = newPT;
	VT = newVT;
	rescheduleCount++;
	status = IDLE;
}

// Print: print the car depending on where it is now
void Car::Print(ostream& out) const {
	out << "[C" << id << ", ";

	switch (status) {
		case IDLE:
		case ERLY:
		case LATE:
		case REDY:
			out << VT << ", " << PT;
			break;
		case DIAG:
		case SERV:
		case RESC:
			assignedBay->PrintID(out);
			if (secondBay) {
				out << "+";
				secondBay->PrintID(out);
			}
			break;
		case RMOT:
			out << distance << "km";
			break;
		case WAIT:
			out << GetNextServiceDuration();
			break;
		case CNCL:
			out << CT;
			break;
		case FNSH:
			out << FT;
			break;
	}

	out << "]";
}

// operator<<: so we can write cout << car
ostream& operator<<(ostream& out, const Car* car) {
	car->Print(out);
	return out;
}
