#pragma once
#include "SubApp.h"
#include "Patient.h"
#include <queue>
#include <chrono>

class EmergencyRoomApp : public SubApp
{
public:
	EmergencyRoomApp();

	void Run() override;

	void Restart() override;

	void Clean() override;

private:
	void HandleInput(char p_Input) override;

private:
	std::priority_queue<Patient> m_Patients;
	std::deque<Patient> m_TransferedPatients;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_InitialTimePoint;

};

