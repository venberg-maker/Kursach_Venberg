#include "Header.h"

namespace venteh {

    void MenuManager::displayMenuItem(int y, const string& text, bool isSelected) {
        utils::gotoxy(5, y);
        if (isSelected) { utils::setColor(9); cout << "-> " << text; utils::setColor(7); }
        else { utils::setColor(9); cout << "   " << text; utils::setColor(7); }
        cout << "                                ";
    }

    int MenuManager::selectMenuItem(int startY, const char* items[], int itemCount, const string& title) {
        int selected = 0, key, choice = -1;
        CONSOLE_CURSOR_INFO info; GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info); info.bVisible = false; SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
        utils::gotoxy(0, startY - 3); utils::setColor(9); cout << title << endl; utils::setColor(7);
        for (int i = 0; i < itemCount; i++) displayMenuItem(startY + i, items[i], false);
        displayMenuItem(startY + selected, items[selected], true);

        while (true) {
            if (_kbhit()) {
                key = _getch();
                if (key == 224) {
                    int old = selected; key = _getch();
                    if (key == 72) selected--; if (selected < 0) selected = itemCount - 1;
                    if (key == 80) selected++; if (selected >= itemCount) selected = 0;
                    if (old != selected) { displayMenuItem(startY + old, items[old], false); displayMenuItem(startY + selected, items[selected], true); }
                }
                else if (key == 13) { choice = selected; break; }
                else if (key >= '0' && key <= '9') {
                    int num = key - '0';
                    if (num == 0) choice = itemCount - 1;
                    else if (num > 0 && num <= itemCount) choice = num - 1;
                    if (choice != -1) { displayMenuItem(startY + selected, items[selected], false); utils::gotoxy(5, startY + itemCount + 1); break; }
                }
            }
        }
        info.bVisible = true; SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
        return choice;
    }

    void MenuManager::viewDataMenu() {
        system("cls");
        const char* vItems[] = { "1. Автомобили БУ (в наличии)", "2. Новые автомобили (склад)", "3. Клиенты", "4. Продажи", "5. Проданные автомобили", "0. Назад" };
        int v = selectMenuItem(5, vItems, 6, "   ВЫБОР ПРОСМОТРА ");
        if (v == 0) Logic::showUsedCars();
        else if (v == 1) Logic::showNewCars();
        else if (v == 2) Logic::showClients();
        else if (v == 3) Logic::showSales();
        else if (v == 4) Logic::showSoldCars();
    }

    void MenuManager::addMenu() {
        system("cls");
        const char* items[] = { "1. Добавить автомобиль", "2. Добавить клиента", "3. Добавить продажу", "0. Назад" };
        int c = selectMenuItem(5, items, 4, "    МЕНЮ ДОБАВЛЕНИЯ");
        if (c == 0) Logic::addCar();
        else if (c == 1) Logic::addClient();
        else if (c == 2) Logic::addSale();
    }

    void MenuManager::editMenu() {
        system("cls");
        const char* items[] = { "1. Изменить авто", "2. Изменить клиента", "0. Назад" };
        int c = selectMenuItem(5, items, 3, "   МЕНЮ ИЗМЕНЕНИЯ ");
        if (c == 0) Logic::editCar();
        else if (c == 1) Logic::editClient();
    }

    void MenuManager::deleteMenu() {
        system("cls");
        const char* items[] = { "1. Удалить авто", "2. Удалить клиента", "0. Назад" };
        int c = selectMenuItem(5, items, 3, "    МЕНЮ УДАЛЕНИЯ ");
        if (c == 0) Logic::deleteCar();
        else if (c == 1) Logic::deleteClient();
    }

    void MenuManager::searchMenu() {
        system("cls");
        const char* items[] = { "1. По марке", "2. По цене", "3. По году", "4. По объёму", "5. По городу", "0. Назад" };
        int c = selectMenuItem(5, items, 6, "    МЕНЮ ПОИСКА ");
        if (c == 0) Logic::searchByBrand();
        else if (c == 1) Logic::searchByPrice();
        else if (c == 2) Logic::searchByYear();
        else if (c == 3) Logic::searchByEngineVolume();
        else if (c == 4) Logic::searchByCity();
    }

    void MenuManager::sortMenuAdmin() {
        system("cls");
        const char* items[] = { "1. По цене (возр.)", "2. По цене (убыв.)", "3. По ID (возр.)", "4. По ID (убыв.)", "0. Назад" };
        int c = selectMenuItem(5, items, 5, "    МЕНЮ СОРТИРОВКИ");

        if (c == 0) Logic::sortByPriceAsc();
        else if (c == 1) {
            auto& list = AutoSalon::getInstance().getCars().getAll(); sort(list.begin(), list.end(), [](auto a, auto b) { return a->getPrice() > b->getPrice(); });
            system("cls"); Logic::showUsedCars();
        }
        else if (c == 2) {
            auto& list = AutoSalon::getInstance().getCars().getAll(); sort(list.begin(), list.end(), [](auto a, auto b) { return a->getId() < b->getId(); });
            system("cls"); Logic::showUsedCars();
        }
        else if (c == 3) {
            auto& list = AutoSalon::getInstance().getCars().getAll(); sort(list.begin(), list.end(), [](auto a, auto b) { return a->getId() > b->getId(); });
            system("cls"); Logic::showUsedCars();
        }
    }

    void MenuManager::adminMenu() {
        const char* items[] = {
            "1. Просмотр данных", "2. Добавить запись", "3. Изменить запись",
            "4. Удалить запись", "5. Поиск автомобилей", "6. Сортировка автомобилей",
            "7. Топ-5 самых востребованных авто", "8. Модерация объявлений",
            "9. Перевоз авто в другой город", "10. Экспорт отчета о продажах",
            "0. Выход в главное меню"
        };
        int choice;
        do {
            system("cls"); utils::setColor(8); cout << "=========================================\n"; utils::setColor(9); 
            cout << "         МЕНЮ АДМИНИСТРАТОРА           \n"; 
            utils::setColor(8); cout << "=========================================\n"; utils::setColor(7);

            choice = selectMenuItem(5, items, 11, "");
            if (choice == 0) viewDataMenu();
            else if (choice == 1) addMenu();
            else if (choice == 2) editMenu();
            else if (choice == 3) deleteMenu();
            else if (choice == 4) searchMenu();
            else if (choice == 5) sortMenuAdmin();
            else if (choice == 6) Logic::top5();
            else if (choice == 7) Logic::moderation();
            else if (choice == 8) Logic::moveCarToCity();
            else if (choice == 9) Logic::exportReportToFile(); 
        } while (choice != 10); 
    }

    void MenuManager::userMenu(int clientId) {
        const char* items[] = {
            "1. Просмотр авто (БУ)", "2. Просмотр новых (склад)", "3. Поиск (по параметрам)", "4. Сортировка (по параметрам)", "5. Купить авто",
            "6. Мои данные", "7. Изменить мои данные", "8. Выставить авто на продажу",
            "9. Снять авто с продажи", "10. Мои объявления", "0. Выход"
        };
        int choice;
        do {
            system("cls"); utils::setColor(8); cout << "=========================================\n"; utils::setColor(9); 
            cout << "          МЕНЮ ПОЛЬЗОВАТЕЛЯ            \n"; 
            utils::setColor(8); cout << "=========================================\n"; utils::setColor(7);
            choice = selectMenuItem(5, items, 11, "");
            if (choice == 0) Logic::showUsedCars();
            else if (choice == 1) Logic::showNewCars();
            else if (choice == 2) searchMenu();
            else if (choice == 3) {
                system("cls");
                const char* sItems[] = { "1. По возрастанию", "2. По убыванию", "0. Назад" };
                int s = selectMenuItem(5, sItems, 3, "    СОРТИРОВКА ");
                if (s == 0) Logic::sortByPriceAsc();
                else if (s == 1) {
                    auto& list = AutoSalon::getInstance().getCars().getAll(); sort(list.begin(), list.end(), [](auto a, auto b) { return a->getPrice() > b->getPrice(); });
                    system("cls"); Logic::showUsedCars();
                }
            }
            else if (choice == 4) Logic::buyCar(clientId);
            else if (choice == 5) Logic::viewMyInfo(clientId);
            else if (choice == 6) Logic::editMyInfo(clientId);
            else if (choice == 7) Logic::sellMyCar(clientId);
            else if (choice == 8) Logic::removeMyCar(clientId);
            else if (choice == 9) Logic::showMyCars(clientId);
        } while (choice != 10);
    }

    void MenuManager::userLoginMenu() {
        system("cls");
        const char* items[] = { "1. Авторизоваться", "2. Зарегистрироваться", "0. Назад" };
        int choice = selectMenuItem(5, items, 3, "    ВХОД/РЕГИСТРАЦИЯ");
        system("cls");
        if (choice == 0) {
            string log, pwd, role; int cid;
            cout << "Логин: "; cin >> log;
            pwd = InputHelper::inputPassword("Пароль: ");
            if (AuthService::loginUser(log, pwd, role, cid)) {
                if (role == "user") userMenu(cid);
                else { cout << "Войдите как администратор!\n"; utils::pause(); }
            }
            else { cout << "Неверные данные!\n"; utils::pause(); }
        }
        else if (choice == 1) AuthService::registerUser();
    }

    bool MenuManager::showMainMenu() {
        const char* items[] = { "1. Войти как администратор", "2. Войти как пользователь", "0. Выход из программы" };
        system("cls"); utils::setColor(8); cout << "=========================================\n"; utils::setColor(9); cout << "           VenTech Auto Group              \n           сеть автосалонов           \n"; utils::setColor(8); cout << "=========================================\n"; utils::setColor(7);

        int ch = selectMenuItem(5, items, 3, "");

        if (ch == 0) {
            system("cls");
            string log, pwd, role;
            int cid;
            cout << "Логин: "; cin >> log;
            pwd = InputHelper::inputPassword("Пароль: ");
            if (AuthService::loginUser(log, pwd, role, cid) && role == "admin") {
                adminMenu();
            }
            else {
                cout << "Неверные данные!\n";
                utils::pause();
            }
        }
        else if (ch == 1) userLoginMenu();
        else if (ch == 2) return true;
        return false;
    }
}