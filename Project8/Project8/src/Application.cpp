#include "Application.h"
#include <string>
#include "WarApp.h"
#include "EmergencyRoomApp.h"
#include "CostcoSimulatorApp.h"
#include "Input.h"

Application::Application()
    : m_State(EMainAppState::MainApp),
    m_CurrentSubApp(EAppID::InvalidApp)
{
}

void Application::Run()
{
    while (m_State != EMainAppState::Exited)
    {
        switch (m_State)
        {
        case EMainAppState::MainApp:
            DisplayMainMenu();
            QueryState();
            break;
        case EMainAppState::SubApp:
            switch (m_CurrentSubApp)
            {
            case EAppID::WarApp:
            {
                WarApp app;
                app.Run();
            }
            break;
            case EAppID::EmergencyRoomApp:
            {
                EmergencyRoomApp app;
                app.Run();
            }
            break;
            case EAppID::CostcoSimulatorApp:
            {
                CostcoSimulatorApp app;
                app.Run();
            }
                break;
            case EAppID::InvalidApp:
            default:
                std::cout << "\n\tERROR: Invalid application selected";
                std::cout << "\n";
                std::system("pause");
                break;
            }

            m_State = EMainAppState::MainApp;
            m_CurrentSubApp = EAppID::InvalidApp;
            break;
        }
    }
}

void Application::Clean()
{
    // Cleanup if needed
    std::cout << "\n\tApplication cleanup completed.";
}

void Application::DisplayMainMenu()
{
    std::system("cls");
    puts("\n\tCMPR131 Chapter 8: Applications using Queues by ___ (11 / 1 / 25)");
    puts(std::string(110, 205).c_str());
    puts("\t1 > Simulation of War(card game) using deque STL");
    puts("\t2 > Simulation of an emergency room(ER) using priority queue STL");
    puts("\t3 > Simulation of checkout lines at CostCo using multiple queues STL");
    puts(std::string(110, 196).c_str());
    puts("\t0. Exit");
    puts(std::string(110, 205).c_str());
}

void Application::QueryState()
{
    char choice = Input::inputChar("\n\tOption: ", "123450");
    switch (choice)
    {
    case '1':
        m_State = EMainAppState::SubApp;
        m_CurrentSubApp = EAppID::WarApp;
        break;
    case '2':
        m_State = EMainAppState::SubApp;
        m_CurrentSubApp = EAppID::EmergencyRoomApp;
        break;
    case '3':
        m_State = EMainAppState::SubApp;
        m_CurrentSubApp = EAppID::CostcoSimulatorApp;
        break;
    case '0':
        m_State = EMainAppState::Exited;
        break;
    }
}