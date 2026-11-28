#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace venteh {

    // Исключения
    class AutoSalonException : public exception {
    protected: string message;
    public:
        AutoSalonException(const string& msg) : message(msg) {}
        const char* what() const noexcept override { return message.c_str(); }
    };
    class ValidationException : public AutoSalonException {
    public: ValidationException(const string& msg) : AutoSalonException("Ошибка валидации: " + msg) {}
    };
    class AuthException : public AutoSalonException {
    public: AuthException(const string& msg) : AutoSalonException("Ошибка авторизации: " + msg) {}
    };
    class FileException : public AutoSalonException {
    public: FileException(const string& msg) : AutoSalonException("Ошибка файла: " + msg) {}
    };
    class LimitException : public AutoSalonException {
    public: LimitException(const string& msg) : AutoSalonException("Ошибка лимита: " + msg) {}
    };

    // Утилиты
    namespace utils {
        void gotoxy(int x, int y);
        void setColor(int color);
        void pause();
        string getCurrentDate();
        bool isPhoneValid(const string& phone);
        string getRandomCity();
        string getInitials(const string& surname, const string& name, const string& patr);
        string wrapText(const string& text, size_t width);
        int inputIntSafe(int min, int max);
        int readInt(const string& prompt, int lo, int hi);
        string generateRandomPassword(int length);
        string sha256_sim(const string& input);
        string makePasswordHash(const string& password);
        bool verifyPassword(const string& password, const string& stored);
    }

    // Базовые классы
    class Entity {
    protected:
        int id;
        static int& counter() { static int n = 0; return n; }
    public:
        Entity() : id(0) { counter()++; }
        Entity(int id) : id(id) { counter()++; }
        virtual ~Entity() = default;
        int getId() const { return id; }
        void setId(int newId) { id = newId; }

        friend ostream& operator<<(ostream& os, const Entity& e) { return os << e.serialize(); }
        friend istream& operator>>(istream& is, Entity& e) {
            string line;
            if (!getline(is, line)) return is;
            try { e.deserialize(line); }
            catch (...) { is.setstate(ios::failbit); }
            return is;
        }
        virtual string serialize() const = 0;
        virtual void deserialize(const string& line) = 0;
    };

    class Person : public Entity {
    protected:
        string surname, name, patronymic, address, phone;
    public:
        Person() : Entity() {}
        Person(int id, const string& sur, const string& n, const string& pat, const string& addr, const string& ph)
            : Entity(id), surname(sur), name(n), patronymic(pat), address(addr), phone(ph) {
        }

        string getFullName() const { return surname + " " + name; }
        string getSurname() const { return surname; }
        string getName() const { return name; }
        string getPatronymic() const { return patronymic; }
        string getAddress() const { return address; }
        string getPhone() const { return phone; }

        void setSurname(const string& s) { surname = s; }
        void setName(const string& n) { name = n; }
        void setPatronymic(const string& p) { patronymic = p; }
        void setAddress(const string& a) { address = a; }
        void setPhone(const string& p) { phone = p; }

        virtual void print(int index) const = 0;
        virtual void printHead() const = 0;
    };

    class Client : public Person {
    public:
        Client() : Person() {}
        Client(int id, const string& sur, const string& n, const string& pat, const string& addr, const string& ph)
            : Person(id, sur, n, pat, addr, ph) {
        }

        string serialize() const override;
        void deserialize(const string& line) override;
        void print(int index) const override;
        void printHead() const override;
    };

    class User : public Person {
    protected:
        string login, passwordHash, role;
        int clientId;
    public:
        User() : Person(), clientId(-1) { role = "user"; }
        User(int id, const string& log, const string& hash, const string& r, int cid)
            : Person(id, "", "", "", "", ""), clientId(cid), login(log), passwordHash(hash), role(r) {
        }

        static shared_ptr<User> fromLine(const string& line);
        string serialize() const override;
        void deserialize(const string& line) override;

        string getLogin() const { return login; }
        string getRole() const { return role; }
        int getClientId() const { return clientId; }
        string getHash() const { return passwordHash; }
        void print(int index) const override {}
        void printHead() const override {}
    };

    class Vehicle : public Entity {
    protected:
        int year;
        string brand, model, color, type;
        double engineVolume, price;
    public:
        Vehicle() : Entity(), year(0), engineVolume(0), price(0) {}
        Vehicle(int id, const string& br, const string& mod, int y, const string& col, const string& typ, double eng, double pr)
            : Entity(id), year(y), brand(br), model(mod), color(col), type(typ), engineVolume(eng), price(pr) {
        }

        string getBrand() const { return brand; }
        string getModel() const { return model; }
        int getYear() const { return year; }
        string getColor() const { return color; }
        string getType() const { return type; }
        double getEngineVolume() const { return engineVolume; }
        double getPrice() const { return price; }

        void setBrand(const string& b) { brand = b; }
        void setModel(const string& m) { model = m; }
        void setYear(int y) { year = y; }
        void setColor(const string& c) { color = c; }
        void setType(const string& t) { type = t; }
        void setEngineVolume(double e) { engineVolume = e; }
        void setPrice(double p) { price = p; }

        virtual void print(int index) const = 0;
        virtual void printHead() const = 0;
    };

    class Car : public Vehicle {
    private:
        bool isSold, isApproved;
        int sellerId;
        bool isNew;
        string city, vin;
        int mileage;
        string equipment;
        vector<string> options;
        string drive;
        string engineType;
        int horsepower;

    public:
        Car() : Vehicle(), isSold(false), isApproved(true), sellerId(0), isNew(false), mileage(0), horsepower(0) {
            city = "Минск"; vin = "UNKNOWN"; equipment = "Базовая"; drive = "Передний"; engineType = "Бензин";
        }
        Car(int id, const string& br, const string& mod, int y, const string& col, const string& typ, double eng, double pr, bool sold, int sid, bool appr,
            bool is_new, const string& c, const string& v, int mil, const string& equip, vector<string> opts,
            const string& drv, const string& engTyp, int hp)
            : Vehicle(id, br, mod, y, col, typ, eng, pr), isSold(sold), isApproved(appr), sellerId(sid),
            isNew(is_new), mileage(mil), city(c), vin(v), equipment(equip), options(opts),
            drive(drv), engineType(engTyp), horsepower(hp) {
        }

        bool getIsSold() const { return isSold; }
        bool getIsApproved() const { return isApproved; }
        int getSellerId() const { return sellerId; }
        void setApproved(bool a) { isApproved = a; }
        void setSold(bool s) { isSold = s; }
        bool getIsNew() const { return isNew; }
        string getCity() const { return city; }
        void setCity(const string& c) { city = c; }
        string getVin() const { return vin; }
        int getMileage() const { return mileage; }
        string getEquipment() const { return equipment; }
        vector<string> getOptions() const { return options; }
        string getDrive() const { return drive; }
        string getEngineType() const { return engineType; }
        int getHorsepower() const { return horsepower; }

        string serialize() const override;
        void deserialize(const string& line) override;
        void print(int index) const override;
        void printHead() const override;
        void printDetails(int index) const;
    };

    class SoldCar : public Car {
    private:
        int clientId;
        string seller, date;
        double commission;
    public:
        SoldCar() : Car(), clientId(-1), commission(0.0) {}
        SoldCar(const Car& c, int cid, const string& sel, const string& d, double comm)
            : Car(c.getId(), c.getBrand(), c.getModel(), c.getYear(), c.getColor(), c.getType(), c.getEngineVolume(), c.getPrice(), true, c.getSellerId(), true,
                c.getIsNew(), c.getCity(), c.getVin(), c.getMileage(), c.getEquipment(), c.getOptions(), c.getDrive(), c.getEngineType(), c.getHorsepower()),
            clientId(cid), commission(comm), seller(sel), date(d) {
        }

        int getClientId() const { return clientId; }
        string getSeller() const { return seller; }
        string getDate() const { return date; }
        double getCommission() const { return commission; }

        string serialize() const override;
        void deserialize(const string& line) override;
        void print(int index) const override;
        void printHead() const override;
    };

    class Sale : public Entity {
    private:
        int carId, clientId;
        string seller, date;
        double commission;
    public:
        Sale() : Entity(), carId(0), clientId(0), commission(0.0) {}
        Sale(int id, int cid, int clid, const string& sel, const string& d, double comm)
            : Entity(id), carId(cid), clientId(clid), commission(comm), seller(sel), date(d) {
        }

        int getCarId() const { return carId; }
        int getClientId() const { return clientId; }
        string getSeller() const { return seller; }
        string getDate() const { return date; }
        double getCommission() const { return commission; }

        string serialize() const override;
        void deserialize(const string& line) override;
        void print(int index) const;
        void printHead() const;
    };

    // Шаблонный класс
    template <typename T>
    class Repository {
    private:
        vector<shared_ptr<T>> items;
    public:
        void add(shared_ptr<T> item) { items.push_back(item); }
        bool remove(int id) {
            auto it = remove_if(items.begin(), items.end(), [id](shared_ptr<T> i) { return i->getId() == id; });
            if (it != items.end()) { items.erase(it, items.end()); return true; }
            return false;
        }
        shared_ptr<T> findById(int id) const {
            for (auto& i : items) { if (i->getId() == id) return i; }
            return nullptr;
        }
        template <typename Pred>
        vector<shared_ptr<T>> filter(Pred pred) const {
            vector<shared_ptr<T>> res;
            for (auto& i : items) if (pred(*i)) res.push_back(i);
            return res;
        }
        vector<shared_ptr<T>>& getAll() { return items; }
        const vector<shared_ptr<T>>& getAll() const { return items; }
        size_t size() const { return items.size(); }
    };

    // Синглтон
    class AutoSalon {
    private:
        static AutoSalon* instance;
        Repository<Car> carRepo;
        Repository<SoldCar> soldCarRepo;
        Repository<Client> clientRepo;
        Repository<Sale> saleRepo;
        Repository<User> userRepo;
        int nextCarId, nextClientId, nextSaleId;
        AutoSalon() : nextCarId(1), nextClientId(1), nextSaleId(1) {}
    public:
        static AutoSalon& getInstance();
        AutoSalon(const AutoSalon&) = delete;
        AutoSalon& operator=(const AutoSalon&) = delete;
        Repository<Car>& getCars() { return carRepo; }
        Repository<SoldCar>& getSoldCars() { return soldCarRepo; }
        Repository<Client>& getClients() { return clientRepo; }
        Repository<Sale>& getSales() { return saleRepo; }
        Repository<User>& getUsers() { return userRepo; }
        int getNextCarId() { return nextCarId++; }
        int getNextClientId() { return nextClientId++; }
        int getNextSaleId() { return nextSaleId++; }
        void setNextCarId(int id) { if (id >= nextCarId) nextCarId = id + 1; }
        void setNextClientId(int id) { if (id >= nextClientId) nextClientId = id + 1; }
        void setNextSaleId(int id) { if (id >= nextSaleId) nextSaleId = id + 1; }
    };

    // Сервисы
    class FileManager {
    public:
        static void loadAll();
        static void saveAll();
    };

    class AuthService {
    public:
        static bool loginExists(const string& login);
        static bool loginUser(const string& log, const string& pwd, string& role, int& clientId);
        static void registerUser();
    };

    class InputHelper {
    public:
        static void clearBuffer();
        static string inputLine(const string& prompt);
        static string inputPassword(const string& prompt);
    };

    // Логика
    namespace Logic {
        void showCars(); void showNewCars(); void showUsedCars();
        void showClients(); void showSales(); void showSoldCars();
        void addCar(); void editCar(); void deleteCar(); void moveCarToCity();
        void addClient(); void editClient(); void deleteClient();
        void addSale(); void buyCar(int clientId); void moderation();
        void searchByBrand(); void searchByPrice(); void searchByYear(); void searchByEngineVolume(); void searchByCity();
        void sortByPriceAsc(); void top5();
        void sellMyCar(int clientId); void viewMyInfo(int clientId); void editMyInfo(int clientId); void removeMyCar(int clientId); void showMyCars(int clientId);
    }

    class MenuManager {
    public:
        static int selectMenuItem(int startY, const char* items[], int itemCount, const string& title);
        static void displayMenuItem(int y, const string& text, bool isSelected);
        static bool showMainMenu(); static void adminMenu(); static void userMenu(int clientId); static void userLoginMenu();
        static void viewDataMenu(); static void addMenu(); static void editMenu(); static void deleteMenu(); static void searchMenu(); static void sortMenuAdmin();
    };
}