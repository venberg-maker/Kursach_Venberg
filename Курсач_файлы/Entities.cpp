#include "Header.h"

namespace venteh {

    // --- Client ---
    string Client::serialize() const {
        return to_string(id) + ";" + surname + ";" + name + ";" + patronymic + ";" + address + ";" + phone;
    }
    void Client::deserialize(const string& line) {
        stringstream ss(line); string s;
        getline(ss, s, ';'); id = stoi(s);
        getline(ss, surname, ';'); getline(ss, name, ';'); getline(ss, patronymic, ';');
        getline(ss, address, ';'); getline(ss, phone, ';');
    }
    void Client::printHead() const {
        cout << "+----+------+--------------------+--------------------+----------------------+--------------------------+----------------------+\n";
        cout << "| №  |  ID  | Фамилия            | Имя                | Отчество             | Адрес                    | Телефон              |\n";
        cout << "+----+------+--------------------+--------------------+----------------------+--------------------------+----------------------+\n";
    }
    void Client::print(int index) const {
        cout << "| " << setw(2) << right << index + 1 << " | " << setw(4) << right << id << " | "
            << setw(18) << left << (surname.length() > 18 ? surname.substr(0, 16) + ".." : surname) << " | "
            << setw(18) << left << (name.length() > 18 ? name.substr(0, 16) + ".." : name) << " | "
            << setw(20) << left << (patronymic.length() > 20 ? patronymic.substr(0, 18) + ".." : patronymic) << " | "
            << setw(24) << left << (address.length() > 24 ? address.substr(0, 22) + ".." : address) << " | "
            << setw(20) << left << phone << " |\n";
        cout << "+----+------+--------------------+--------------------+----------------------+--------------------------+----------------------+\n";
    }

    // --- User ---
    shared_ptr<User> User::fromLine(const string& line) {
        stringstream ss(line); string s;
        getline(ss, s, ';'); int id = stoi(s);
        string log, hash, r; int cid;
        getline(ss, log, ';'); getline(ss, hash, ';'); getline(ss, r, ';');
        getline(ss, s, ';'); cid = stoi(s);
        return make_shared<User>(id, log, hash, r, cid);
    }
    string User::serialize() const {
        return to_string(id) + ";" + login + ";" + passwordHash + ";" + role + ";" + to_string(clientId);
    }
    void User::deserialize(const string& line) {
        stringstream ss(line); string s;
        getline(ss, s, ';'); id = stoi(s);
        getline(ss, login, ';'); getline(ss, passwordHash, ';'); getline(ss, role, ';');
        getline(ss, s, ';'); clientId = stoi(s);
    }

    // --- Car ---
    string Car::serialize() const {
        string opt_str = "";
        for (size_t i = 0; i < options.size(); i++) {
            opt_str += options[i];
            if (i < options.size() - 1) opt_str += ",";
        }
        return to_string(id) + ";" + brand + ";" + model + ";" + to_string(year) + ";" + color + ";" + type + ";" +
            to_string(engineVolume) + ";" + to_string(price) + ";" + to_string(isSold) + ";" + to_string(sellerId) + ";" +
            to_string(isApproved) + ";" + to_string(isNew) + ";" + city + ";" + vin + ";" + to_string(mileage) + ";" + equipment + ";" +
            drive + ";" + engineType + ";" + to_string(horsepower) + ";" + opt_str;
    }
    void Car::deserialize(const string& line) {
        stringstream ss(line); string s;
        getline(ss, s, ';'); id = stoi(s);
        getline(ss, brand, ';'); getline(ss, model, ';');
        getline(ss, s, ';'); year = stoi(s);
        getline(ss, color, ';'); getline(ss, type, ';');
        getline(ss, s, ';'); engineVolume = stod(s);
        getline(ss, s, ';'); price = stod(s);
        getline(ss, s, ';'); isSold = stoi(s);
        getline(ss, s, ';'); sellerId = stoi(s);
        getline(ss, s, ';'); isApproved = stoi(s);
        getline(ss, s, ';'); isNew = stoi(s);
        getline(ss, city, ';'); getline(ss, vin, ';');
        getline(ss, s, ';'); mileage = stoi(s);
        getline(ss, equipment, ';');
        getline(ss, drive, ';');
        getline(ss, engineType, ';');
        getline(ss, s, ';'); horsepower = stoi(s);

        string opt_str; getline(ss, opt_str, ';');
        stringstream opt_ss(opt_str); string opt;
        options.clear();
        while (getline(opt_ss, opt, ',')) { if (!opt.empty()) options.push_back(opt); }
    }
    void Car::printHead() const {
        cout << "+----+------+--------------------+--------------------+------+------------------+--------------------+------------+-----------------+\n";
        cout << "| №  |  ID  | Марка              | Модель             | Год  | Цвет             | Тип                | Цена,$     | Город           |\n";
        cout << "+----+------+--------------------+--------------------+------+------------------+--------------------+------------+-----------------+\n";
    }
    void Car::print(int index) const {
        cout << "| " << setw(2) << right << index + 1 << " | " << setw(4) << right << id << " | "
            << setw(18) << left << (brand.length() > 18 ? brand.substr(0, 16) + ".." : brand) << " | "
            << setw(18) << left << (model.length() > 18 ? model.substr(0, 16) + ".." : model) << " | "
            << setw(4) << right << year << " | " << setw(16) << left << (color.length() > 16 ? color.substr(0, 14) + ".." : color) << " | "
            << setw(18) << left << (type.length() > 18 ? type.substr(0, 16) + ".." : type) << " | "
            << setw(10) << right << fixed << setprecision(2) << price << " | "
            << setw(15) << left << city << " |\n";
        cout << "+----+------+--------------------+--------------------+------+------------------+--------------------+------------+-----------------+\n";
    }
    void Car::printDetails(int index) const {
        system("cls");
        cout << "\n=========================================================================\n";
        cout << "                 ПОДРОБНАЯ ИНФОРМАЦИЯ ОБ АВТОМОБИЛЕ\n";
        cout << "-------------------------------------------------------------------------\n";
        cout << " Марка и модель:    " << brand << " " << model << "\n";
        cout << " Год выпуска:       " << year << "\n";
        cout << " Цвет:              " << color << "\n";
        cout << " Тип кузова:        " << type << "\n";
        cout << " Объём двигателя:   " << engineVolume << " л.\n";
        cout << " Тип двигателя:     " << engineType << "\n";
        cout << " Мощность:          " << horsepower << " л.с.\n";
        cout << " Привод:            " << drive << "\n";
        cout << " Цена:              " << price << " $\n";
        cout << " Город (Автосалон): " << city << "\n";
        cout << " VIN-номер:         " << vin << "\n";
        cout << " Состояние:         " << (isNew ? "НОВОЕ" : "БУ") << "\n";
        if (!isNew) cout << " Пробег:            " << mileage << " км.\n";
        else cout << " Пробег:            --- (новый автомобиль)\n";
        cout << " Комплектация:      " << utils::wrapText(equipment, 50) << "\n";
        cout << "-------------------------------------------------------------------------\n";
        cout << " Дополнительные опции:\n";
        if (options.empty()) cout << "   (нет дополнительных опций)\n";
        else for (size_t i = 0; i < options.size(); i++) cout << "   - " << utils::wrapText(options[i], 65) << "\n";
        cout << "=========================================================================\n";
        utils::pause();
    }

    // --- SoldCar ---
    string SoldCar::serialize() const {
        return to_string(id) + ";" + brand + ";" + model + ";" + to_string(year) + ";" + color + ";" + type + ";" +
            to_string(engineVolume) + ";" + to_string(price) + ";" + to_string(clientId) + ";" + seller + ";" + date + ";" + to_string(commission);
    }
    void SoldCar::deserialize(const string& line) {
        stringstream ss(line); string s;
        getline(ss, s, ';'); id = stoi(s);
        getline(ss, brand, ';'); getline(ss, model, ';');
        getline(ss, s, ';'); year = stoi(s);
        getline(ss, color, ';'); getline(ss, type, ';');
        getline(ss, s, ';'); engineVolume = stod(s);
        getline(ss, s, ';'); price = stod(s);
        getline(ss, s, ';'); clientId = stoi(s);
        getline(ss, seller, ';'); getline(ss, date, ';');
        getline(ss, s, ';'); commission = stod(s);
    }
    void SoldCar::printHead() const {
        cout << "+----+----+--------------+--------------+------+--------------+-------------+---------+------------+-----------------+--------------+\n";
        cout << "| №  | ID | Марка        | Модель       | Год  | Цвет         | Тип         | Цена,$  | Дата       | Покупатель      | Продавец     |\n";
        cout << "+----+----+--------------+--------------+------+--------------+-------------+---------+------------+-----------------+--------------+\n";
    }
    void SoldCar::print(int index) const {
        string buyerName = "Гость";
        if (clientId > 0) {
            auto c = AutoSalon::getInstance().getClients().findById(clientId);
            if (c) buyerName = utils::getInitials(c->getSurname(), c->getName(), c->getPatronymic());
        }
        cout << "| " << setw(2) << right << index + 1 << " | " << setw(2) << right << id << " | "
            << setw(12) << left << (brand.length() > 12 ? brand.substr(0, 10) + ".." : brand) << " | "
            << setw(12) << left << (model.length() > 12 ? model.substr(0, 10) + ".." : model) << " | "
            << setw(4) << right << year << " | " << setw(12) << left << (color.length() > 12 ? color.substr(0, 10) + ".." : color) << " | "
            << setw(11) << left << (type.length() > 11 ? type.substr(0, 9) + ".." : type) << " | "
            << setw(7) << right << fixed << setprecision(0) << price << " | "
            << setw(10) << left << date << " | " << setw(15) << left << buyerName << " | " << setw(12) << left << seller << " |\n";
        cout << "+----+----+--------------+--------------+------+--------------+-------------+---------+------------+-----------------+--------------+\n";
    }

    // --- Sale ---
    string Sale::serialize() const {
        return to_string(id) + ";" + to_string(carId) + ";" + to_string(clientId) + ";" + seller + ";" + date + ";" + to_string(commission);
    }
    void Sale::deserialize(const string& line) {
        stringstream ss(line); string s;
        getline(ss, s, ';'); id = stoi(s);
        getline(ss, s, ';'); carId = stoi(s);
        getline(ss, s, ';'); clientId = stoi(s);
        getline(ss, seller, ';'); getline(ss, date, ';');
        getline(ss, s, ';'); commission = stod(s);
    }
    void Sale::printHead() const {
        cout << "+----+----------+------------+----------------------+------------+------------------+\n";
        cout << "| №  | ID авто  | ID клиента | Продавец             | Дата       | Комиссия         |\n";
        cout << "+----+----------+------------+----------------------+------------+------------------+\n";
    }
    void Sale::print(int index) const {
        cout << "| " << setw(2) << right << index + 1 << " | " << setw(8) << right << carId << " | "
            << setw(10) << right << clientId << " | " << setw(20) << left << seller << " | "
            << setw(10) << left << date << " | " << setw(16) << right << fixed << setprecision(2) << commission << " |\n";
        cout << "+----+----------+------------+----------------------+------------+------------------+\n";
    }

    // --- Синглтон ---
    AutoSalon* AutoSalon::instance = nullptr;
    AutoSalon& AutoSalon::getInstance() { if (!instance) instance = new AutoSalon(); return *instance; }
}