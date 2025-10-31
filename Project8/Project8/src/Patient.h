#pragma once
#include <string>

enum class EPriority
{
	Nonurgent,
	Lessurgent,
	Urgent,
	Emergent,
	Reuscitation
};

enum class EGender
{
	Male,
	Female
};

class Patient
{
public:
	Patient() = default;
	Patient(const Patient& p_Other);

	Patient(
		EPriority p_Priority,
		size_t p_CheckInTime,
		const std::string& p_Name,
		size_t p_Age,
		EGender p_Gender);

	void SetPriority(EPriority p_Priority);
	void SetCheckInTime(size_t p_CheckInTime);
	void SetName(const std::string& p_Name);
	void SetAge(size_t p_Age);
	void SetGender(EGender p_Gender);

	EPriority GetPriority() const;
	size_t GetCheckInTime() const;
	std::string GetName() const;
	size_t GetAge() const;
	EGender GetGender() const;

	const char* GetAction() const;
	constexpr const char* GetDescription() const;

	bool operator <(const Patient& p_Other) const;
	bool operator >(const Patient& p_Other) const;
	bool operator ==(const Patient& p_Other) const;
	bool operator <=(const Patient& p_Other) const;
	bool operator >=(const Patient& p_Other) const;
	bool operator !=(const Patient& p_Other) const;

	std::string to_string() const;

private:
	EPriority m_Priority{ EPriority::Nonurgent };
	size_t m_CheckInTime{ NULL };
	std::string m_Name{ "" };
	size_t m_Age{ NULL };
	EGender m_Gender{ EGender::Male };

private:
	static constexpr const char* Actions[5]
	{
	"examines and gives prescription...",
	"transfers to x-ray lab...",
	"transfers to emergency room...",
	"transfers to surgery room...",
	"transfers to ICU..."};
	static constexpr const char* Descriptions[5]
	{ 
	"1 - Stable, with no resources anticipated or prescriptions",
	"2 - Stable, with only one type of resource anticipated ",
	"3 - Stable, with multiple types of resources needed to investigate or treat", 
	"4 - High risk of deterioration, or signs of a time - critical problem", 
	"5 - Immediate, life - saving intervention required without delay"};

};

