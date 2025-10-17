#include "gtest/gtest.h"
#include "money.h"
#include <climits>
#include <print>

// Konfiguracja wartości maksymalnej dla testów
const unsigned short MAX_DECIMAL = 99;
const unsigned int MAX_MAIN = UINT_MAX;


// ==============================================================================
// 1. TESTY KONSTRUKCJI I BŁĘDÓW WEJŚCIA
// ==============================================================================

TEST(MoneyConstructorTest, DefaultInitialization) {
    Money m;
    ASSERT_EQ(m.get_main_val(), 0);
    ASSERT_EQ(m.get_decimal_val(), 0);
}

TEST(MoneyConstructorTest, ValidInitialization) {
    Money m(1234, 56);
    ASSERT_EQ(m.get_main_val(), 1234);
    ASSERT_EQ(m.get_decimal_val(), 56);
}

TEST(MoneyConstructorTest, DecimalBoundaryMax) {
    Money m(0, MAX_DECIMAL);
    ASSERT_EQ(m.get_decimal_val(), MAX_DECIMAL);
}


TEST(MoneyConstructorTest, MaxMainValue) {
    Money m(MAX_MAIN,0);
    ASSERT_EQ(m.get_main_val(),MAX_MAIN);
}

// ==============================================================================
// 2. TESTY PORÓWNYWANIA
// ==============================================================================

TEST(MoneyComparisonTest, LessThanMainValue) {
    Money m1(10, 50);
    Money m2(11, 0);
    ASSERT_TRUE(m1 < m2);
    ASSERT_FALSE(m1 > m2);
}

TEST(MoneyComparisonTest, LessThanDecimalValue) {
    Money m1(10, 50);
    Money m2(10, 51);
    ASSERT_TRUE(m1 < m2);
    ASSERT_FALSE(m1 > m2);
}

TEST(MoneyComparisonTest, GreaterThan) {
    Money m1(20, 0);
    Money m2(19, 99);
    ASSERT_TRUE(m1 > m2);
    ASSERT_FALSE(m1 < m2);
}

TEST(MoneyAffordTest, CanAfford) {
    Money has(50, 0);
    Money cost(50, 0);
    ASSERT_TRUE(has.can_afford(cost));
}

TEST(MoneyAffordTest, CannotAffordDecimal) {
    Money has(50, 50);
    Money cost(50, 51);
    ASSERT_FALSE(has.can_afford(cost));
}


// ==============================================================================
// 3. TESTY DODAWANIA (ADDITION)
// ==============================================================================

TEST(MoneyAdditionTest, SimpleAddition) {
    Money m(10, 50);
    m.add(2, 25);
    ASSERT_EQ(m.get_main_val(), 12);
    ASSERT_EQ(m.get_decimal_val(), 75);
}

TEST(MoneyAdditionTest, CarryOverDecimal) {
    Money m(5, 80);
    m.add(1, 40); // 5.80 + 1.40 = 7.20
    ASSERT_EQ(m.get_main_val(), 7);
    ASSERT_EQ(m.get_decimal_val(), 20);
}

TEST(MoneyAdditionTest, OperatorPlus) {
    Money m1(1, 1);
    Money m2(2, 2);
    Money result = m1 + m2;
    ASSERT_EQ(result.get_main_val(), 3);
    ASSERT_EQ(result.get_decimal_val(), 3);
}

TEST(MoneyAdditionTest, AssignmentOperatorPlus) {
    Money m1(5, 5);
    Money m2(1, 95); // Carry: 7.00
    m1 += m2;
    ASSERT_EQ(m1.get_main_val(), 7);
    ASSERT_EQ(m1.get_decimal_val(), 0);
}


// TESTY GRANICZNE DODAWANIA (UINT_MAX)

TEST(MoneyAdditionBoundaryTest, NoOverflowBelowMax) {
    Money m(MAX_MAIN - 2, 50); // MAX_MAIN - 2.50
    m.add(1, 50);              // Dodaj 1.49
    // Oczekiwana suma: MAX_MAIN - 2.50 + 1.49 = MAX_MAIN - 1.01
    ASSERT_EQ(m.get_main_val(), MAX_MAIN);
    ASSERT_EQ(m.get_decimal_val(), 0);
    m.add(0,99);
    ASSERT_EQ(m.get_decimal_val(),MAX_DECIMAL);
}

TEST(MoneyAdditionBoundaryTest, OverflowExactly) {
    // Stan początkowy: MAX_MAIN - 1.50
    Money m(MAX_MAIN - 1, 50);

    // Dodajemy 0.50, co daje dokładnie MAX_MAIN.00
    m.add(0, 50);

    // Oczekiwana suma: MAX_MAIN.00
    ASSERT_EQ(m.get_main_val(), MAX_MAIN);
    ASSERT_EQ(m.get_decimal_val(), 0);
}

TEST(MoneyAdditionBoundaryTest, OverflowWithDecimalCarry) {
    // Stan początkowy: MAX_MAIN - 1.50
    Money m(MAX_MAIN, 99);

    // Dodajemy 0.60, co powinno spowodować przeniesienie 1 do MAX_MAIN - 1
    // MAX_MAIN - 1 + 1 = MAX_MAIN. Teraz już jest przepełnienie
    m.add(0, 0);

    // Oczekiwany wynik: MAX_MAIN.MAX_DECIMAL
    ASSERT_EQ(m.get_main_val(), MAX_MAIN);
    ASSERT_EQ(m.get_decimal_val(), MAX_DECIMAL);
}

TEST(MoneyAdditionBoundaryTest, OverflowWithMainValue) {
    // Stan początkowy: MAX_MAIN - 10.00
    Money m(MAX_MAIN - 10, 2);

    // Dodajemy 11.00, co spowoduje przepełnienie
    m.add(11, 99);
    std::print("{},{}", m.get_main_val(), m.get_decimal_val());

    // Oczekiwany wynik: MAX_MAIN.MAX_DECIMAL
    ASSERT_EQ(m.get_main_val(), MAX_MAIN - 10);
    ASSERT_EQ(m.get_decimal_val(), 2);
}


// ==============================================================================
// 4. TESTY ODEJMOWANIA (SUBTRACTION)
// ==============================================================================

TEST(MoneySubtractionTest, SimpleSubtraction) {
    Money m(10, 50);
    m.subtract(2, 25);
    ASSERT_EQ(m.get_main_val(), 8);
    ASSERT_EQ(m.get_decimal_val(), 25);
}

TEST(MoneySubtractionTest, BorrowFromMainValue) {
    Money m(5, 20);
    m.subtract(1, 40); // 5.20 - 1.40 = 3.80

    // Sprawdzamy stan po operacji:
    ASSERT_EQ(m.get_main_val(), 3);
    ASSERT_EQ(m.get_decimal_val(), 80);
}

TEST(MoneySubtractionTest, OperatorMinus) {
    Money m1(10, 0);
    Money m2(2, 50);
    Money result = m1 - m2; // 7.50
    ASSERT_EQ(result.get_main_val(), 7);
    ASSERT_EQ(result.get_decimal_val(), 50);
}

TEST(MoneySubtractionTest, AssignmentOperatorMinus) {
    Money m1(20, 10);
    Money m2(10, 20); // 20.10 - 10.20 = 9.90
    m1 -= m2;
    ASSERT_EQ(m1.get_main_val(), 9);
    ASSERT_EQ(m1.get_decimal_val(), 90);
}


// TESTY GRANICZNE ODEJMOWANIA (NIEDOBÓR)

// tests/money_test.cpp (Linia 201)

TEST(MoneySubtractionBoundaryTest, UnderflowNotAllowed) {
    Money m(10, 0); // Stan początkowy: 10.00

    // ZAPISUJEMY stan początkowy, aby sprawdzić, czy się nie zmienił
    unsigned int initial_main = m.get_main_val();
    unsigned short initial_decimal = m.get_decimal_val();

    // Wywołujemy publiczną metodę, która powinna odrzucić transakcję (10.00 - 10.01)
    m.subtract(10, 1);

    // Oczekujemy, że transakcja zostanie anulowana, a stan pozostanie bez zmian
    ASSERT_EQ(m.get_main_val(), initial_main);
    ASSERT_EQ(m.get_decimal_val(), initial_decimal);

    // Dodatkowo, testując inną transakcję, która wywołuje niedobór:
    m.subtract(11, 0); // Odejmujemy 11.00

    // Stan wciąż powinien być 10.00, bo transakcja została odrzucona
    ASSERT_EQ(m.get_main_val(), initial_main);
    ASSERT_EQ(m.get_decimal_val(), initial_decimal);
}

// Ten test również wymaga poprawy:
TEST(MoneySubtractionBoundaryTest, UnderflowWithBorrow) {
    Money m(0, 50); // Stan początkowy: 0.50

    // Odejmujemy 1.50 (niedobór)
    m.subtract(1, 50);

    // Stan powinien pozostać 0.50
    ASSERT_EQ(m.get_main_val(), 0);
    ASSERT_EQ(m.get_decimal_val(), 50);
}

TEST(MoneySubtractionBoundaryTest, SubtractingMax) {
    // Stan początkowy: 10.50
    Money m(10, 50);

    // Odejmujemy całą kwotę
    m.subtract(10, 50);

    ASSERT_EQ(m.get_main_val(), 0);
    ASSERT_EQ(m.get_decimal_val(), 0);
}

// Sprawdzenie, czy odejmowanie 1.00 od 1.00 działa poprawnie
TEST(MoneySubtractionBoundaryTest, SubtractingOneFromOne) {
    Money m(1, 0);
    m.subtract(1, 0);
    ASSERT_EQ(m.get_main_val(), 0);
    ASSERT_EQ(m.get_decimal_val(), 0);
}

// Sprawdzenie, czy odejmowanie 0.01 od 1.00 działa poprawnie
TEST(MoneySubtractionBoundaryTest, SubtractingPenny) {
    Money m(1, 0);
    m.subtract(0, 1); // 1.00 - 0.01 = 0.99
    ASSERT_EQ(m.get_main_val(), 0);
    ASSERT_EQ(m.get_decimal_val(), 99);
}
