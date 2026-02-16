#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <windows.h>

using namespace std;

enum class TariffStatus {
    AVAILABLE,
    SOLD
};

class Passenger {
private:
    string fullName;
    string passport;

public:
    Passenger(const string& name, const string& passportNum)
        : fullName(name), passport(passportNum) {
    }

    string getFullName() const { return fullName; }
    string getPassport() const { return passport; }

    static bool isValidPassport(const string& passport) {
        if (passport.length() != 10) {
            return false;
        }

        for (char c : passport) {
            if (!isdigit(c)) {
                return false;
            }
        }
        return true;
    }

    static bool isValidName(const string& name) {
        if (name.empty()) {
            return false;
        }

        bool hasNonSpace = false;
        for (char c : name) {
            if (!isspace(c)) {
                hasNonSpace = true;
                break;
            }
        }
        if (!hasNonSpace) {
            return false;
        }

        for (char c : name) {
            if (!((c >= 'А' && c <= 'я') || c == ' ' || c == '-' ||
                (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                c == 'ё' || c == 'Ё')) {
                return false;
            }
        }
        return true;
    }
};

class Tariff {
private:
    string destination;
    double price;
    TariffStatus status;

public:
    Tariff(const string& dest, double pr)
        : destination(dest), price(pr), status(TariffStatus::AVAILABLE) {
    }

    string getDestination() const { return destination; }
    double getPrice() const { return price; }
    TariffStatus getStatus() const { return status; }

    void setStatus(TariffStatus newStatus) { status = newStatus; }

    string getStatusString() const {
        return (status == TariffStatus::SOLD) ? "ПРОДАН" : "ДОСТУПЕН";
    }

    static bool isValidPrice(double price) {
        return price > 0 && price < 1000000;
    }

    static bool isValidDestination(const string& dest) {
        if (dest.empty()) {
            return false;
        }

        for (char c : dest) {
            if (!isspace(c)) {
                return true;
            }
        }
        return false;
    }
};

class Ticket {
private:
    Passenger passenger;
    Tariff tariff;

public:
    Ticket(const Passenger& pass, const Tariff& tar)
        : passenger(pass), tariff(tar) {
    }

    Passenger getPassenger() const { return passenger; }
    Tariff getTariff() const { return tariff; }

    double getPrice() const {
        return tariff.getPrice();
    }
};

class AirportManager {
private:
    static AirportManager* instance;
    vector<Passenger> passengers;
    vector<Tariff> tariffs;
    vector<Ticket> tickets;

    AirportManager() = default;

public:
    AirportManager(const AirportManager&) = delete;
    AirportManager& operator=(const AirportManager&) = delete;

    static AirportManager* getInstance() {
        if (instance == nullptr) {
            instance = new AirportManager();
        }
        return instance;
    }

    ~AirportManager() {
        passengers.clear();
        tariffs.clear();
        tickets.clear();
    }

    void addPassenger(const Passenger& passenger) {
        passengers.push_back(passenger);
    }

    void addTariff(const Tariff& tariff) {
        tariffs.push_back(tariff);
    }

    bool sellTicket(int passengerIndex, int tariffIndex) {
        if (passengerIndex >= 0 && passengerIndex < passengers.size() &&
            tariffIndex >= 0 && tariffIndex < tariffs.size()) {

            if (tariffs[tariffIndex].getStatus() == TariffStatus::SOLD) {
                return false;
            }

            Ticket ticket(passengers[passengerIndex], tariffs[tariffIndex]);
            tickets.push_back(ticket);

            tariffs[tariffIndex].setStatus(TariffStatus::SOLD);
            return true;
        }
        return false;
    }

    const vector<Passenger>& getPassengers() const {
        return passengers;
    }

    vector<Tariff>& getTariffs() {
        return tariffs;
    }

    const vector<Ticket>& getTickets() const {
        return tickets;
    }

    double calculatePassengerTotal(const string& passport) const {
        double total = 0;
        for (const auto& ticket : tickets) {
            if (ticket.getPassenger().getPassport() == passport) {
                total += ticket.getPrice();
            }
        }
        return total;
    }

    double calculateAllTicketsTotal() const {
        double total = 0;
        for (const auto& ticket : tickets) {
            total += ticket.getPrice();
        }
        return total;
    }

    bool passportExists(const string& passport) const {
        for (const auto& passenger : passengers) {
            if (passenger.getPassport() == passport) {
                return true;
            }
        }
        return false;
    }

    bool destinationExists(const string& destination) const {
        for (const auto& tariff : tariffs) {
            if (tariff.getDestination() == destination) {
                return true;
            }
        }
        return false;
    }

    int getAvailableTariffsCount() const {
        int count = 0;
        for (const auto& tariff : tariffs) {
            if (tariff.getStatus() == TariffStatus::AVAILABLE) {
                count++;
            }
        }
        return count;
    }
};

AirportManager* AirportManager::instance = nullptr;

string inputString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);

        if (!input.empty()) {
            bool hasNonSpace = false;
            for (char c : input) {
                if (!isspace(c)) {
                    hasNonSpace = true;
                    break;
                }
            }
            if (hasNonSpace) {
                return input;
            }
        }
        cout << "Ошибка: ввод не может быть пустым. Попробуйте снова." << endl;
    }
}

string inputName() {
    string name;
    while (true) {
        name = inputString("Введите ФИО пассажира: ");
        if (Passenger::isValidName(name)) {
            return name;
        }
        cout << "Ошибка: ФИО должно содержать только буквы, пробелы и дефисы. Попробуйте снова." << endl;
    }
}

string inputPassport() {
    string passport;
    while (true) {
        passport = inputString("Введите номер паспорта (10 цифр): ");

        if (passport.length() == 10) {
            int digitCount = 0;
            int letterCount = 0;

            for (char c : passport) {
                if (isdigit(c)) {
                    digitCount++;
                }
                else if (isalpha(c)) {
                    letterCount++;
                }
            }

            if (digitCount == 9 && letterCount == 1) {
                cout << "Ошибка: номер паспорта должен состоять из 10 цифр, без букв. Попробуйте снова." << endl;
                continue;
            }
        }

        if (Passenger::isValidPassport(passport)) {
            if (!AirportManager::getInstance()->passportExists(passport)) {
                return passport;
            }
            cout << "Ошибка: пассажир с таким номером паспорта уже существует." << endl;
        }
        else {
            cout << "Ошибка: номер паспорта должен состоять ровно из 10 цифр. Попробуйте снова." << endl;
        }
    }
}

string inputDestination() {
    string destination;
    while (true) {
        destination = inputString("Введите направление: ");
        if (Tariff::isValidDestination(destination)) {
            return destination;
        }
        else {
            cout << "Ошибка: направление не может быть пустым. Попробуйте снова." << endl;
        }
    }
}

double inputPrice() {
    string input;
    double price;

    while (true) {
        cout << "Введите цену тарифа: ";
        getline(cin, input);
        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым. Попробуйте снова." << endl;
            continue;
        }

        bool hasDigit = false;
        bool isValid = true;
        int dotCount = 0;

        for (size_t i = 0; i < input.length(); ++i) {
            char c = input[i];
            if (isdigit(c)) {
                hasDigit = true;
            }
            else if (c == '.') {
                dotCount++;
                if (dotCount > 1) {
                    isValid = false; 
                    break;
                }
            }
            else if (c == ' ') {

                continue;
            }
            else if (c == '-' && i == 0) {

                continue;
            }
            else {
    
                isValid = false;
                break;
            }
        }

        if (!isValid || !hasDigit) {
            cout << "Ошибка: цена должна быть числом. Попробуйте снова." << endl;
            continue;
        }

        string cleanInput;
        for (char c : input) {
            if (c != ' ') {
                cleanInput += c;
            }
        }

        try {
            price = stod(cleanInput);

            if (Tariff::isValidPrice(price)) {
                return price;
            }
            else {
                cout << "Ошибка: цена должна быть положительным числом, меньше 1 000 000. Попробуйте снова." << endl;
            }
        }
        catch (const invalid_argument&) {
            cout << "Ошибка: неверный формат числа. Попробуйте снова." << endl;
        }
        catch (const out_of_range&) {
            cout << "Ошибка: число слишком большое. Попробуйте снова." << endl;
        }
    }
}

int inputMenuChoice(int min, int max) {
    int choice;
    string input;

    while (true) {
        cout << "Выберите опцию (" << min << "-" << max << "): ";
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым. Попробуйте снова." << endl;
            continue;
        }

        bool isValid = true;
        for (char c : input) {
            if (!isdigit(c)) {
                isValid = false;
                break;
            }
        }

        if (!isValid) {
            cout << "Ошибка: введите число от " << min << " до " << max << ". Попробуйте снова." << endl;
            continue;
        }

        try {
            choice = stoi(input);
        }
        catch (...) {
            cout << "Ошибка: введите число от " << min << " до " << max << ". Попробуйте снова." << endl;
            continue;
        }

        if (choice >= min && choice <= max) {
            return choice;
        }

        cout << "Ошибка: введите число от " << min << " до " << max << ". Попробуйте снова." << endl;
    }
}

void displayMainMenu() {
    cout << "\n=== СИСТЕМА УПРАВЛЕНИЯ АЭРОПОРТОМ ===" << endl;
    cout << "1. Добавить пассажира" << endl;
    cout << "2. Добавить тариф" << endl;
    cout << "3. Продать билет" << endl;
    cout << "4. Расчет стоимости билетов пассажира" << endl;
    cout << "5. Общая стоимость всех проданных билетов" << endl;
    cout << "6. Показать всех пассажиров" << endl;
    cout << "7. Показать все тарифы (со статусами)" << endl;
    cout << "8. Показать все проданные билеты" << endl;
    cout << "0. Выход" << endl;
}

void addPassengerMenu() {
    cout << "\n--- ДОБАВЛЕНИЕ ПАССАЖИРА ---" << endl;
    string name = inputName();
    string passport = inputPassport();

    AirportManager::getInstance()->addPassenger(Passenger(name, passport));
    cout << "Пассажир успешно добавлен!" << endl;
}

void addTariffMenu() {
    cout << "\n--- ДОБАВЛЕНИЕ ТАРИФА ---" << endl;
    string destination = inputDestination();
    double price = inputPrice();

    AirportManager::getInstance()->addTariff(Tariff(destination, price));
    cout << "Тариф успешно добавлен! Статус: ДОСТУПЕН" << endl;
}

void sellTicketMenu() {
    auto manager = AirportManager::getInstance();
    const auto& passengers = manager->getPassengers();
    auto& tariffs = manager->getTariffs();

    if (passengers.empty()) {
        cout << "Ошибка: нет зарегистрированных пассажиров." << endl;
        return;
    }

    if (tariffs.empty()) {
        cout << "Ошибка: нет доступных тарифов." << endl;
        return;
    }

    if (manager->getAvailableTariffsCount() == 0) {
        cout << "Ошибка: все тарифы уже проданы. Добавьте новые тарифы." << endl;
        return;
    }

    cout << "\n--- ПРОДАЖА БИЛЕТА ---" << endl;

    cout << "Выберите пассажира:" << endl;
    for (size_t i = 0; i < passengers.size(); ++i) {
        cout << i + 1 << ". " << passengers[i].getFullName()
            << " (Паспорт: " << passengers[i].getPassport() << ")" << endl;
    }

    int passengerChoice = inputMenuChoice(1, static_cast<int>(passengers.size())) - 1;

    cout << "Выберите тариф (отображаются только доступные):" << endl;
    int availableCount = 0;
    vector<int> availableIndices;

    for (size_t i = 0; i < tariffs.size(); ++i) {
        if (tariffs[i].getStatus() == TariffStatus::AVAILABLE) {
            availableCount++;
            availableIndices.push_back(i);
            cout << availableCount << ". " << tariffs[i].getDestination()
                << " - " << tariffs[i].getPrice() << " руб."
                << " [ДОСТУПЕН]" << endl;
        }
    }

    if (availableCount == 0) {
        cout << "Нет доступных тарифов для продажи." << endl;
        return;
    }

    int tariffChoiceIndex = inputMenuChoice(1, availableCount) - 1;
    int actualTariffIndex = availableIndices[tariffChoiceIndex];

    if (manager->sellTicket(passengerChoice, actualTariffIndex)) {
        cout << "Билет успешно продан! Тариф '"
            << tariffs[actualTariffIndex].getDestination()
            << "' теперь помечен как ПРОДАН." << endl;
    }
    else {
        cout << "Ошибка: не удалось продать билет." << endl;
    }
}

void calculatePassengerTotalMenu() {
    auto manager = AirportManager::getInstance();
    const auto& passengers = manager->getPassengers();

    if (passengers.empty()) {
        cout << "Ошибка: нет зарегистрированных пассажиров." << endl;
        return;
    }

    cout << "\n--- РАСЧЕТ СТОИМОСТИ БИЛЕТОВ ПАССАЖИРА ---" << endl;
    cout << "Выберите пассажира:" << endl;

    for (size_t i = 0; i < passengers.size(); ++i) {
        cout << i + 1 << ". " << passengers[i].getFullName()
            << " (Паспорт: " << passengers[i].getPassport() << ")" << endl;
    }

    int choice = inputMenuChoice(1, static_cast<int>(passengers.size())) - 1;
    string passport = passengers[choice].getPassport();
    double total = manager->calculatePassengerTotal(passport);

    cout << "Общая стоимость билетов пассажира: " << total << " руб." << endl;
}

void displayAllPassengers() {
    auto manager = AirportManager::getInstance();
    const auto& passengers = manager->getPassengers();

    if (passengers.empty()) {
        cout << "Нет зарегистрированных пассажиров." << endl;
        return;
    }

    cout << "\n--- СПИСОК ПАССАЖИРОВ ---" << endl;
    for (size_t i = 0; i < passengers.size(); ++i) {
        cout << i + 1 << ". " << passengers[i].getFullName()
            << " | Паспорт: " << passengers[i].getPassport() << endl;
    }
}

void displayAllTariffs() {
    auto manager = AirportManager::getInstance();
    auto& tariffs = manager->getTariffs();

    if (tariffs.empty()) {
        cout << "Нет доступных тарифов." << endl;
        return;
    }

    cout << "\n--- СПИСОК ТАРИФОВ СО СТАТУСАМИ ---" << endl;
    for (size_t i = 0; i < tariffs.size(); ++i) {
        cout << i + 1 << ". " << tariffs[i].getDestination()
            << " - " << tariffs[i].getPrice() << " руб."
            << " | Статус: " << tariffs[i].getStatusString() << endl;
    }
}

void displayAllTickets() {
    auto manager = AirportManager::getInstance();
    const auto& tickets = manager->getTickets();

    if (tickets.empty()) {
        cout << "Нет проданных билетов." << endl;
        return;
    }

    cout << "\n--- СПИСОК ПРОДАННЫХ БИЛЕТОВ ---" << endl;
    for (size_t i = 0; i < tickets.size(); ++i) {
        const auto& ticket = tickets[i];
        cout << i + 1 << ". " << ticket.getPassenger().getFullName()
            << " | " << ticket.getTariff().getDestination()
            << " | " << ticket.getPrice() << " руб." << endl;
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ru");

    cout << "Добро пожаловать в систему управления аэропортом!" << endl;

    int choice;
    do {
        displayMainMenu();
        choice = inputMenuChoice(0, 8);

        switch (choice) {
        case 1:
            addPassengerMenu();
            break;
        case 2:
            addTariffMenu();
            break;
        case 3:
            sellTicketMenu();
            break;
        case 4:
            calculatePassengerTotalMenu();
            break;
        case 5:
            cout << "\nОбщая стоимость всех проданных билетов: "
                << AirportManager::getInstance()->calculateAllTicketsTotal()
                << " руб." << endl;
            break;
        case 6:
            displayAllPassengers();
            break;
        case 7:
            displayAllTariffs();
            break;
        case 8:
            displayAllTickets();
            break;
        case 0:
            cout << "Выход из программы. До свидания!" << endl;
            break;
        }
    } while (choice != 0);

    delete AirportManager::getInstance();

    return 0;
}