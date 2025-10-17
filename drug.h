#ifndef DRUG_H
#define DRUG_H
#include "money.h"
#include <string_view>
#include <compare>

using std::string_view;
using std::strong_ordering;

class Drug
{
public:
    explicit Drug(string_view a_drug_name, Money a_price);
    Drug(Drug& other);
    Drug& operator=(Drug& rhs);
    strong_ordering operator<=>(const Drug& rhs) const;
    string_view get_drug_name() const {return m_drug_name;}
    Money get_price() const {return m_price;}
    void set_price(Money& a_price);
private:
    string_view m_drug_name;
    Money m_price;
};

#endif // DRUG_H
