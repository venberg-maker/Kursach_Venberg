#include "Header.h"

namespace venteh {

    void FileManager::loadAll() {
        auto& salon = AutoSalon::getInstance();
        ifstream f;
        string line;

        try {
            f.open("cars.txt");
            if (!f.is_open()) {
                throw FileException("Не удалось открыть файл cars.txt. Возможно, он поврежден.");
            }
            while (getline(f, line)) {
                if (line.length() < 5) continue;
                try {
                    auto car = make_shared<Car>();
                    car->deserialize(line);
                    salon.getCars().add(car);
                    salon.setNextCarId(car->getId());
                }
                catch (...) {}
            }
            f.close();
        }
        catch (const FileException& e) {
            cout << "\n[ПРЕДУПРЕЖДЕНИЕ] " << e.what() << "\n";
            cout << "Программа создаст пустой список автомобилей.\n";
        }

        f.open("clients.txt");
        if (f.is_open()) {
            while (getline(f, line)) {
                if (line.length() < 5) continue;
                try {
                    auto c = make_shared<Client>();
                    c->deserialize(line);
                    salon.getClients().add(c);
                    salon.setNextClientId(c->getId());
                }
                catch (...) {}
            }
            f.close();
        }

        f.open("users.txt");
        if (f.is_open()) {
            while (getline(f, line)) {
                if (line.length() < 5) continue;
                try {
                    salon.getUsers().add(User::fromLine(line));
                }
                catch (...) {}
            }
            f.close();
        }

        if (salon.getUsers().size() == 0) {
            string hash = utils::makePasswordHash("admin");
            salon.getUsers().add(make_shared<User>(salon.getNextClientId(), "admin", hash, "admin", -1));
        }

        f.open("sold_cars.txt");
        if (f.is_open()) {
            while (getline(f, line)) {
                if (line.length() < 5) continue;
                try {
                    auto sc = make_shared<SoldCar>();
                    sc->deserialize(line);
                    salon.getSoldCars().add(sc);
                }
                catch (...) {}
            }
            f.close();
        }

        f.open("sales.txt");
        if (f.is_open()) {
            while (getline(f, line)) {
                if (line.length() < 5) continue;
                try {
                    auto s = make_shared<Sale>();
                    s->deserialize(line);
                    salon.getSales().add(s);
                    salon.setNextSaleId(s->getId());
                }
                catch (...) {}
            }
            f.close();
        }
    }

    void FileManager::saveAll() {
        auto& salon = AutoSalon::getInstance();
        ofstream f;

        f.open("cars.txt");
        for (auto& c : salon.getCars().getAll()) f << *c << endl;
        f.close();

        f.open("clients.txt");
        for (auto& c : salon.getClients().getAll()) f << *c << endl;
        f.close();

        f.open("users.txt");
        for (auto& u : salon.getUsers().getAll()) f << *u << endl;
        f.close();

        f.open("sold_cars.txt");
        for (auto& c : salon.getSoldCars().getAll()) f << *c << endl;
        f.close();

        f.open("sales.txt");
        for (auto& s : salon.getSales().getAll()) f << *s << endl;
        f.close();
    }
}