#pragma once


class Customer
{
public:
	Customer();

	size_t GetSecondsLeftAtRegister() const;
	void Update();

public:
	static size_t GetCustomersServed();

private:
	size_t m_SecondsLeftAtRegister;

private:
	static size_t s_CustomersServed;

};

