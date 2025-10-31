#pragma once


class Customer
{
public:
	Customer();

	size_t GetSecondsLeftAtRegister() const;
	void Update();

	~Customer();

public:
	static size_t GetCustomersServed();
	static size_t GetCustomersWaiting();

private:
	size_t m_SecondsLeftAtRegister;

private:
	static size_t s_CustomersServed;
	static size_t s_CustomersWaiting;

};

