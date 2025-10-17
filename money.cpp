#include "money.h"
#include <limits> // Dla std::numeric_limits, lepsze niż <climits>
#include <print>

using std::print;


// Konstruktor - bez zmian, jest poprawny.
Money::Money(unsigned int a_main_value, unsigned short a_decimal_value)
    : m_main_value(a_main_value), m_decimal_value(a_decimal_value)
{
    if (a_decimal_value > m_max_decimal) {
        // Jeśli wartość dziesiętna jest nieprawidłowa, resetujemy obiekt i emitujemy błąd.
        m_main_value = 0;
        m_decimal_value = 0;
    }
}

// Konstruktor kopiujący i operator przypisania - bez zmian.
Money::Money(const Money &other):
    m_main_value(other.m_main_value),
    m_decimal_value(other.m_decimal_value)
{
}

Money &Money::operator=(const Money &other)
{
    if(this != &other){
        this->m_main_value = other.get_main_val();
        this->m_decimal_value = other.get_decimal_val();
    }
    return *this;
}

strong_ordering Money::operator<=>(const Money& other) const {
    if (auto cmp = m_main_value <=> other.m_main_value; cmp != 0)
        return cmp;
    return m_decimal_value <=> other.m_decimal_value;
}

// Operatory porównania - bez zmian, są poprawne.
/*
bool Money::operator<(const Money &other) const
{
    if (m_main_value < other.m_main_value) return true;
    if (m_main_value == other.m_main_value) return m_decimal_value < other.m_decimal_value;
    return false;
}

bool Money::operator>(const Money &other) const
{
    return other < *this; // Używamy już zaimplementowanego operatora<
}
*/
// --- GŁÓWNE ZMIANY PONIŻEJ ---

void Money::add(unsigned int a_main_value, unsigned short a_decimal_value)
{
    // --- Krok 1: Walidacja danych wejściowych ---
    if (a_decimal_value > m_max_decimal) {
        print("Wrong decimal: {}\n", a_decimal_value);
        return; // Anulujemy operację
    }

    unsigned long long current_total = static_cast<unsigned long long>(m_main_value) * 100 + m_decimal_value;
    unsigned long long amount_to_add  = static_cast<unsigned long long>(a_main_value) * 100 + a_decimal_value;

    unsigned long long total = current_total + amount_to_add;

    // --- Krok 2: Sprawdzenie overflow względem limitów typu ---
    unsigned long long new_main = total / 100;
    unsigned short new_decimal  = total % 100;

    // Jeśli przekroczymy maksymalną wartość dla unsigned int
    if (new_main > std::numeric_limits<unsigned int>::max()) {
        print("Money overflow.\n");
        return; // Nie modyfikujemy obiektu
    }

    // --- Krok 3: Zaktualizuj stan ---
    m_main_value = static_cast<unsigned int>(new_main);
    m_decimal_value = new_decimal;
}



void Money::subtract(unsigned int a_main_value, unsigned short a_decimal_value)
{
    // --- Krok 1: Walidacja wejścia ---
    if (a_decimal_value > m_max_decimal) {
        print("Wrong decimal: {}\n", a_decimal_value);
        return;
    }

    Money amount_to_subtract(a_main_value, a_decimal_value);

    // --- Krok 2: Sprawdzenie underflow ---
    if (*this < amount_to_subtract) {
        print("Money underflow.\n");
        return;
    }

    long long current_total = static_cast<long long>(m_main_value) * 100 + m_decimal_value;
    long long amount_total  = static_cast<long long>(a_main_value) * 100 + a_decimal_value;

    long long new_total = current_total - amount_total;

    // --- Krok 3: Zabezpieczenie przed ujemnym wynikiem ---
    if (new_total < 0) {
        print("Negative balance.x\n");
        return;
    }

    // --- Krok 4: Aktualizacja stanu ---
    m_main_value = static_cast<unsigned int>(new_total / 100);
    m_decimal_value = static_cast<unsigned short>(new_total % 100);
}

// --- Pozostałe metody, które teraz używają poprawionych `add` i `subtract` ---

void Money::add(const Money &rhs)
{
    add(rhs.get_main_val(), rhs.get_decimal_val());
}

void Money::subtract(const Money &rhs)
{
    subtract(rhs.get_main_val(), rhs.get_decimal_val());
}

Money Money::operator+(const Money &other) const
{
    Money result = *this;
    result.add(other); // Używamy przeciążonej metody add
    return result;
}

Money Money::operator-(const Money &other) const
{
    Money result = *this;
    result.subtract(other); // Używamy przeciążonej metody subtract
    return result;
}

Money& Money::operator+=(const Money& other) {
    this->add(other);
    return *this;
}

Money& Money::operator-=(const Money& other) {
    this->subtract(other);
    return *this;
}

bool Money::operator ==(const Money &other)
{
    return ((m_main_value == other.m_main_value) && (m_decimal_value == other.m_decimal_value));
}

bool Money::can_afford(const Money& a_cost) const {
    // Użycie operatora< jest czystsze
    return !(*this < a_cost);
}
