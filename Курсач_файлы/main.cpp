#include "Header.h"

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    srand(time(NULL));

    try {
        venteh::FileManager::loadAll();
    }
    catch (const venteh::FileException& e) {
        cout << "Ошибка файла: " << e.what() << endl;
    }
    catch (const venteh::AutoSalonException& e) {
        cout << "Системная ошибка автосалона: " << e.what() << endl;
        return 1;
    }
    catch (const std::exception& e) {
        cout << "Неизвестная критическая ошибка: " << e.what() << endl;
        return 1;
    }

    bool exitProg = false;
    while (!exitProg) {
        exitProg = venteh::MenuManager::showMainMenu();
    }

    venteh::FileManager::saveAll();

    system("cls");
    venteh::utils::setColor(9);
    cout << " ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^  \n";
    cout << " <   Программа завершена. До свидания!   >  \n";
    cout << " -----------------------------------------  \n";
    venteh::utils::setColor(7);

    return 0;
}