#pragma once
#include "SubApp.h"
#include "Customer.h"

#include <queue>
#include <vector>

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

private:
	size_t m_SecondsLeft;
	size_t m_NumOfCashiers;

	std::vector<std::queue<Customer>> m_QueueList;
	
};

