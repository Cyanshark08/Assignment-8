#pragma once
#include "SubApp.h"
#include "Customer.h"

#include <queue>
#include <vector>
#include <chrono>

class CostcoSimulatorApp : public SubApp
{
public:
	CostcoSimulatorApp();

	void Run() override;

	void Restart() override;

	void Clean() override;

private:
	void HandleInput(char p_Input) override;

	void AllocateQueues();

	void AddCustomerToQueue();

	void UpdateQueues();

	void RenderGUI() const;

	void StartNewFrame();

	float GetElapsedFrameTime() const;

private:
	size_t m_SecondsLeft{ 0 };
	size_t m_TotalRunTime{ 0 };
	size_t m_NumOfCashiers{ 0ui64 };

	std::vector<std::queue<Customer>> m_QueueList;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_FrameBeginTime;

private:
	static constexpr const float _MIN_FRAME_TIME_SECONDS{ 0.15f };
	
};

