#ifndef MONEY_H
#define MONEY_H
#include <string_view>
#include <compare>

using std::string_view;
using std::string;
using std::strong_ordering;

class Money
{
public:
    // static const string m_max_decimal_error;
    // Money();
    explicit Money(unsigned int a_main_value = 0, unsigned short a_decimal_value=0 );
    Money(const Money& other);
    Money& operator=(const Money& other);

    static constexpr unsigned short get_max_decimal() {return m_max_decimal;}
    unsigned int get_main_val() const {return m_main_value;}
    unsigned short get_decimal_val() const {return m_decimal_value;}

    inline bool is_zero() {return m_main_value == m_zero && m_decimal_value == m_zero;}

    strong_ordering operator<=>(const Money& other) const = default;

    // bool operator>(const Money& other) const;
    // bool operator<(const Money& other) const;

    void add(unsigned int a_main_value = 0, unsigned short a_decimal_value = 0);
    void add(const Money& rhs);
    Money operator+(const Money& other) const;
    void subtract(unsigned int a_main_value = 0, unsigned short a_decimal_value = 0);
    void subtract(const Money& rhs);
    Money operator-(const Money& other) const;
    bool can_afford(const Money &a_cost) const;
    Money &operator +=(const Money &other);
    Money &operator -=(const Money &other);
    bool operator ==(const Money &other);
    bool checks_max_sum_money(unsigned int a_main_value, unsigned short a_decimal_value);
    bool checks_min_money_value(unsigned int a_main_value, unsigned short a_decimal_value);

private:
    // void throw_max_decimal_error(unsigned short a_decimal_value);
    unsigned int add_decimal_value(unsigned short a_decimal_value);
    unsigned int subtract_decimal_value(unsigned short a_decimal_value);

    unsigned int m_main_value;
    unsigned short m_decimal_value;
    static constexpr unsigned short m_max_decimal = 99;
    static constexpr bool m_zero = 0;
};

#endif // MONEY_H
