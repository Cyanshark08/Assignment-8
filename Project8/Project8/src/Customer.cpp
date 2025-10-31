#include "Customer.h"
#include <random>

size_t Customer::s_CustomersServed{ 0 };
size_t Customer::s_CustomersWaiting{ 0 };

Customer::Customer()
{
    if (s_CustomersServed == 0)
        srand(time(NULL));

    // Randomly Generates the amount of time the customer will 
    // be at the register to simulate differing amounts of
    // items 
    m_SecondsLeftAtRegister = rand() % 3 + 1;

    ++s_CustomersWaiting;
}

size_t Customer::GetSecondsLeftAtRegister() const
{
    return m_SecondsLeftAtRegister;
}

void Customer::Update()
{
    --m_SecondsLeftAtRegister;
}

Customer::~Customer()
{
    --s_CustomersWaiting;
    ++s_CustomersServed;
}

size_t Customer::GetCustomersServed()
{
    return s_CustomersServed;
}

size_t Customer::GetCustomersWaiting()
{
    return s_CustomersWaiting;
}
