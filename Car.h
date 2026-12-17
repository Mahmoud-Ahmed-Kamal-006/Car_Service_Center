#pragma once
#include "DEFS.h"
#include "Bay.h"
#include "DS/ServiceList.h"
#include <iostream>
using namespace std;

// Car: all the information about a car
class Car {
private:
	int id;
	int PT;
	int VT;
	int DD;

	ServiceList services;
	SeqType seqType;

	CarStatus status;
	Bay* assignedBay;
	Service* curService;
	int opEndTime;

	int TW;
	int TS;
	int FT;
	int CT;
	int servicesDone;
	int rescheduleCount;
	int onTimeRef;

	CarKind kind;
	int vipTier;
	int comboDuration;
	int distance;
	Bay* secondBay;

public:
	Car(int id, int VT, int PT, int DD);
	~Car();

	int GetID() const;
	int GetPT() const;
	int GetVT() const;
	int GetDD() const;
	SeqType GetSeqType() const;
	CarStatus GetStatus() const;
	Bay* GetAssignedBay() const;
	int GetOpEndTime() const;
	int GetTW() const;
	int GetTS() const;
	int GetFT() const;
	int GetCT() const;
	int GetServicesDone() const;
	int GetRescheduleCount() const;
	int GetOnTimeRef() const;
	void SetOnTimeRef(int count);

	CarKind GetKind() const;
	bool IsVIP() const;
	bool IsCombo() const;
	bool IsRemote() const;
	void MakeVIP(int tier);
	void MakeCombo(int duration);
	void MakeRemote(int km);
	int GetVipTier() const;
	int GetVipPriority() const;
	int GetComboDuration() const;
	int GetDistance() const;
	void StartCombo(Bay* mb, Bay* eb, int time);
	Bay* TakeSecondBay();
	void StartRescue(Bay* rb, int time, int travelTime);

	void SetSeqType(SeqType type);
	void AddService(UnitType type, int duration);
	bool HasPendingServices() const;
	int GetPendingServicesCount() const;
	int GetPendingServicesDuration() const;
	bool HasPendingService(UnitType type) const;
	UnitType GetNextServiceType() const;
	int GetNextServiceDuration() const;
	bool SelectNextService(UnitType type);

	void SetStatus(CarStatus newStatus);
	void StartDiagnosis(Bay* bay, int time, int duration);
	Bay* EndDiagnosis();
	bool StartService(Bay* bay, int time);
	Bay* EndService();
	void Cancel(int time);
	void Finish(int time);
	void Reschedule(int newPT, int newVT);

	void Print(ostream& out) const;
};

ostream& operator<<(ostream& out, const Car* car);
