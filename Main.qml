import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
    id: appWindow
    width: 450
    height: 400
    visible: true
    title: qsTr("Money Manager Interface")

    // Zmienna QML przechowująca aktualny stan.
    // Używa poprawnego dostępu do Q_PROPERTY: money.main_val i money.decimal_val.
    property string currentMoney: money.main_val + "." + money.decimal_val

    // Kolumna główna
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 10

        // ----------------------------------------------------
        // 1. WYŚWIETLANIE AKTUALNEGO STANU
        // ----------------------------------------------------
        Label {
            text: "Aktualny stan:"
            font.pointSize: 14
        }
        Text {
            id: moneyDisplay
            // Wyświetla automatycznie aktualizowaną zmienną currentMoney
            text: currentMoney + " zł"
            font.pointSize: 24
            font.bold: true
            color: "green"
            Layout.fillWidth: true
        }

        // ----------------------------------------------------
        // 2. POLA WEJŚCIOWE DLA KWOTY TRANSAKCJI
        // ----------------------------------------------------
        GroupBox {
            title: "Kwota transakcji (Main.Decimal)"
            Layout.fillWidth: true

            RowLayout {
                Layout.fillWidth: true

                TextField {
                    id: mainInput
                    placeholderText: "Główna (np. 10)"
                    inputMethodHints: Qt.ImhDigitsOnly
                    Layout.fillWidth: true
                }

                Label { text: "." }

                TextField {
                    id: decimalInput
                    placeholderText: "Dziesiętna (np. 50)"
                    inputMethodHints: Qt.ImhDigitsOnly
                    Layout.maximumWidth: 100
                }
            }
        }

        // ----------------------------------------------------
        // 3. PRZYCISKI AKCJI
        // ----------------------------------------------------
        RowLayout {
            Layout.fillWidth: true
            spacing: 15

            Button {
                text: "DODAJ (+)"
                Layout.fillWidth: true
                onClicked: {
                    // Wywołanie Q_INVOKABLE
                    money.add(parseInt(mainInput.text), parseInt(decimalInput.text))

                    // Aktualizacja currentMoney jest automatyczna dzięki sygnałom NOTIFY w C++
                }
            }

            Button {
                text: "ODEJMIJ (-)"
                Layout.fillWidth: true
                onClicked: {
                    // Wywołanie Q_INVOKABLE
                    money.subtract(parseInt(mainInput.text), parseInt(decimalInput.text))
                }
            }
        }

        Item { Layout.fillHeight: true } // Wypełnienie przestrzeni

        // =======================================================
        // 4. SEKCJA OBSŁUGI BŁĘDÓW C++ (STATUS BAR)
        // =======================================================

        // Etykieta wyświetlająca komunikaty o błędach/statusie
        Label {
            id: errorDisplay
            Layout.fillWidth: true
            height: 30

            color: "white"
            background: Rectangle { color: "darkgreen" } // Domyślnie zielony (OK)
            text: "Status: OK"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    // Połączenie sygnału z obiektu C++ "money" (Alias dla moneyManager)
    Connections {
        target: money

        // Wywoływane, gdy klasa Money emituje sygnał transactionFailed(QString message)
        function onTransactionFailed(message) {
            errorDisplay.text = "BŁĄD TRANSAKCJI: " + message
            errorDisplay.background.color = "darkred" // Zmień kolor na błąd
            errorTimer.start()
        }
    }

    // Timer do automatycznego czyszczenia komunikatu błędu
    Timer {
        id: errorTimer
        interval: 5000 // 5 sekund
        repeat: false
        onTriggered: {
            // Przywróć stan normalny
            errorDisplay.text = "Status: OK"
            errorDisplay.background.color = "darkgreen"
        }
    }
}
