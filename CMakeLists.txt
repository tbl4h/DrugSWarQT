cmake_minimum_required(VERSION 3.16)

project(DrugsWar VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

# ==============================================================================
# 1. Definicja biblioteki (Code Library)
# Tworzymy bibliotekę dla kodu, który chcemy współdzielić między aplikacją a testami.
# ==============================================================================
qt_add_library(MoneyLib STATIC
    money.h
    money.cpp
)

# target_link_libraries(MoneyLib PUBLIC Qt6::Core)

# Pamiętaj, aby dodać wszystkie inne pliki .h i .cpp współdzielone przez aplikację i testy.
qt_add_library(DrugLib STATIC
    drug.h
    drug.cpp
)
target_link_libraries(DrugLib PUBLIC MoneyLib)

# ==============================================================================
# 2. Definicja celu aplikacji (Application Target)
# ==============================================================================
qt_add_executable(appDrugsWar
    main.cpp
)

qt_add_qml_module(appDrugsWar
    URI DrugsWar
    VERSION 1.0
    QML_FILES
        Main.qml
    # Usuwamy SOURCES drug.h/cpp i money.h/cpp stąd, bo są w bibliotekach
)

# Właściwości celu aplikacji
set_target_properties(appDrugsWar PROPERTIES
#   MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appDrugsWar
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Linkowanie bibliotek dla aplikacji
target_link_libraries(appDrugsWar
    PRIVATE
        Qt6::Quick
        MoneyLib  # Łączymy z biblioteką
        DrugLib   # Łączymy z biblioteką
)

# ==============================================================================
# 3. Integracja Google Test i cel testowy (Unit Tests)
# ==============================================================================

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Definicja celu testowego
qt_add_executable(unit_tests
    # Dodaj pliki źródłowe testów jednostkowych tutaj:
    tests/money_test.cpp
    # tests/drug_test.cpp
)

# Linkowanie bibliotek dla testów
target_link_libraries(unit_tests PRIVATE
    MoneyLib           # Łączymy z kodem do testowania
    DrugLib            # Łączymy z kodem do testowania
    GTest::gtest_main  # Gtest z funkcją main()
    GTest::gtest
)

# Dodanie katalogu z plikami nagłówkowymi, aby testy widziały money.h/drug.h
target_include_directories(unit_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Konfiguracja CTest dla uruchamiania testów
enable_testing()
include(GoogleTest)
gtest_discover_tests(unit_tests)


# ==============================================================================
# 4. Instalacja (Installation)
# ==============================================================================

include(GNUInstallDirs)
install(TARGETS appDrugsWar
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
