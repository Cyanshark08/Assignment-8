#include "CostcoSimulatorApp.h"
#include "Input.h"

CostcoSimulatorApp::CostcoSimulatorApp()
	: SubApp(EAppID::CostcoSimulatorApp),
	m_QueueList()
{}

void CostcoSimulatorApp::Run()
{
	m_TotalRunTime = Input::inputInteger("\n\tInput length of simulation (1..37800) in seconds: ", 1, 37800);
	m_SecondsLeft = m_TotalRunTime;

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

	std::system("pause");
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
		if (queue.empty())
			continue;

		queue.front().Update();

		if (queue.front().GetSecondsLeftAtRegister() == 0)
			queue.pop();
	}
}

void CostcoSimulatorApp::RenderGUI() const
{
	std::system("cls");

	printf("\n\tSimulation Settings : | Total Time = %d | Number of Registers = %d |", m_TotalRunTime, m_NumOfCashiers);
	puts("");
	printf("\n\tSimulation State    : | Elapsed Time = %d | Customers in Line = %d | Customers Served = %d |", m_TotalRunTime - m_SecondsLeft, Customer::GetCustomersWaiting(), Customer::GetCustomersServed());

	constexpr const char block = (char)254;

	constexpr const char blockStr[] = {block, block, block, '\0'};

	for (size_t i = 0; i < m_NumOfCashiers; i++)
	{
		const auto& customerQueue{ m_QueueList[i] };

		printf("\n\tRegister #%d: ", i + 1);
		printf("\n\t\t");

		size_t numOfCustomers{ customerQueue.size() };

		if (customerQueue.empty())
			continue;

		printf("%c%d%c  ", block, customerQueue.front().GetSecondsLeftAtRegister(), block);

		for(size_t j = 1; j < numOfCustomers; j++)
			printf("%s  ", blockStr);
	}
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
