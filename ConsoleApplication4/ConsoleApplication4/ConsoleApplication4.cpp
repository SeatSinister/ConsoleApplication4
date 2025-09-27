#include <windows.h>
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>

using namespace std;

// Структура для представления точки на эллиптической кривой
struct Point {
    int x;
    int y;

    Point() : x(0), y(0) {}
    Point(int x, int y) : x(x), y(y) {}

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }

    // Оператор сравнения для использования в map
    bool operator<(const Point& other) const {
        if (x != other.x) {
            return x < other.x;
        }
        return y < other.y;
    }
};

// Класс для работы с эллиптической кривой
class EllipticCurve {
private:
    int p; // модуль поля
    int a, b; // коэффициенты кривой

public:
    EllipticCurve(int p, int a, int b) : p(p), a(a), b(b) {}

    // Сложение двух точек на кривой
    Point addPoints(const Point& P, const Point& Q) const {
        if (P.x == 0 && P.y == 0) return Q;
        if (Q.x == 0 && Q.y == 0) return P;
        if (P.x == Q.x && P.y == (p - Q.y) % p) return Point(0, 0);

        int lambda;
        if (P == Q) {
            // Удвоение точки
            int numerator = (3 * P.x * P.x + a) % p;
            int denominator = (2 * P.y) % p;
            if (denominator < 0) denominator += p;

            // Находим обратный элемент для знаменателя
            int inv_denom = modInverse(denominator, p);
            lambda = (numerator * inv_denom) % p;
        }
        else {
            // Сложение разных точек
            int numerator = (Q.y - P.y) % p;
            if (numerator < 0) numerator += p;

            int denominator = (Q.x - P.x) % p;
            if (denominator < 0) denominator += p;

            // Находим обратный элемент для знаменателя
            int inv_denom = modInverse(denominator, p);
            lambda = (numerator * inv_denom) % p;
        }

        int x3 = (lambda * lambda - P.x - Q.x) % p;
        if (x3 < 0) x3 += p;

        int y3 = (lambda * (P.x - x3) - P.y) % p;
        if (y3 < 0) y3 += p;

        return Point(x3, y3);
    }

    // Умножение точки на скаляр
    Point scalarMultiply(const Point& P, int k) const {
        Point result(0, 0); // точка в бесконечности
        Point temp = P;

        while (k > 0) {
            if (k & 1) {
                result = addPoints(result, temp);
            }
            temp = addPoints(temp, temp);
            k >>= 1;
        }

        return result;
    }

    // Нахождение обратного элемента по модулю
    int modInverse(int a, int m) const {
        a = a % m;
        for (int x = 1; x < m; x++) {
            if ((a * x) % m == 1) {
                return x;
            }
        }
        return 1;
    }

    // Получение параметров кривой
    int getP() const { return p; }
    int getA() const { return a; }
    int getB() const { return b; }
};

// Класс для шифрования/дешифрования
class ECCrypto {
private:
    EllipticCurve curve;
    Point G; // генератор
    map<char, Point> charToPoint;
    map<Point, char> pointToChar;

public:
    ECCrypto(int p, int a, int b, Point generator) : curve(p, a, b), G(generator) {
        initializeAlphabet();
    }

    // Инициализация алфавита из таблицы
    void initializeAlphabet() {
        //Буквы кириллицы (строчные и прописные)
        charToPoint['А'] = Point(189, 297);
        charToPoint['Б'] = Point(189, 454);
        charToPoint['В'] = Point(192, 32);
        charToPoint['Г'] = Point(192, 719);
        charToPoint['Д'] = Point(194, 205);
        charToPoint['Е'] = Point(194, 546);
        charToPoint['Ж'] = Point(197, 145);
        charToPoint['З'] = Point(197, 606);
        charToPoint['И'] = Point(198, 224);
        charToPoint['Й'] = Point(198, 527);
        charToPoint['К'] = Point(200, 30);
        charToPoint['Л'] = Point(200, 721);
        charToPoint['М'] = Point(203, 324);
        charToPoint['Н'] = Point(203, 427);
        charToPoint['О'] = Point(205, 372);
        charToPoint['П'] = Point(205, 379);
        charToPoint['Р'] = Point(206, 106);
        charToPoint['С'] = Point(206, 645);
        charToPoint['Т'] = Point(209, 82);
        charToPoint['У'] = Point(209, 669);
        charToPoint['Ф'] = Point(210, 31);
        charToPoint['Х'] = Point(210, 720);
        charToPoint['Ц'] = Point(215, 247);
        charToPoint['Ч'] = Point(215, 504);
        charToPoint['Ш'] = Point(218, 150);
        charToPoint['Щ'] = Point(218, 601);
        charToPoint['Ъ'] = Point(221, 138);
        charToPoint['Ы'] = Point(221, 613);
        charToPoint['Ь'] = Point(226, 9);
        charToPoint['Э'] = Point(226, 742);
        charToPoint['Ю'] = Point(227, 299);
        charToPoint['Я'] = Point(227, 452);

        charToPoint['а'] = Point(228, 271);
        charToPoint['б'] = Point(228, 480);
        charToPoint['в'] = Point(229, 151);
        charToPoint['г'] = Point(229, 600);
        charToPoint['д'] = Point(234, 164);
        charToPoint['е'] = Point(234, 587);
        charToPoint['ж'] = Point(235, 19);
        charToPoint['з'] = Point(235, 732);
        charToPoint['и'] = Point(236, 39);
        charToPoint['й'] = Point(236, 712);
        charToPoint['к'] = Point(237, 297);
        charToPoint['л'] = Point(237, 454);
        charToPoint['м'] = Point(238, 175);
        charToPoint['н'] = Point(238, 576);
        charToPoint['о'] = Point(240, 309);
        charToPoint['п'] = Point(240, 442);
        charToPoint['р'] = Point(243, 87);
        charToPoint['с'] = Point(243, 664);
        charToPoint['т'] = Point(247, 266);
        charToPoint['у'] = Point(247, 485);
        charToPoint['ф'] = Point(249, 183);
        charToPoint['х'] = Point(249, 568);
        charToPoint['ц'] = Point(250, 14);
        charToPoint['ч'] = Point(250, 737);
        charToPoint['ш'] = Point(251, 245);
        charToPoint['щ'] = Point(251, 506);
        charToPoint['ъ'] = Point(253, 211);
        charToPoint['ы'] = Point(253, 540);
        charToPoint['ь'] = Point(256, 121);
        charToPoint['э'] = Point(256, 630);
        charToPoint['ю'] = Point(257, 293);
        charToPoint['я'] = Point(257, 458);

        // Создаем обратное отображение
        for (const auto& pair : charToPoint) {
            pointToChar[pair.second] = pair.first;
        }
    }

    // Шифрование одного символа
    vector<Point> encryptChar(char c, const Point& publicKey, int k) const {
        Point messagePoint = charToPoint.at(c);
        Point kG = curve.scalarMultiply(G, k);
        Point kPb = curve.scalarMultiply(publicKey, k);
        Point encryptedPoint = curve.addPoints(messagePoint, kPb);

        return { kG, encryptedPoint };
    }

    // Дешифрование одного символа
    char decryptChar(const Point& kG, const Point& encryptedPoint, int privateKey) const {
        Point nkG = curve.scalarMultiply(kG, privateKey);
        // Вычитание - это сложение с обратной точкой
        Point negative_nkG = Point(nkG.x, (curve.getP() - nkG.y) % curve.getP());
        Point decryptedPoint = curve.addPoints(encryptedPoint, negative_nkG);

        return pointToChar.at(decryptedPoint);
    }

    // Шифрование строки
    vector<vector<Point>> encryptString(const string& message, const Point& publicKey, int k) const {
        vector<vector<Point>> result;
        for (char c : message) {
            if (charToPoint.find(c) != charToPoint.end()) {
                result.push_back(encryptChar(c, publicKey, k));
            }
        }
        return result;
    }

    // Дешифрование строки
    string decryptString(const Point& kG, const vector<Point>& encryptedPoints, int privateKey) const {
        string result;
        for (const auto& encryptedPoint : encryptedPoints) {
            result += decryptChar(kG, encryptedPoint, privateKey);
        }
        return result;
    }

    // Получение точки генератора
    Point getGenerator() const { return G; }

    // Проверка, поддерживается ли символ
    bool isSupportedChar(char c) const {
        return charToPoint.find(c) != charToPoint.end();
    }
};

// Функция для вывода меню
void printMenu() {
    cout << "=== Криптосистема на эллиптических кривых ===" << endl;
    cout << "1. Зашифровать сообщение" << endl;
    cout << "2. Расшифровать сообщение" << endl;
    cout << "3. Выход" << endl;
    cout << "Выберите операцию: ";
}

// Функция для ввода зашифрованного сообщения
void inputEncryptedData(Point& kG, vector<Point>& encryptedPoints) {
    cout << "Введите точку kG (x y): ";
    cin >> kG.x >> kG.y;

    cout << "Введите зашифрованные точки (x y, для завершения введите -1 -1):" << endl;
    Point p;
    while (true) {
        cin >> p.x >> p.y;
        if (p.x == -1 && p.y == -1) break;
        encryptedPoints.push_back(p);
        cout << "Добавлена точка: (" << p.x << ", " << p.y << ")" << endl;
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Параметры кривой из задания
    int p = 751;
    int a = -1;
    int b = 1;
    Point G(0, 1); // генератор

    // Создаем криптосистему
    ECCrypto crypto(p, a, b, G);

    // Параметры пользователя
    int privateKey = 45;
    Point publicKey(406, 397);

    int choice;
    string message;
    int k = 3; // случайное число

    do {
        printMenu();
        cin >> choice;
        cin.ignore(); // очистка буфера

        switch (choice) {
        case 1: {
            cout << "Введите сообщение для шифрования: ";
            getline(cin, message);

            cout << "Введите случайное число k: ";
            cin >> k;
            cin.ignore();

            cout << "\n=== ШИФРОВАНИЕ ===" << endl;
            cout << "Исходное сообщение: " << message << endl;

            // Проверка поддерживаемых символов
            for (char c : message) {
                if (!crypto.isSupportedChar(c)) {
                    cout << "Предупреждение: символ '" << c << "' не поддерживается и будет пропущен" << endl;
                }
            }

            vector<vector<Point>> encrypted = crypto.encryptString(message, publicKey, k);
            cout << "Зашифрованное сообщение: " << endl;

            // Выводим kG только один раз
            if (!encrypted.empty()) {
                cout << "kG: " << encrypted[0][0].x << " " << encrypted[0][0].y << endl;
                cout << "Зашифрованные точки:" << endl;
                for (const auto& charCipher : encrypted) {
                    cout << charCipher[1].x << " " << charCipher[1].y << endl;
                }
            }
            break;
        }

        case 2: {
            cout << "\n=== ДЕШИФРОВАНИЕ ===" << endl;
            Point kG;
            vector<Point> encryptedPoints;
            inputEncryptedData(kG, encryptedPoints);

            if (!encryptedPoints.empty()) {
                string decrypted = crypto.decryptString(kG, encryptedPoints, privateKey);
                cout << "Расшифрованное сообщение: " << decrypted << endl;
            }
            else {
                cout << "Неверный формат зашифрованного сообщения" << endl;
            }
            break;
        }

        case 3:
            cout << "Выход..." << endl;
            break;

        default:
            cout << "Неверный выбор!" << endl;
        }

        cout << endl;

    } while (choice != 3);

    return 0;
}