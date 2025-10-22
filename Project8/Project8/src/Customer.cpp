#include "Customer.h"
#include <random>

size_t Customer::s_CustomersServed{ 0 };

Customer::Customer()
{
    if (s_CustomersServed == 0)
        srand(time(NULL));

    m_SecondsLeftAtRegister = rand() % 3 + 1;

    s_CustomersServed++;
}

size_t Customer::GetSecondsLeftAtRegister() const
{
    return m_SecondsLeftAtRegister;
}

void Customer::Update()
{
    --m_SecondsLeftAtRegister;
}

size_t Customer::GetCustomersServed()
{
    return s_CustomersServed;
}
