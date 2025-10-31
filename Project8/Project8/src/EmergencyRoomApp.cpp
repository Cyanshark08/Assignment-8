#include "EmergencyRoomApp.h"
#include "Input.h"

EmergencyRoomApp::EmergencyRoomApp()
	: SubApp(EAppID::EmergencyRoomApp),
    m_InitialTimePoint(std::chrono::high_resolution_clock::now())
{}

void EmergencyRoomApp::Run()
{
	this->SetState(ESubAppState::Running);

	while (this->GetState() != ESubAppState::Exited)
	{
        std::system("cls");
        puts("\n\t2> Simulation of an emergency room (ER) using priority queue STL");
        puts(std::string(110, 205).c_str());
        puts("\t\tA > Register a patient");
        puts("\t\tB > Transfer patient(s) to the designation");
        puts("\t\tC > Display transferred patients");
        puts(std::string(110, 196).c_str());
        puts("\t0. Return");
        puts(std::string(110, 205).c_str());

        HandleInput(Input::inputChar("\n\tOption: ", "ABC0"));
	}
}

void EmergencyRoomApp::Restart()
{}

void EmergencyRoomApp::Clean()
{}

void EmergencyRoomApp::HandleInput(char p_Input)
{
    switch (p_Input)
    {
    case 'A':
        m_Patients.emplace(
                (EPriority)(Input::inputInteger("\n\tInput ER Level (1 - Non-Urgent, 2 - Less Urgent, 3 - Urgent, 4 - Emergent, 5 - Reuscitation) : ", 1, 5) - 1),
                std::chrono::duration<float>(std::chrono::high_resolution_clock::now() - m_InitialTimePoint).count(),
                Input::inputString("\n\tInput Name of Patient                          : ", true),
                Input::inputInteger("\n\tInput Age of Patient (1..100)                  : ", 1, 100),
                (EGender)(Input::inputInteger("\n\tInput Gender of Patient (1 - Male, 2 - Female) : ", 1, 2) - 1));

        puts("\tPatient Information has been Registered.");
        break;
    case 'B':
        if (m_Patients.empty())
        {
            puts("\tNo patients left to transfer.");
            break;
        }

        printf("\n\t%s - %s", m_Patients.top().GetName().c_str(), m_Patients.top().GetAction());
        m_TransferedPatients.push_back(m_Patients.top());
        m_Patients.pop();
        break;
    case 'C':
        if (m_TransferedPatients.empty())
            puts("\tNo patient has been transferred.");

        for (size_t i = 0; i < m_TransferedPatients.size(); i++)
        {
            printf("\n\tPatient %d : ", i + 1);
            printf("%s", m_TransferedPatients[i].to_string().c_str());
        }
        break;
    case '0':
        SetState(ESubAppState::Exited);
        return;
    }

    puts("");
    std::system("pause");
}
