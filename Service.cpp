#include "Service.h"

// Service: a new service: its type and how long it takes
Service::Service(UnitType type, int duration) {
	this->type = type;
	this->duration = (duration > 0) ? duration : 1;
}

// GetType: returns the service type
UnitType Service::GetType() const {
	return type;
}

// GetDuration: returns how long the service takes
int Service::GetDuration() const {
	return duration;
}

// Print: print the service, like MB:4
void Service::Print(ostream& out) const {
	if (type == MU) {
		out << "MB";
	}
	else if (type == EU) {
		out << "EB";
	}
	else if (type == WU) {
		out << "WB";
	}
	else {
		out << "RB";
	}

	out << ":" << duration;
}

// operator<<: so we can write cout << service
ostream& operator<<(ostream& out, const Service* service) {
	service->Print(out);
	return out;
}
