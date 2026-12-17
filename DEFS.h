#pragma once

// the states a car can be in
enum CarStatus {
	IDLE,
	ERLY,
	LATE,
	REDY,
	DIAG,
	WAIT,
	SERV,
	CNCL,
	FNSH,
	RMOT,
	RESC
};

// bay types: diagnosis, mechanical, electrical, wash, rescue
enum UnitType {
	DU,
	MU,
	EU,
	WU,
	RU,
	UNIT_TYPES_COUNT
};

// car type: normal or bonus
enum CarKind {
	NORMAL_CAR,
	VIP_CAR,
	COMBO_CAR,
	REMOTE_CAR
};

// SS = services in order, FS = any order
enum SeqType {
	SS,
	FS
};

// how the program runs
enum ProgramMode {
	INTERACTIVE_MODE,
	STEP_MODE,
	SILENT_MODE
};
