#include <iostream>
#include <string>
#include <sstream>
#include <windows.h> // Для SetConsoleCP і SetConsoleOutputCP

using namespace std;

// Функція розбору рядка "значення одиниця"
pair<double, string> parseValueAndUnit(const string& input) {
    istringstream iss(input);
    double value;
    string unit;
    iss >> value >> unit;
    return make_pair(value, unit);
}

int main() {
    // Встановлення кодування консолі для правильного відображення українських символів
    SetConsoleCP(1251);         // для вводу
    SetConsoleOutputCP(1251);   // для виводу

    cout << "==============================" << endl;
    cout << " Конвертер: шлях – час – швидкість" << endl;
    cout << "==============================" << endl;

    cout << "Введіть будь-які ДВА відомих параметри (наприклад: 100 км, 2 год, 50 км/год)\n";
    cout << "Підтримувані одиниці: км, м, год, хв, с, км/год, м/с\n";
    cout << "----------------------------------------------\n";

    string input1, input2;
    cout << "Введіть перше значення: ";
    getline(cin, input1);
    cout << "Введіть друге значення: ";
    getline(cin, input2);

    pair<double, string> p1 = parseValueAndUnit(input1);
    pair<double, string> p2 = parseValueAndUnit(input2);

    double val1 = p1.first;
    string unit1 = p1.second;

    double val2 = p2.first;
    string unit2 = p2.second;

    double distance = -1, time = -1, speed = -1;

    auto setValue = [&](double val, const string& unit) {
        if (unit == "км") distance = val * 1000;
        else if (unit == "м") distance = val;
        else if (unit == "год") time = val * 3600;
        else if (unit == "хв") time = val * 60;
        else if (unit == "с") time = val;
        else if (unit == "км/год") speed = val * 1000 / 3600;
        else if (unit == "м/с") speed = val;
        else cout << "⚠ Невідома одиниця: " << unit << endl;
        };

    setValue(val1, unit1);
    setValue(val2, unit2);

    if (distance < 0 && speed > 0 && time > 0) distance = speed * time;
    if (time < 0 && distance > 0 && speed > 0) time = distance / speed;
    if (speed < 0 && distance > 0 && time > 0) speed = distance / time;

    cout << "\n--- Результат ---\n";
    if (distance > 0) cout << "Шлях: " << distance / 1000 << " км (" << distance << " м)\n";
    if (time > 0) {
        cout << "Час: " << time << " с = "
            << time / 60 << " хв = "
            << time / 3600 << " год\n";
    }
    if (speed > 0) {
        cout << "Швидкість: " << speed << " м/с = "
            << speed * 3.6 << " км/год\n";
    }

    if (distance < 0 || time < 0 || speed < 0) {
        cout << "\n⚠ Не вдалося розрахувати всі параметри! Перевірте введені дані.\n";
    }

    cout << "==============================\n";
    cout << "Натисніть Enter для виходу...";
    cin.get();
    return 0;
}
