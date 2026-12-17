#pragma once
#include "DEFS.h"
#include "Car.h"
#include "Bay.h"
#include "UI.h"
#include "Statistics.h"
#include "DS/LinkedQueue.h"
#include "DS/priQueue.h"
#include "DS/RemovableQueue.h"
#include "DS/RemovablePriQueue.h"
#include "DS/WaitQueue.h"
#include "DS/VipWaitQueue.h"
#include "LineParser.h"
#include <fstream>

// Center: the main class; it holds all the lists and runs the simulation
class Center {
private:
	enum {
		ON_TIME_BEFORE_LATE = 3,  // a late car waits for 3 on-time cars
		MAX_LATE_PER_STEP = 2,  // at most 2 late cars per timestep
		MAX_EARLY_PULL = 3,  // at most 3 early cars when REDY is empty

		RESC_MAX_DELAY = 10,  // the new appointment is 1 to 10 timesteps later
		MAX_RESCHEDULES = 2,  // a car can change its appointment only twice

		MAX_SERVICES = 3,  // at most 3 services per car
		MB_MIN_TIME = 3,
		MB_MAX_TIME = 8,
		EB_MIN_TIME = 2,
		EB_MAX_TIME = 6,
		WB_MIN_TIME = 1,
		WB_MAX_TIME = 3,
		FS_PCT = 50,  // 50% FS and 50% SS

		DEFAULT_VIP_TIER = 3,
		DEFAULT_COMBO_TIME = 6,
		DEFAULT_REMOTE_KM = 10,
		DEFAULT_RB_SPEED = 10,  // rescue bay speed (km per timestep) if the file does not give one

		FILE_NAME_LEN = 260,
		LINE_LEN = 256,
		WORD_LEN = 16
	};

	int currentTime;
	int totalCars;
	int pCancel;
	int pResc;
	int rbSpeed;
	bool hasBonus;

	int numBays[UNIT_TYPES_COUNT];

	int idleNonLate;  // how many cars in IDLE will not be late
	int onTimeEntered;  // how many on-time cars have entered REDY so far
	int onTimeArrivedNow;  // how many cars arrived exactly on time this timestep

	priQueue<Car*> idleList;  // cars that have not arrived yet
	RemovablePriQueue<Car*> erlyList;  // cars that came early (sorted by appointment)
	RemovableQueue<Car*> lateList;  // cars that came late (in arrival order)
	LinkedQueue<Car*> redyList;  // cars ready for diagnosis
	priQueue<Car*> diagList;  // cars in diagnosis
	WaitQueue waitLists[UNIT_TYPES_COUNT];  // cars waiting for a service (MB, EB, WB)
	priQueue<Car*> servList;  // cars inside a service bay
	priQueue<Car*> cnclList;  // cars that cancelled
	priQueue<Car*> fnshList;  // cars that finished

	LinkedQueue<Bay*> freeBays[UNIT_TYPES_COUNT];  // the free bays of each type

	priQueue<Car*> vipRedyList;  // Bonus: VIP cars ready for diagnosis
	VipWaitQueue vipWaitLists[UNIT_TYPES_COUNT];  // Bonus: VIP cars waiting for a service
	LinkedQueue<Car*> comboWaitList;  // Bonus: COMBO cars waiting for an MB and an EB
	LinkedQueue<Car*> rmotList;  // Bonus: far-away cars waiting for a rescue bay
	priQueue<Car*> rescueList;  // Bonus: far-away cars being repaired by a rescue bay

	Statistics stats;  // collects the numbers for the output file
	UI ui;

	void CreateBays(int diagBays, int mbBays, int ebBays, int wbBays, int wbCapacity, int rescueBays);
	bool ReadNextLine(ifstream& in, char* line, int size) const;
	bool ReadBonusTag(LineParser& parser, Car* car) const;
	bool CountsAsOnTime(const Car* car) const;
	void Clear();

	void AddToIdle(Car* car);
	void MoveToErly(Car* car);
	void MoveToLate(Car* car);
	void MoveToRedy(Car* car);
	void MoveToDiag(Car* car, Bay* bay);
	void MoveToServ(Car* car, Bay* bay);
	void MoveToCancel(Car* car);
	void MoveToFinish(Car* car);
	void ReturnBay(Bay* bay);
	void MoveToVipRedy(Car* car);
	void MoveToRmot(Car* car);
	void MoveToCombo(Car* car, Bay* mb, Bay* eb);
	void MoveToRescue(Car* car, Bay* rb);

	bool LoadInputFile(const char* fileName);
	void MoveArrivedCars();
	void MoveEarlyToReady();
	void MoveLateToReady();
	void HandleLateCancellation();
	bool CancelAfterDiagnosis(Car* car);
	void HandleRescheduling();
	void AssignReadyToDiagBays();
	void CheckFinishedDiagnosis();
	void GenerateServiceList(Car* car);
	void MoveToNextWaitList(Car* car);
	UnitType ChooseFSWaitList(const Car* car) const;
	int WaitingTimeAhead(const Car* car, UnitType type) const;
	void AssignWaitingToServiceBays();
	void CheckFinishedServices();
	void CollectBayStatistics();
	bool WriteOutputFile(const char* fileName);

	void AssignVipServiceBays();
	void AssignComboBays();
	void AssignRescueBays();
	void CheckFinishedRescues();

	bool AllCarsDone() const;
	void PrintCurrentTimestep() const;

public:
	Center();
	~Center();

	void Run();
	bool Simulate(const char* inputFile, const char* outputFile, ProgramMode mode);
};
