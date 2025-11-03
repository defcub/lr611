#include <iostream>
#include <string>
#include <limits> // Для std::numeric_limits
#define NOMINMAX // Запобігання конфлікту макросів
#include <windows.h> // Для MessageBoxA

using namespace std;

//Співробітник
class Spivrobitnyk
{
private:
    string fio;         // ПІБ (Прізвище, Ім'я, По батькові)
    float tarif;        // Тариф за годину в грн.
    int kilk_godyn;     // Кількість відпрацьованих годин

public:
    Spivrobitnyk(string f, float t, int k) : fio(f), tarif(t), kilk_godyn(k) {}

    //введення даних з валідацією
    void Input()
    {
        // Очищення буфера перед введенням рядка (як у прикладі Hlib)
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Введіть ПІБ співробітника : ";
        getline(cin, fio);

        // --- Валідація для Тарифу ---
        while (true) {
            cout << "Введіть тариф за годину : ";
            try {
                cin >> tarif;
                // Перевірка на помилку вводу (не число) або не додатне число
                if (cin.fail() || tarif <= 0) {
                    throw runtime_error("Тариф повинен бути додатнім дійсним числом.");
                }
                // Очищення буфера після успішного вводу
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break; // Вихід з циклу, якщо ввід коректний
            }
            catch (const runtime_error& e) {
                cin.clear(); // Очищення прапорця помилки
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Видалення некоректного вводу
                MessageBoxA(NULL, e.what(), "Помилка вводу", MB_OK | MB_ICONERROR);
            }
        }

        // --- Валідація для К-сті Годин ---
        while (true) {
            cout << "Введіть кількість відпрацьованих годин : ";
            try {
                cin >> kilk_godyn;
                // Перевірка на помилку вводу або не додатне число
                if (cin.fail() || kilk_godyn <= 0) {
                    throw runtime_error("Кількість годин повинна бути додатнім цілим числом.");
                }
                // Очищення буфера після успішного вводу
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break; // Вихід з циклу
            }
            catch (const runtime_error& e) {
                cin.clear(); // Очищення прапорця помилки
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Видалення некоректного вводу
                MessageBoxA(NULL, e.what(), "Помилка вводу", MB_OK | MB_ICONERROR);
            }
        }
    }

    // виведення
    void Output() const
    {
        cout << "ПІБ - " << fio
            << ", Тариф - " << tarif << " грн/год"
            << ", Години - " << kilk_godyn
            << ", Зарплата - " << Zarplata() << " грн." << endl;
    }

    // обчислення зарплати
    double Zarplata() const
    {
        return kilk_godyn * tarif;
    }

    // Сеттери/Геттери
    void setFIO(string f) { fio = f; }
    string getFIO() const
    {
        return fio;
    }

};

// --------------------------------------------------------------------

// Клас-нащадок Фахівець
class Fahivets : public Spivrobitnyk
{
private:
    string spetsialnist;

public:

    Fahivets(string f, float t, int k, string s)
        : Spivrobitnyk(f, t, k), spetsialnist(s)
    { }

    // введення даних, включаючи спеціальність
    void InputFull()
    {
        Input(); // Виклик базового методу (вже з валідацією)
        // clearInputBuffer(); // Більше не потрібен, Input() сам очистив буфер

        cout << "Введіть спеціальність : ";
        getline(cin, spetsialnist);
    }

    //виведення даних, включаючи спеціальність
    void OutputFull() const
    {
        Output(); // Виклик базового методу
        cout << "Спеціальність - " << spetsialnist << endl;
    }

    // Сеттер та геттер для спеціальності
    void setSpetsialnist(string s) { spetsialnist = s; }
    string getSpetsialnist() const { return spetsialnist; }
};


int main()
{
    // Налаштування кодування консолі для підтримки кирилиці
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // клас-нащадок з початковими даними
    Fahivets specialist("Ковальчук О.С.", 100.0f, 160, "Бухгалтер");

    cout << endl << endl;

    // 1. Виведення початкових даних
    specialist.OutputFull();

    cout << endl;

    // 2. Введення нових даних з консолі
    cout << "\n--- Введіть нові дані ---\n";
    specialist.InputFull();

    cout << endl;

    // 3. Виведення оновлених даних
    specialist.OutputFull();

    cout << endl << endl;

    system("pause"); // Затримка
    return 0;
}