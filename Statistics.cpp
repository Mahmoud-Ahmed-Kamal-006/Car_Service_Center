#include "Statistics.h"

// Statistics: start all the numbers at zero
Statistics::Statistics() {
	Reset();
}

// Reset: set all the numbers back to zero
void Statistics::Reset() {
	totalCars = 0;
	simulationTime = 0;
	finishedCars = 0;
	cancelledCars = 0;
	rescheduledCars = 0;
	rescheduleEvents = 0;
	sumTW = 0;
	sumTS = 0;
	ssFinished = 0;
	ssSumTW = 0;
	fsFinished = 0;
	fsSumTW = 0;
	bonusUsed = false;

	for (int kind = NORMAL_CAR; kind <= REMOTE_CAR; kind++) {
		kindFinished[kind] = 0;
		kindSumTW[kind] = 0;
	}

	for (int type = DU; type < UNIT_TYPES_COUNT; type++) {
		bayBusyTime[type] = 0;
		baySlots[type] = 0;
	}
}

// SetTotalCars: the number of cars in total
void Statistics::SetTotalCars(int count) {
	totalCars = count;
}

// SetSimulationTime: the timestep when the simulation ended
void Statistics::SetSimulationTime(int time) {
	simulationTime = time;
}

// SetBonusUsed: does the file use any bonus feature?
void Statistics::SetBonusUsed(bool used) {
	bonusUsed = used;
}

// RecordFinished: record a finished car: its waiting time and service time
void Statistics::RecordFinished(const Car* car) {
	finishedCars++;
	sumTW += car->GetTW();
	sumTS += car->GetTS();

	kindFinished[car->GetKind()]++;
	kindSumTW[car->GetKind()] += car->GetTW();

	if (car->IsCombo() || car->IsRemote()) {
		return;
	}

	if (car->GetSeqType() == FS) {
		fsFinished++;
		fsSumTW += car->GetTW();
	}
	else {
		ssFinished++;
		ssSumTW += car->GetTW();
	}
}

// RecordCancelled: count the cars that cancelled
void Statistics::RecordCancelled(const Car*) {
	cancelledCars++;
}

// RecordReschedule: count the cars that changed their appointment
void Statistics::RecordReschedule(const Car* car) {
	rescheduleEvents++;
	if (car->GetRescheduleCount() == 0) {
		rescheduledCars++;
	}
}

// RecordBay: add up how long each bay was busy
void Statistics::RecordBay(const Bay* bay) {
	bayBusyTime[bay->GetType()] += bay->GetBusyTime();
	baySlots[bay->GetType()] += bay->GetCapacity();
}

// GetFinishedCars: how many cars finished
int Statistics::GetFinishedCars() const {
	return finishedCars;
}

// GetCancelledCars: how many cars cancelled
int Statistics::GetCancelledCars() const {
	return cancelledCars;
}

// Percent: work out a percentage (returns zero if we would divide by zero)
double Statistics::Percent(double part, double whole) {
	if (whole <= 0) {
		return 0;
	}
	return 100.0 * part / whole;
}

// Average: work out an average
double Statistics::Average(long long sum, int count) {
	if (count == 0) {
		return 0;
	}
	return (double)sum / count;
}

// GetAvgTW: average waiting time
double Statistics::GetAvgTW() const {
	return Average(sumTW, finishedCars);
}

// GetAvgTS: average service time
double Statistics::GetAvgTS() const {
	return Average(sumTS, finishedCars);
}

// GetBayUtilization: what percent of the time these bays were busy
double Statistics::GetBayUtilization(UnitType type) const {
	return Percent((double)bayBusyTime[type], (double)baySlots[type] * simulationTime);
}

// Print: write all the statistics
void Statistics::Print(ostream& out) const {
	double avgTW = GetAvgTW();
	double avgTS = GetAvgTS();
	double ssAvg = Average(ssSumTW, ssFinished);
	double fsAvg = Average(fsSumTW, fsFinished);

	ios::fmtflags flags = out.flags();
	streamsize prec = out.precision();
	out.setf(ios::fixed, ios::floatfield);
	out.precision(1);

	out << "------------------------- Statistics -------------------------\n";
	out << "Total Simulation Time = " << simulationTime << " | Total Cars = " << totalCars << "\n";
	out << "Avg Waiting Time (TW) = " << avgTW << " timesteps | Avg Service Time (TS) = "
		<< avgTS << " timesteps\n";
	out << "Average Wait-to-Service Ratio: " << Percent(avgTW, avgTS) << "%   (Avg wait/Avg Service)\n";

	out << "Bay Utilization: MB = " << GetBayUtilization(MU) << "%, WB = " << GetBayUtilization(WU)
		<< "%, EB = " << GetBayUtilization(EU) << "%, DB = " << GetBayUtilization(DU) << "%";
	if (baySlots[RU] > 0) {
		out << ", RB = " << GetBayUtilization(RU) << "%";
	}
	out << "\n";

	out << "Cancellation Rate = " << Percent(cancelledCars, totalCars) << "% | Rescheduling Rate = "
		<< Percent(rescheduledCars, totalCars) << "%\n";

	out << "Flexible Sequence (FS) Average WT: " << fsAvg << " timesteps\n";
	out << "Strict Sequence (SS) Average WT: " << ssAvg << " timesteps\n";

	if (fsFinished == 0 || ssFinished == 0) {
		out << "=> FS vs SS comparison not avail (no finished cars of one type)\n";
	}
	else if (fsAvg <= ssAvg) {
		out << "=> " << Percent(ssAvg - fsAvg, ssAvg) << "% latency reduction via FS\n";
	}
	else {
		out << "=> " << Percent(fsAvg - ssAvg, ssAvg) << "% latency increase via FS\n";
	}

	if (bonusUsed) {
		out << "---------------------- Bonus Statistics ----------------------\n";
		out << "VIP Cars = " << kindFinished[VIP_CAR] << " | VIP Average WT: "
			<< Average(kindSumTW[VIP_CAR], kindFinished[VIP_CAR]) << " timesteps\n";
		out << "COMBO Cars = " << kindFinished[COMBO_CAR] << " | COMBO Average WT: "
			<< Average(kindSumTW[COMBO_CAR], kindFinished[COMBO_CAR]) << " timesteps\n";
		out << "Remote Cars = " << kindFinished[REMOTE_CAR]
			<< " | Remote Average WT (RMOT wait + RB travel): "
			<< Average(kindSumTW[REMOTE_CAR], kindFinished[REMOTE_CAR]) << " timesteps\n";
		out << "Normal Cars = " << kindFinished[NORMAL_CAR] << " | Normal Average WT: "
			<< Average(kindSumTW[NORMAL_CAR], kindFinished[NORMAL_CAR]) << " timesteps\n";
	}

	out.flags(flags);
	out.precision(prec);
}
