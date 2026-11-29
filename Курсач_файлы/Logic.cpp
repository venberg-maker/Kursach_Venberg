#include "Header.h"

namespace venteh {

    namespace Logic {
        void showUsedCars() {
            system("cls");
            auto& list = AutoSalon::getInstance().getCars().getAll();
            cout << "\n    Автомобили в наличии (БУ) \n";
            bool hasCars = false;
            for (auto& c : list) if (c->getIsApproved() && !c->getIsSold() && !c->getIsNew()) hasCars = true;
            if (!hasCars) { cout << "Нет БУ автомобилей.\n"; utils::pause(); return; }

            if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) {
                if (list[i]->getIsApproved() && !list[i]->getIsSold() && !list[i]->getIsNew()) list[i]->print(i);
            }
            cout << "\nВведите номер авто из списка для подробной информации (или 0 для выхода): ";
            int num = utils::inputIntSafe(0, 999);
            if (num > 0 && num <= (int)list.size()) list[num - 1]->printDetails(num - 1);
        }

        void showNewCars() {
            system("cls");
            auto& list = AutoSalon::getInstance().getCars().getAll();
            map<string, vector<shared_ptr<Car>>> warehouse;
            for (auto& c : list) {
                if (c->getIsApproved() && !c->getIsSold() && c->getIsNew()) {
                    string key = string(c->getBrand()) + "|" + c->getModel() + "|" + to_string(c->getYear()) + "|" + c->getCity();
                    warehouse[key].push_back(c);
                }
            }

            if (warehouse.empty()) { cout << "Нет новых автомобилей на складе.\n"; utils::pause(); return; }
            cout << "\n    Новые автомобили (Склад) \n";
            cout << "+----+--------------------+--------------------+------+--------------+---------------+------------+-----------------+----------+\n";
            cout << "| №  | Марка              | Модель             | Год  | Цвет         | Тип           | Цена,$     | Город           | Кол-во   |\n";
            cout << "+----+--------------------+--------------------+------+--------------+---------------+------------+-----------------+----------+\n";

            vector<shared_ptr<Car>> uniqueCars;
            for (auto& pair : warehouse) {
                auto& cars = pair.second; auto c = cars[0]; uniqueCars.push_back(c); int count = cars.size();
                cout << "| " << setw(2) << right << uniqueCars.size() << " | "
                    << setw(18) << left << c->getBrand() << " | " << setw(18) << left << c->getModel() << " | "
                    << setw(4) << right << c->getYear() << " | " << setw(12) << left << c->getColor() << " | "
                    << setw(13) << left << c->getType() << " | " << setw(10) << right << fixed << setprecision(2) << c->getPrice() << " | "
                    << setw(15) << left << c->getCity() << " | " << setw(8) << right << count << " |\n";
                cout << "+----+--------------------+--------------------+------+--------------+---------------+------------+-----------------+----------+\n";
            }
            cout << "\nВведите номер авто из списка для подробной информации (или 0 для выхода): ";
            int num = utils::inputIntSafe(0, 999);
            if (num > 0 && num <= (int)uniqueCars.size()) uniqueCars[num - 1]->printDetails(num - 1);
        }

        void showCars() { showUsedCars(); }

        void showClients() {
            system("cls");
            auto& list = AutoSalon::getInstance().getClients().getAll();
            if (list.empty()) { cout << "Список клиентов пуст\n"; utils::pause(); return; }
            cout << "\n    Клиенты \n"; if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) list[i]->print(i);
            utils::pause();
        }

        void showSales() {
            system("cls");
            auto& list = AutoSalon::getInstance().getSales().getAll();
            if (list.empty()) { cout << "Список продаж пуст\n"; utils::pause(); return; }
            cout << "\n    Продажи \n"; if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) list[i]->print(i);
            utils::pause();
        }

        void showSoldCars() {
            system("cls");
            auto& list = AutoSalon::getInstance().getSoldCars().getAll();
            if (list.empty()) { cout << "Список проданных пуст\n"; utils::pause(); return; }
            cout << "\n    ПРОДАННЫЕ АВТОМОБИЛИ\n"; if (!list.empty()) list[0]->printHead();

            double rev = 0, comm = 0;
            for (size_t i = 0; i < list.size(); i++) { list[i]->print(i); rev += list[i]->getPrice(); comm += list[i]->getCommission(); }
            cout << "\nВсего продано: " << list.size() << "\nВыручка: " << rev << " $\nКомиссия: " << comm << " $\n";
            utils::pause();
        }

        void addCar() {
            system("cls");
            cout << "\n    Добавление нового автомобиля (АДМИНИСТРАТОР) \n";

            auto& salon = AutoSalon::getInstance();
            int id = salon.getNextCarId();
            cout << "Автоматически присвоен ID (для первой машины): " << id << endl;

            int year, mileage = 0; double eng, pr; bool isNew;
            string drv, engT; int hp;

            cout << "Это новый автомобиль? (1 - Да, 0 - БУ): "; cin >> isNew; InputHelper::clearBuffer();

            string br = InputHelper::inputLine("Марка: ");
            string mod = InputHelper::inputLine("Модель: ");

            try {
                do {
                    cout << "Год выпуска: "; cin >> year; InputHelper::clearBuffer();
                    if (year < 1900 || year > 2026) throw ValidationException("Год должен быть от 1900 до 2026");
                } while (year < 1900 || year > 2026);
            }
            catch (const ValidationException& e) {
                cout << e.what() << ". Попробуйте снова.\n";
                return; 
            }

            string col = InputHelper::inputLine("Цвет: ");
            string typ = InputHelper::inputLine("Тип кузова: ");

            cout << "Выберите город:\n1. Минск\n2. Гомель\n3. Брест\n4. Витебск\n5. Гродно\n6. Могилев\nВыбор: ";
            int cityChoice = utils::inputIntSafe(1, 6);
            const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };
            string city = cities[cityChoice - 1];

            string vin = InputHelper::inputLine("VIN-номер: ");
            if (!isNew) { do { cout << "Пробег (км): "; cin >> mileage; InputHelper::clearBuffer(); if (mileage <= 0) cout << "Ошибка!\n"; } while (mileage <= 0); }
            else mileage = 0;

            string equip = InputHelper::inputLine("Комплектация: ");

            vector<string> opts; cout << "\nВведите доп. опции (Enter для завершения):\n";
            while (true) {
                string opt = InputHelper::inputLine("Опция: ");
                if (opt.empty()) break;
                opts.push_back(opt);
            }

            do { cout << "Объём двигателя: "; cin >> eng; InputHelper::clearBuffer(); if (eng <= 0) cout << "Ошибка!\n"; } while (eng <= 0);

            drv = InputHelper::inputLine("Привод: ");
            engT = InputHelper::inputLine("Тип двигателя: ");
            do { cout << "Лошадиные силы: "; cin >> hp; InputHelper::clearBuffer(); } while (hp <= 0);
            do { cout << "Цена ($): "; cin >> pr; InputHelper::clearBuffer(); if (pr <= 0) cout << "Ошибка!\n"; } while (pr <= 0);

            cout << "\n1. Автосалон\n2. Клиент\nВыбор: "; int sChoice; cin >> sChoice; InputHelper::clearBuffer();
            int sellerId = 0;
            if (sChoice == 2) {
                system("cls"); auto& cls = salon.getClients().getAll(); if (!cls.empty()) cls[0]->printHead();
                for (size_t i = 0; i < cls.size(); i++) cls[i]->print(i);
                cout << "ID клиента-продавца: "; cin >> sellerId; InputHelper::clearBuffer();
            }

            cout << "\nСколько таких автомобилей добавить на склад? (по умолчанию 1): ";
            int count;
            if (!(cin >> count) || count < 1) {
                count = 1;
            }
            InputHelper::clearBuffer();

            for (int i = 0; i < count; i++) {
                int currentId = salon.getNextCarId();
                salon.getCars().add(make_shared<Car>(currentId, br, mod, year, col, typ, eng, pr, false, sellerId, true, isNew, city, vin, mileage, equip, opts, drv, engT, hp));
            }

            FileManager::saveAll();
            cout << "\nУспешно добавлено автомобилей: " << count << " шт.!\n";
            utils::pause();
        }

        void moveCarToCity() {
            system("cls");
            auto& list = AutoSalon::getInstance().getCars().getAll();
            if (list.empty()) { cout << "Список пуст.\n"; utils::pause(); return; }

            cout << "    Все автомобили \n"; list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) list[i]->print(i);

            cout << "\nНомер авто для перевозки (1-" << (int)list.size() << "): ";
            int num = utils::inputIntSafe(1, (int)list.size());
            auto car = list[num - 1];

            cout << "Текущий город: " << car->getCity() << "\n";
            cout << "Выберите новый город:\n1. Минск\n2. Гомель\n3. Брест\n4. Витебск\n5. Гродно\n6. Могилев\nВыбор: ";
            int cityChoice = utils::inputIntSafe(1, 6);
            const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };

            car->setCity(cities[cityChoice - 1]);
            FileManager::saveAll();
            cout << "\nАвтомобиль успешно перевезён в " << car->getCity() << "!\n";
            utils::pause();
        }

        void editCar() {
            system("cls");
            auto& list = AutoSalon::getInstance().getCars().getAll();
            if (list.empty()) { cout << "Список пуст.\n"; utils::pause(); return; }
            cout << "    Все автомобили \n"; list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) list[i]->print(i);

            cout << "\nНомер авто для изменения (1-" << (int)list.size() << "): ";
            int num = utils::inputIntSafe(1, (int)list.size());
            auto car = list[num - 1];

            system("cls"); cout << "    Текущие данные\n"; car->printHead(); car->print(num - 1);
            cout << "\n1. Марка\n2. Модель\n3. Год\n4. Цвет\n5. Тип\n6. Объём\n7. Цена\n0. Отмена\nВыбор: ";
            int f = utils::inputIntSafe(0, 7);
            if (f == 0) return;

            int y; double d;
            switch (f) {
            case 1: car->setBrand(InputHelper::inputLine("Новая марка: ")); break;
            case 2: car->setModel(InputHelper::inputLine("Новая модель: ")); break;
            case 3: cout << "Новый год: "; cin >> y; InputHelper::clearBuffer(); car->setYear(y); break;
            case 4: car->setColor(InputHelper::inputLine("Новый цвет: ")); break;
            case 5: car->setType(InputHelper::inputLine("Новый тип: ")); break;
            case 6: cout << "Новый объём: "; cin >> d; InputHelper::clearBuffer(); car->setEngineVolume(d); break;
            case 7: cout << "Новая цена: "; cin >> d; InputHelper::clearBuffer(); car->setPrice(d); break;
            }
            FileManager::saveAll(); cout << "Успешно обновлено!\n"; utils::pause();
        }

        void deleteCar() {
            system("cls");
            auto& list = AutoSalon::getInstance().getCars().getAll();
            if (list.empty()) { cout << "Список пуст.\n"; utils::pause(); return; }
            cout << "    Все автомобили \n"; list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) list[i]->print(i);

            cout << "\nНомер авто для удаления (1-" << (int)list.size() << "): ";
            int num = utils::inputIntSafe(1, (int)list.size());
            cout << "\nУдалить? (1-Да/0-Нет): ";
            int c = utils::inputIntSafe(0, 1);
            if (c == 1) { AutoSalon::getInstance().getCars().remove(list[num - 1]->getId()); FileManager::saveAll(); cout << "Удалено!\n"; }
            utils::pause();
        }

        void buyCar(int clientId) {
            system("cls");
            cout << "\n    ПОКУПКА АВТОМОБИЛЯ \n";
            cout << "Какое авто вы хотите купить?\n";
            cout << "1. Новое (со склада)\n";
            cout << "2. Б/У (из наличия)\n";
            cout << "0. Назад\nВыбор: ";
            int typeChoice = utils::inputIntSafe(0, 2);

            if (typeChoice == 0) return;

            auto& salon = AutoSalon::getInstance();
            string date = utils::getCurrentDate();
            string selName = "Автосалон";

            if (typeChoice == 1) {
                system("cls");
                auto& list = salon.getCars().getAll();
                map<string, vector<shared_ptr<Car>>> warehouse;
                for (auto& c : list) {
                    if (c->getIsApproved() && !c->getIsSold() && c->getIsNew()) {
                        string key = string(c->getBrand()) + "|" + c->getModel() + "|" + to_string(c->getYear()) + "|" + c->getCity();
                        warehouse[key].push_back(c);
                    }
                }

                if (warehouse.empty()) { cout << "На складе нет новых автомобилей.\n"; utils::pause(); return; }

                cout << "\n    Новые автомобили (Склад) \n";
                cout << "+----+--------------------+--------------------+------+--------------+---------------+------------+-----------------+----------+\n";
                cout << "| №  | Марка              | Модель             | Год  | Цвет         | Тип           | Цена,$     | Город           | Кол-во   |\n";
                cout << "+----+--------------------+--------------------+------+--------------+---------------+------------+-----------------+----------+\n";

                vector<shared_ptr<Car>> uniqueCars;
                for (auto& pair : warehouse) {
                    auto& cars = pair.second; auto c = cars[0]; uniqueCars.push_back(c); int count = cars.size();
                    cout << "| " << setw(2) << right << uniqueCars.size() << " | "
                        << setw(18) << left << c->getBrand() << " | " << setw(18) << left << c->getModel() << " | "
                        << setw(4) << right << c->getYear() << " | " << setw(12) << left << c->getColor() << " | "
                        << setw(13) << left << c->getType() << " | " << setw(10) << right << fixed << setprecision(2) << c->getPrice() << " | "
                        << setw(15) << left << c->getCity() << " | " << setw(8) << right << count << " |\n";
                    cout << "+----+--------------------+--------------------+------+--------------+---------------+------------+-----------------+----------+\n";
                }

                cout << "\nВведите номер авто для покупки (или 0 для выхода): ";
                int num = utils::inputIntSafe(1, (int)uniqueCars.size());
                auto chosenModel = uniqueCars[num - 1];

                string key = string(chosenModel->getBrand()) + "|" + chosenModel->getModel() + "|" + to_string(chosenModel->getYear()) + "|" + chosenModel->getCity();
                auto availableCars = warehouse[key];
                int maxAvailable = availableCars.size();

                cout << "\nСколько штук вы хотите купить? (Доступно: " << maxAvailable << "): ";
                int quantity = utils::inputIntSafe(1, maxAvailable);

                double totalPrice = chosenModel->getPrice() * quantity;
                cout << "\nИтого к оплате: " << totalPrice << " $\n";

                cout << "\nВ какой город вам привезти автомобили?\n1. Минск\n2. Гомель\n3. Брест\n4. Витебск\n5. Гродно\n6. Могилев\nВыбор: ";
                int cityChoice = utils::inputIntSafe(1, 6);
                const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };
                string deliveryCity = cities[cityChoice - 1];

                cout << "\nПодтвердите покупку " << quantity << " шт. с доставкой в " << deliveryCity << " (1-Да/0-Нет): ";
                if (utils::inputIntSafe(0, 1) != 1) return;

                for (int i = 0; i < quantity; i++) {
                    auto carToSell = availableCars[i];
                    carToSell->setCity(deliveryCity);

                    salon.getSoldCars().add(make_shared<SoldCar>(*carToSell, clientId, selName, date, 0.0));
                    salon.getSales().add(make_shared<Sale>(salon.getNextSaleId(), carToSell->getId(), clientId, selName, date, 0.0));
                    salon.getCars().remove(carToSell->getId());
                }

                FileManager::saveAll();
                cout << "\nПоздравляем! Вы купили " << quantity << " новых авто!\nДата: " << date << "\nДоставка в: " << deliveryCity << "\n";
                utils::pause();

            }
            else {
                system("cls");
                vector<shared_ptr<Car>> avail;
                for (auto& c : salon.getCars().getAll()) {
                    if (c->getIsApproved() && !c->getIsSold() && !c->getIsNew()) avail.push_back(c);
                }
                if (avail.empty()) { cout << "Нет БУ автомобилей в наличии!\n"; utils::pause(); return; }

                cout << "\n    Доступные БУ автомобили \n";
                avail[0]->printHead();
                for (size_t i = 0; i < avail.size(); i++) avail[i]->print(i);

                cout << "\nВведите номер для покупки (1-" << (int)avail.size() << "): ";
                int num = utils::inputIntSafe(1, (int)avail.size());
                auto chosen = avail[num - 1];

                double comm = (chosen->getSellerId() > 0) ? chosen->getPrice() * 0.1 : 0.0;
                if (comm > 0) cout << "Комиссия: " << comm << " $ (10%)\n";

                cout << "\nВ какой город вам привезти автомобиль?\n1. Минск\n2. Гомель\n3. Брест\n4. Витебск\n5. Гродно\n6. Могилев\nВыбор: ";
                int cityChoice = utils::inputIntSafe(1, 6);
                const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };
                string deliveryCity = cities[cityChoice - 1];

                cout << "\nПодтвердите покупку с доставкой в " << deliveryCity << " (1-Да/0-Нет): ";
                if (utils::inputIntSafe(0, 1) != 1) return;

                if (chosen->getSellerId() > 0) {
                    auto c = salon.getClients().findById(chosen->getSellerId());
                    if (c) selName = c->getFullName();
                }

                chosen->setCity(deliveryCity);

                salon.getSoldCars().add(make_shared<SoldCar>(*chosen, clientId, selName, date, comm));
                salon.getSales().add(make_shared<Sale>(salon.getNextSaleId(), chosen->getId(), clientId, selName, date, comm));
                salon.getCars().remove(chosen->getId());
                FileManager::saveAll();

                cout << "\nПоздравляем! Автомобиль куплен!\nДата: " << date << "\nДоставка оформлена в город: " << deliveryCity << "\n";
                utils::pause();
            }
        }

        void moderation() {
            system("cls"); auto& salon = AutoSalon::getInstance(); vector<shared_ptr<Car>> pending;
            for (auto& c : salon.getCars().getAll()) if (c->getSellerId() > 0 && !c->getIsApproved() && !c->getIsSold()) pending.push_back(c);
            if (pending.empty()) { cout << "Нет объявлений на модерации.\n"; utils::pause(); return; }

            cout << "\n    ОБЪЯВЛЕНИЯ НА МОДЕРАЦИИ \n"; pending[0]->printHead();
            for (size_t i = 0; i < pending.size(); i++) pending[i]->print(i);

            cout << "\n1. Подтвердить\n2. Отклонить\n0. Назад\nВыбор: ";
            int act = utils::inputIntSafe(0, 2); if (act == 0) return;
            cout << "Номер (1-" << (int)pending.size() << "): ";
            int num = utils::inputIntSafe(1, (int)pending.size());

            if (act == 1) { pending[num - 1]->setApproved(true); cout << "Одобрено!\n"; }
            else { salon.getCars().remove(pending[num - 1]->getId()); cout << "Удалено!\n"; }
            FileManager::saveAll(); utils::pause();
        }

        void sellMyCar(int clientId) {
            system("cls"); cout << "\n    ВЫСТАВЛЕНИЕ АВТО НА ПРОДАЖУ \n";
            auto& salon = AutoSalon::getInstance(); int id = salon.getNextCarId(); cout << "ID: " << id << "\n";

            int year, mileage = 0; double eng, pr;
            string drv, engT; int hp;

            string br = InputHelper::inputLine("Марка: ");
            string mod = InputHelper::inputLine("Модель: ");

            do { cout << "Год: "; cin >> year; InputHelper::clearBuffer(); } while (year < 1900 || year > 2026);

            string col = InputHelper::inputLine("Цвет: ");
            string typ = InputHelper::inputLine("Тип кузова: ");

            cout << "Город:\n1. Минск\n2. Гомель\n3. Брест\n4. Витебск\n5. Гродно\n6. Могилев\nВыбор: ";
            int cityChoice = utils::inputIntSafe(1, 6);
            const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };
            string city = cities[cityChoice - 1];

            string vin = InputHelper::inputLine("VIN-номер: ");
            do { cout << "Пробег (км): "; cin >> mileage; InputHelper::clearBuffer(); } while (mileage <= 0);
            string equip = InputHelper::inputLine("Комплектация: ");

            vector<string> opts; cout << "\nВведите доп. опции (Enter для завершения):\n";
            while (true) {
                string opt = InputHelper::inputLine("Опция: ");
                if (opt.empty()) break;
                opts.push_back(opt);
            }

            do { cout << "Объём двигателя: "; cin >> eng; InputHelper::clearBuffer(); } while (eng <= 0);

            drv = InputHelper::inputLine("Привод: ");
            engT = InputHelper::inputLine("Тип двигателя: ");
            do { cout << "Лошадиные силы: "; cin >> hp; InputHelper::clearBuffer(); } while (hp <= 0);
            do { cout << "Цена ($): "; cin >> pr; InputHelper::clearBuffer(); } while (pr <= 0);

            salon.getCars().add(make_shared<Car>(id, br, mod, year, col, typ, eng, pr, false, clientId, false, false, city, vin, mileage, equip, opts, drv, engT, hp));
            FileManager::saveAll(); cout << "\nОтправлено на модерацию!\n"; utils::pause();
        }

        void searchByBrand() {
            system("cls");
            string b = InputHelper::inputLine("Марка: ");
            auto& list = AutoSalon::getInstance().getCars().getAll(); bool found = false;
            cout << "\nРезультаты:\n"; if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) {
                if (list[i]->getIsApproved() && !list[i]->getIsSold() && list[i]->getBrand() == b) {
                    list[i]->print(i); found = true;
                }
            }
            if (!found) cout << "Не найдено.\n";
            utils::pause();
        }

        void searchByPrice() {
            system("cls"); double minP, maxP;
            cout << "Мин цена: "; cin >> minP; cout << "Макс цена: "; cin >> maxP; InputHelper::clearBuffer();
            auto& list = AutoSalon::getInstance().getCars().getAll(); bool found = false;
            cout << "\nРезультаты:\n"; if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) if (list[i]->getIsApproved() && !list[i]->getIsSold() && list[i]->getPrice() >= minP && list[i]->getPrice() <= maxP) { list[i]->print(i); found = true; }
            if (!found) cout << "Не найдено.\n"; utils::pause();
        }

        void searchByCity() {
            system("cls");
            cout << "Выберите город для поиска:\n1. Минск\n2. Гомель\n3. Брест\n4. Витебск\n5. Гродно\n6. Могилев\nВыбор: ";
            int cityChoice = utils::inputIntSafe(1, 6);
            const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };
            string target = cities[cityChoice - 1];

            auto& list = AutoSalon::getInstance().getCars().getAll(); bool found = false;
            cout << "\nРезультаты в городе " << target << ":\n"; if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) {
                if (list[i]->getIsApproved() && !list[i]->getIsSold() && list[i]->getCity() == target) {
                    list[i]->print(i); found = true;
                }
            }
            if (!found) cout << "Не найдено.\n"; utils::pause();
        }

        void sortByPriceAsc() {
            system("cls"); auto& list = AutoSalon::getInstance().getCars().getAll();
            sort(list.begin(), list.end(), [](shared_ptr<Car> a, shared_ptr<Car> b) { return a->getPrice() < b->getPrice(); });
            cout << "Отсортировано по цене (возрастание).\n"; utils::pause(); showCars();
        }

        void addClient() {
            system("cls"); cout << "\n     Добавление нового клиента \n";
            auto& salon = AutoSalon::getInstance(); int id = salon.getNextClientId(); cout << "Автоматически присвоен ID: " << id << endl;
            string sur = InputHelper::inputLine("Фамилия: ");
            string nm = InputHelper::inputLine("Имя: ");
            string pat = InputHelper::inputLine("Отчество: ");
            string addr = InputHelper::inputLine("Адрес: ");
            string ph;
            do { ph = InputHelper::inputLine("Телефон: "); if (!utils::isPhoneValid(ph)) cout << "Неверный формат!\n"; } while (!utils::isPhoneValid(ph));
            salon.getClients().add(make_shared<Client>(id, sur, nm, pat, addr, ph));
            FileManager::saveAll(); cout << "\nКлиент успешно добавлен!\n"; utils::pause();
        }

        void editClient() {
            system("cls"); auto& list = AutoSalon::getInstance().getClients().getAll();
            if (list.empty()) { cout << "Список пуст.\n"; utils::pause(); return; }
            cout << "    Все клиенты \n"; list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) list[i]->print(i);

            cout << "\nНомер клиента для изменения (1-" << (int)list.size() << "): ";
            int num = utils::inputIntSafe(1, (int)list.size());
            auto client = list[num - 1];

            system("cls"); cout << "    Текущие данные \n"; client->printHead(); client->print(num - 1);
            cout << "\n1. Фамилия\n2. Имя\n3. Отчество\n4. Адрес\n5. Телефон\n0. Отмена\nВыбор: ";
            int f = utils::inputIntSafe(0, 5); if (f == 0) return;

            switch (f) {
            case 1: client->setSurname(InputHelper::inputLine("Новая фамилия: ")); break;
            case 2: client->setName(InputHelper::inputLine("Новое имя: ")); break;
            case 3: client->setPatronymic(InputHelper::inputLine("Новое отчество: ")); break;
            case 4: client->setAddress(InputHelper::inputLine("Новый адрес: ")); break;
            case 5: {
                string buf;
                do { buf = InputHelper::inputLine("Новый телефон: "); if (!utils::isPhoneValid(buf)) cout << "Неверный формат!\n"; } while (!utils::isPhoneValid(buf));
                client->setPhone(buf);
                break;
            }
            }
            FileManager::saveAll(); cout << "Успешно обновлено!\n"; utils::pause();
        }

        void deleteClient() {
            system("cls"); auto& list = AutoSalon::getInstance().getClients().getAll();
            if (list.empty()) { cout << "Список пуст.\n"; utils::pause(); return; }
            cout << "    Все клиенты \n"; list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) list[i]->print(i);

            cout << "\nНомер клиента для удаления (1-" << (int)list.size() << "): ";
            int num = utils::inputIntSafe(1, (int)list.size());
            cout << "\nУдалить? (1-Да/0-Нет): ";
            int c = utils::inputIntSafe(0, 1);
            if (c == 1) { AutoSalon::getInstance().getClients().remove(list[num - 1]->getId()); FileManager::saveAll(); cout << "Удалено!\n"; }
            utils::pause();
        }

        void addSale() {
            system("cls"); cout << "\n    ДОБАВЛЕНИЕ ПРОДАЖИ (АДМИНИСТРАТОР) \n";
            auto& salon = AutoSalon::getInstance(); vector<shared_ptr<Car>> avail;
            for (auto& c : salon.getCars().getAll()) if (c->getIsApproved() && !c->getIsSold()) avail.push_back(c);
            if (avail.empty()) { cout << "Нет доступных автомобилей!\n"; utils::pause(); return; }

            cout << "Доступные авто:\n"; avail[0]->printHead();
            for (size_t i = 0; i < avail.size(); i++) avail[i]->print(i);

            cout << "Номер авто (1-" << (int)avail.size() << "): ";
            int carNum = utils::inputIntSafe(1, (int)avail.size());
            auto chosenCar = avail[carNum - 1];

            auto& clients = salon.getClients().getAll(); int buyerId = -1; string buyerName = "Гость";
            if (!clients.empty()) {
                cout << "\nКлиенты:\n"; clients[0]->printHead();
                for (size_t i = 0; i < clients.size(); i++) clients[i]->print(i);
                cout << "ID покупателя (0 - Гость): ";
                buyerId = utils::inputIntSafe(0, 9999);
                if (buyerId > 0) { auto c = salon.getClients().findById(buyerId); if (c) buyerName = c->getFullName(); else buyerId = -1; }
            }

            cout << "\nВ какой город доставить авто?\n1. Минск\n2. Гомель\n3. Брест\n4. Витебск\n5. Гродно\n6. Могилев\nВыбор: ";
            int cityChoice = utils::inputIntSafe(1, 6);
            const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };
            string deliveryCity = cities[cityChoice - 1];

            string sellerName = "Автосалон";
            if (chosenCar->getSellerId() > 0) { auto sel = salon.getClients().findById(chosenCar->getSellerId()); if (sel) sellerName = sel->getFullName(); }
            double comm = (chosenCar->getSellerId() > 0) ? chosenCar->getPrice() * 0.1 : 0.0;

            string date = utils::getCurrentDate();
            cout << "Дата продажи (Enter для " << date << "): ";
            string dateBuf;
            getline(cin, dateBuf);
            if (!dateBuf.empty()) date = dateBuf;

            chosenCar->setCity(deliveryCity);

            salon.getSoldCars().add(make_shared<SoldCar>(*chosenCar, buyerId, sellerName, date, comm));
            salon.getSales().add(make_shared<Sale>(salon.getNextSaleId(), chosenCar->getId(), buyerId, sellerName, date, comm));
            salon.getCars().remove(chosenCar->getId());
            FileManager::saveAll();
            cout << "\nПродажа успешно оформлена! Доставка в " << deliveryCity << "\n";
            utils::pause();
        }

        void searchByYear() {
            system("cls"); int y;
            cout << "Год выпуска: "; cin >> y; InputHelper::clearBuffer();
            auto& list = AutoSalon::getInstance().getCars().getAll(); bool found = false;
            cout << "\nРезультаты:\n"; if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) if (list[i]->getIsApproved() && !list[i]->getIsSold() && list[i]->getYear() == y) { list[i]->print(i); found = true; }
            if (!found) cout << "Не найдено.\n"; utils::pause();
        }

        void searchByEngineVolume() {
            system("cls"); double v;
            cout << "Объём двигателя: "; cin >> v; InputHelper::clearBuffer();
            auto& list = AutoSalon::getInstance().getCars().getAll(); bool found = false;
            cout << "\nРезультаты:\n"; if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) if (list[i]->getIsApproved() && !list[i]->getIsSold() && list[i]->getEngineVolume() == v) { list[i]->print(i); found = true; }
            if (!found) cout << "Не найдено.\n"; utils::pause();
        }

        void viewMyInfo(int clientId) {
            system("cls"); auto c = AutoSalon::getInstance().getClients().findById(clientId);
            if (!c) { cout << "Ошибка: данные не найдены!\n"; utils::pause(); return; }
            cout << "\n            МОИ ДАННЫЕ \n"; c->printHead(); c->print(0); utils::pause();
        }

        void editMyInfo(int clientId) {
            system("cls"); auto client = AutoSalon::getInstance().getClients().findById(clientId);
            if (!client) { cout << "Ошибка!\n"; utils::pause(); return; }
            cout << "    Текущие данные \n"; client->printHead(); client->print(0);
            cout << "\n1. Фамилия\n2. Имя\n3. Отчество\n4. Адрес\n5. Телефон\n0. Отмена\nВыбор: ";
            int f = utils::inputIntSafe(0, 5); if (f == 0) return;
            string buf;
            switch (f) {
            case 1: client->setSurname(InputHelper::inputLine("Новая фамилия: ")); break;
            case 2: client->setName(InputHelper::inputLine("Новое имя: ")); break;
            case 3: client->setPatronymic(InputHelper::inputLine("Новое отчество: ")); break;
            case 4: client->setAddress(InputHelper::inputLine("Новый адрес: ")); break;
            case 5:
                do { buf = InputHelper::inputLine("Новый телефон: "); if (!utils::isPhoneValid(buf)) cout << "Неверный формат!\n"; } while (!utils::isPhoneValid(buf));
                client->setPhone(buf);
                break;
            }
            FileManager::saveAll(); cout << "Данные обновлены!\n"; utils::pause();
        }

        void removeMyCar(int clientId) {
            system("cls"); auto& list = AutoSalon::getInstance().getCars().getAll(); vector<shared_ptr<Car>> myCars;
            for (auto& c : list) if (c->getSellerId() == clientId && !c->getIsSold()) myCars.push_back(c);
            if (myCars.empty()) { cout << "У вас нет активных объявлений.\n"; utils::pause(); return; }

            cout << "    ВАШИ ОБЪЯВЛЕНИЯ \n"; myCars[0]->printHead();
            for (size_t i = 0; i < myCars.size(); i++) myCars[i]->print(i);

            cout << "\nНомер для снятия (1-" << (int)myCars.size() << "): ";
            int num = utils::inputIntSafe(1, (int)myCars.size());
            cout << "Снять с продажи? (1-Да/0-Нет): ";
            int c = utils::inputIntSafe(0, 1);
            if (c == 1) { AutoSalon::getInstance().getCars().remove(myCars[num - 1]->getId()); FileManager::saveAll(); cout << "Объявление снято!\n"; }
            utils::pause();
        }

        void showMyCars(int clientId) {
            system("cls"); auto& list = AutoSalon::getInstance().getCars().getAll();
            cout << "\n    МОИ ОБЪЯВЛЕНИЯ \n"; bool found = false;
            if (!list.empty()) list[0]->printHead();
            for (size_t i = 0; i < list.size(); i++) {
                if (list[i]->getSellerId() == clientId) {
                    list[i]->print(i);
                    if (!list[i]->getIsApproved()) cout << "   -> СТАТУС: НА МОДЕРАЦИИ\n"; else cout << "   -> СТАТУС: ОДОБРЕНО\n";
                    cout << "+----+------+--------------------+--------------------+------+------------------+--------------------+------------+-----------------+\n";
                    found = true;
                }
            }
            if (!found) cout << "У вас нет объявлений.\n"; utils::pause();
        }

        void top5() {
            system("cls"); auto& sold = AutoSalon::getInstance().getSoldCars().getAll();
            if (sold.empty()) { cout << "Нет данных о продажах.\n"; utils::pause(); return; }
            map<string, int> stats; for (auto& c : sold) stats[string(c->getBrand()) + " " + c->getModel()]++;
            vector<pair<string, int>> v(stats.begin(), stats.end());
            sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });

            cout << "\n    Топ-5 востребованных\n";
            cout << "+----+----------------------+----------+\n";
            cout << "| №  | Модель               | Продаж   |\n";
            cout << "+----+----------------------+----------+\n";
            for (size_t i = 0; i < v.size() && i < 5; i++) cout << "| " << setw(2) << right << i + 1 << " | " << setw(20) << left << v[i].first << " | " << setw(8) << right << v[i].second << " |\n";
            cout << "+----+----------------------+----------+\n"; utils::pause();
        }

        void exportReportToFile() {
            auto& salon = AutoSalon::getInstance();
            auto& sold = salon.getSoldCars().getAll();

            if (sold.empty()) {
                cout << "\nНет данных о продажах для формирования отчета.\n";
                utils::pause();
                return;
            }

            ofstream f("report.txt");
            if (!f.is_open()) {
                cout << "\nОшибка: не удалось создать файл отчета!\n";
                utils::pause();
                return;
            }

            f << "=========================================================================\n";
            f << "                  ОТЧЕТ О ПРОДАЖАХ АВТОСАЛОНА\n";
            f << "                  Дата формирования: " << utils::getCurrentDate() << "\n";
            f << "-------------------------------------------------------------------------\n\n";

            double rev = 0, comm = 0;
            for (auto& c : sold) {
                rev += c->getPrice();
                comm += c->getCommission();
            }

            f << "    ОБЩАЯ СТАТИСТИКА \n";
            f << "Всего продано автомобилей: " << sold.size() << " шт.\n";
            f << "Общая выручка:             " << fixed << setprecision(2) << rev << " $\n";
            f << "Общая комиссия автосалона: " << fixed << setprecision(2) << comm << " $\n\n";

            f << "    СПИСОК ПРОДАННЫХ АВТОМОБИЛЕЙ \n";
            f << "+-----+-----+--------------+--------------+------+-----------------+--------------+---------+------------+-----------------+\n";
            f << "| №  | ID  | Марка        | Модель       | Год  | Цвет            | Тип          | Цена,$  | Дата       | Покупатель      |\n";
            f << "+-----+-----+--------------+--------------+------+-----------------+--------------+---------+------------+-----------------+\n";

            for (size_t i = 0; i < sold.size(); i++) {
                string buyerName = "Гость";
                if (sold[i]->getClientId() > 0) {
                    auto c = salon.getClients().findById(sold[i]->getClientId());
                    if (c) buyerName = utils::getInitials(c->getSurname(), c->getName(), c->getPatronymic());
                }

                string brand = sold[i]->getBrand(); if (brand.length() > 12) brand = brand.substr(0, 10) + "..";
                string model = sold[i]->getModel(); if (model.length() > 12) model = model.substr(0, 10) + "..";
                string color = sold[i]->getColor(); if (color.length() > 15) color = color.substr(0, 15) + "..";
                string type = sold[i]->getType(); if (type.length() > 12) type = type.substr(0, 10) + "..";

                f << "| " << setw(3) << right << i + 1 << " | " << setw(3) << right << sold[i]->getId() << " | "
                    << setw(12) << left << brand << " | " << setw(12) << left << model << " | "
                    << setw(4) << right << sold[i]->getYear() << " | " << setw(15) << left << color << " | "
                    << setw(12) << left << type << " | " << setw(7) << right << fixed << setprecision(0) << sold[i]->getPrice() << " | "
                    << setw(10) << left << sold[i]->getDate() << " | " << setw(15) << left << buyerName << " |\n";
            }
            f << "+-----+-----+--------------+--------------+------+-----------------+--------------+---------+------------+-----------------+\n\n";

            map<string, int> stats;
            for (auto& c : sold) {
                stats[string(c->getBrand()) + " " + c->getModel()]++;
            }
            vector<pair<string, int>> v(stats.begin(), stats.end());
            sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });

            f << "    ТОП-5 САМЫХ ВОСТРЕБОВАННЫХ МОДЕЛЕЙ\n";
            f << "+-----+----------------------+----------+\n";
            f << "| №  | Модель               | Продаж   |\n";
            f << "+-----+----------------------+----------+\n";
            for (size_t i = 0; i < v.size() && i < 5; i++) {
                f << "| " << setw(3) << right << i + 1 << " | " << setw(20) << left << v[i].first << " | " << setw(8) << right << v[i].second << " |\n";
            }
            f << "+-----+----------------------+----------+\n";
            f << "\n-------------------------------------------------------------------------\n";
            f << "                    КОНЕЦ ОТЧЕТА\n";
            f << "=========================================================================\n";

            f.close();
            system("cls");
            cout << "\nОтчет успешно выгружен в файл 'report.txt'!\n";
            utils::pause();
        }
    }
}