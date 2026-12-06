#include "Header.h"

namespace venteh {

    namespace utils {
        void gotoxy(int x, int y) {
            COORD c;
            c.X = x;
            c.Y = y;
            SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
        }
        void setColor(int color) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
        }
        void pause() {
            cout << "\nНажмите любую клавишу для продолжения...";
            _getch();
        }

        string getCurrentDate() {
            time_t now = time(NULL); struct tm* t = localtime(&now);
            char date[11]; sprintf(date, "%02d-%02d-%04d", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
            return string(date);
        }
        bool isPhoneValid(const string& phone) {
            if (phone.empty()) return false;
            for (char c : phone) if (!isdigit(c) && c != '+' && c != ' ' && c != '-' && c != '(' && c != ')') return false;
            return true;
        }
        string getRandomCity() {
            const char* cities[] = { "Минск", "Гомель", "Брест", "Витебск", "Гродно", "Могилев" };
            return cities[rand() % 6];
        }
        string getInitials(const string& surname, const string& name, const string& patr) {
            string res = surname;
            res.reserve(surname.size() + 8);
            if (!name.empty()) { res += ' '; res += name[0]; res += '.'; }
            if (!patr.empty()) { res += ' '; res += patr[0]; res += '.'; }
            return res;
        }
        string wrapText(const string& text, size_t width) {
            string result, line; stringstream ss(text); string word;
            while (ss >> word) {
                if (line.length() + word.length() + 1 > width) { result += line + "\n                   "; line = word; }
                else { if (!line.empty()) line += " "; line += word; }
            }
            result += line; return result;
        }

        int inputIntSafe(int min, int max) {
            int val;
            while (true) {
                if (cin >> val && val >= min && val <= max) { InputHelper::clearBuffer(); return val; }
                cout << "Ошибка ввода! Введите число от " << min << " до " << max << ": ";
                cin.clear(); InputHelper::clearBuffer();
            }
        }

        void printCell(ostream& os, const string& text, size_t width) {
            os << left << setw(width);
            if (text.length() > width) {
                os.write(text.data(), width - 2);
                os << "..";
            }
            else {
                os << text;
            }
        }

        int readInt(const string& prompt, int lo, int hi) {
            while (true) {
                cout << prompt;
                string s; getline(cin, s);
                try {
                    size_t pos = 0; int v = stoi(s, &pos);
                    if (pos == s.size() && v >= lo && v <= hi) return v;
                }
                catch (...) {}
                cout << "  [!] Введите целое число от " << lo << " до " << hi << "\n";
            }
        }

        string generateRandomPassword(int length) {
            const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*";
            int charsetSize = sizeof(charset) - 1;
            string password = "";
            for (int i = 0; i < length; i++) {
                password += charset[rand() % charsetSize];
            }
            return password;
        }

        string sha256_sim(const string& input) {
            unsigned long hash = 5381;
            for (char c : input) hash = ((hash << 5) + hash) + c;
            return to_string(hash);
        }

        string makePasswordHash(const string& password) {
            string salt = to_string(rand() % 9000 + 1000);
            return salt + "$" + sha256_sim(salt + password);
        }

        bool verifyPassword(const string& password, const string& stored) {
            size_t p = stored.find('$');
            if (p == string::npos) return false;
            return sha256_sim(stored.substr(0, p) + password) == stored.substr(p + 1);
        }
    }

    void InputHelper::clearBuffer() { cin.clear(); cin.ignore(32767, '\n'); }

    string InputHelper::inputLine(const string& prompt) {
        cout << prompt; string s; getline(cin, s);
        if (s.empty()) getline(cin, s);
        return s;
    }

    string InputHelper::inputPassword(const string& prompt) {
        cout << prompt; string s; char ch;
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') { if (!s.empty()) { s.pop_back(); cout << "\b \b"; } }
            else { s += ch; cout << '*'; }
        }
        cout << endl; return s;
    }

    bool AuthService::loginExists(const string& login) {
        for (auto& u : AutoSalon::getInstance().getUsers().getAll()) if (u->getLogin() == login) return true;
        return false;
    }

    bool AuthService::loginUser(const string& log, const string& pwd, string& role, int& clientId) {
        for (auto& u : AutoSalon::getInstance().getUsers().getAll()) {
            if (u->getLogin() == log && utils::verifyPassword(pwd, u->getHash())) {
                role = u->getRole(); clientId = u->getClientId(); return true;
            }
        }
        return false;
    }

    void AuthService::registerUser() {
        system("cls"); cout << "\n             РЕГИСТРАЦИЯ\n\n";
        string log = InputHelper::inputLine("Логин: ");
        try {
            if (loginExists(log)) {
                throw AuthException("Логин '" + log + "' уже занят");
            }
        }
        catch (const AuthException& e) {
            cout << "\n[!] " << e.what() << "\n";
            utils::pause();
            return; 
        }
        string pwd = "";
        cout << "\n    Выберите способ создания пароля \n";
        cout << "1. Ввести пароль самостоятельно\n";
        cout << "2. Сгенерировать надежный пароль\n";
        cout << "Выберите (1-2): ";
        int pChoice = utils::inputIntSafe(1, 2);

        if (pChoice == 1) {
            pwd = InputHelper::inputPassword("Пароль: ");
            string pwd2 = InputHelper::inputPassword("Повторите: ");
            if (pwd != pwd2) { cout << "Ошибка: пароли не совпадают!\n"; utils::pause(); return; }
        }
        else {
            pwd = utils::generateRandomPassword(11);
            cout << "\n    ВАШ НАДЕЖНЫЙ ПАРОЛЬ \n";
            cout << "Пароль: " << pwd << endl;
            cout << "Обязательно сохраните его!\n";
            cout << "\nДля подтверждения введите этот пароль ещё раз: ";
            string pwd2 = InputHelper::inputPassword("");
            if (pwd != pwd2) { cout << "Ошибка: пароль введен неверно! Регистрация отменена.\n"; utils::pause(); return; }
        }

        auto& salon = AutoSalon::getInstance();
        int newId = salon.getNextClientId();

        cout << "\n    Теперь введите ваши личные данные \n";
        string sur = InputHelper::inputLine("Фамилия: ");
        string nm = InputHelper::inputLine("Имя: ");
        string pat = InputHelper::inputLine("Отчество: ");
        string addr = InputHelper::inputLine("Адрес: ");
        string ph;
        do { ph = InputHelper::inputLine("Телефон: "); if (!utils::isPhoneValid(ph)) cout << "Неверный формат!\n"; } while (!utils::isPhoneValid(ph));

        salon.getClients().add(make_shared<Client>(newId, sur, nm, pat, addr, ph));
        string hash = utils::makePasswordHash(pwd);
        salon.getUsers().add(make_shared<User>(newId, log, hash, "user", newId));
        cout << "\nУспешно! Ваш ID: " << newId << "\n"; utils::pause();
    }
}