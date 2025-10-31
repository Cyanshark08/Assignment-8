#include "Patient.h"
#include <sstream>

Patient::Patient(const Patient& p_Other)
{
	m_Priority = p_Other.m_Priority;
	m_CheckInTime = p_Other.m_CheckInTime;
	m_Gender = p_Other.m_Gender;
	m_Name = p_Other.m_Name;
	m_Age = p_Other.m_Age;
}

Patient::Patient(EPriority p_Priority, size_t p_CheckInTime, const std::string& p_Name, size_t p_Age, EGender p_Gender)
	: m_Priority(p_Priority),
	m_CheckInTime(p_CheckInTime),
	m_Name(p_Name),
	m_Age(p_Age),
	m_Gender(p_Gender)
{}

void Patient::SetPriority(EPriority p_Priority)
{
	m_Priority = p_Priority;
}

void Patient::SetCheckInTime(size_t p_CheckInTime)
{
	m_CheckInTime = p_CheckInTime;
}

void Patient::SetName(const std::string& p_Name)
{
	m_Name = p_Name;
}

void Patient::SetAge(size_t p_Age)
{
	m_Age = p_Age;
}

void Patient::SetGender(EGender p_Gender)
{
	m_Gender = p_Gender;
}

EPriority Patient::GetPriority() const
{
	return m_Priority;
}

size_t Patient::GetCheckInTime() const
{
	return m_CheckInTime;
}

std::string Patient::GetName() const
{
	return m_Name;
}

size_t Patient::GetAge() const
{
	return m_Age;
}

EGender Patient::GetGender() const
{
	return m_Gender;
}

const char* Patient::GetAction() const
{
	return Actions[(int)m_Priority];
}

constexpr const char* Patient::GetDescription() const
{
	return Descriptions[(int)m_Priority];
}

bool Patient::operator<(const Patient& p_Other) const
{
	return this->m_Priority < p_Other.m_Priority;
}

bool Patient::operator>(const Patient& p_Other) const
{
	return this->m_Priority > p_Other.m_Priority;
}

bool Patient::operator==(const Patient& p_Other) const
{
	return this->m_Priority == p_Other.m_Priority;
}

bool Patient::operator<=(const Patient& p_Other) const
{
	return this->m_Priority <= p_Other.m_Priority;
}

bool Patient::operator>=(const Patient& p_Other) const
{
	return this->m_Priority >= p_Other.m_Priority;
}

bool Patient::operator!=(const Patient& p_Other) const
{
	return this->m_Priority != p_Other.m_Priority;
}

std::string Patient::to_string() const
{
	std::stringstream ss;
	
	ss << "\n\t\tER Level          : " << GetDescription();
	ss << "\n\t\tChecked-in Time   : " << m_CheckInTime;
	ss << "\n\t\tPatient's name    : " << m_Name;
	ss << "\n\t\tPatient's age     : " << m_Age;
	ss << "\n\t\tPatient's gender  : " << (int)m_Gender;

	return ss.str();
}
