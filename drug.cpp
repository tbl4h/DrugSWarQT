#include "drug.h"
#include <print>

using std::print;

Drug::Drug(string_view a_drug_name, Money a_price)
    : m_drug_name(a_drug_name), m_price(a_price)
{
    print("Drug {} with price {}.{} created.", m_drug_name.data() ,m_price.get_main_val()
          ,m_price.get_decimal_val());
}

Drug::Drug(Drug &other)
{
    m_drug_name = other.m_drug_name;
    m_price = other.m_price;
}

Drug &Drug::operator=(Drug &rhs)
{
    m_drug_name = rhs.m_drug_name;
    m_price = rhs.m_price;
}

strong_ordering Drug::operator<=>(const Drug& rhs)const{
    if (auto cmp = m_drug_name <=> rhs.m_drug_name; cmp != 0)
        return cmp;
    return m_price <=> rhs.m_price;
}

void Drug::set_price(Money &a_price)
{
    m_price = a_price;
    print("New price set: {}.{} for {}.", m_price.get_main_val(), m_price.get_decimal_val()
          ,m_drug_name.data());
}
