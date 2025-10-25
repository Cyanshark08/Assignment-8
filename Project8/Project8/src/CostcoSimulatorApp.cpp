#include "CostcoSimulatorApp.h"
#include "Input.h"

CostcoSimulatorApp::CostcoSimulatorApp()
	: SubApp(EAppID::CostcoSimulatorApp),
	m_QueueList()
{}

void CostcoSimulatorApp::Run()
{
	m_SecondsLeft = Input::inputInteger("\n\tInput length of simulation (1..37800) in seconds: ", 1, 37800);
	m_NumOfCashiers = Input::inputInteger("\n\tInput the number of cash registers (1..13): ", 1, 13);
	
	AllocateQueues();

	do
	{
		UpdateQueues();
		AddCustomerToQueue();
		StartNewFrame();
		RenderGUI();

		//Wait until the minimum time interval has been passed
		while (GetElapsedFrameTime() < _MIN_FRAME_TIME_SECONDS);
	} 
	while (--m_SecondsLeft);
}

void CostcoSimulatorApp::Restart()
{
	m_QueueList.resize(0);
}

void CostcoSimulatorApp::Clean()
{
	m_QueueList.clear();
}

void CostcoSimulatorApp::HandleInput(char p_Input)
{}

void CostcoSimulatorApp::AllocateQueues()
{
	m_QueueList.resize(m_NumOfCashiers);
}

void CostcoSimulatorApp::AddCustomerToQueue()
{
	size_t optimumQueueIndex{ 0 };
	size_t smallestQueueSize{ std::numeric_limits<size_t>().max() };
	for (size_t i = 0; i < m_NumOfCashiers; i++)
	{
		if (m_QueueList[i].size() < smallestQueueSize)
		{
			optimumQueueIndex = i;
			smallestQueueSize = m_QueueList[i].size();
		}
	}

	m_QueueList[optimumQueueIndex].emplace();
}

void CostcoSimulatorApp::UpdateQueues()
{
	for (auto& queue : m_QueueList)
	{
		queue.front().Update();

		if (queue.front().GetSecondsLeftAtRegister() == 0)
			queue.pop();
	}
}

void CostcoSimulatorApp::RenderGUI() const
{
	printf("\n\tSimulation Settings : | Total Time   = %d | Number of Registers = %d |");
	printf("\n\tSimulation Overlay  : | Elapsed Time = %d | Customers Served = %d    |");
}

void CostcoSimulatorApp::StartNewFrame()
{
	m_FrameBeginTime = std::chrono::high_resolution_clock::now();
}

float CostcoSimulatorApp::GetElapsedFrameTime() const
{
	std::chrono::duration<float> elapsedTime = std::chrono::high_resolution_clock::now() - m_FrameBeginTime;
	return elapsedTime.count();
}
