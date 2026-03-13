#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class Constructor {
private:
    string manufacturer;    // производитель
    int ageLimit;           // возрастные ограничения
    double price;           // цена
    int partsCount;         // кол-во деталей

public:
    // 1. Конструктор без параметров
    Constructor() : manufacturer("Unknown"), ageLimit(0), price(0.0), partsCount(0) {
        cout << "[Debug: Constructor()]" << endl;
    }

    // 2. Конструктор с параметрами
    Constructor(string m, int a, double p, int c) 
        : manufacturer(m), ageLimit(a), price(p), partsCount(c) {
        cout << "[Debug: Constructor(params)]" << endl;
    }

    // 3. Конструктор копирования
    Constructor(const Constructor& other) {
        manufacturer = other.manufacturer;
        ageLimit = other.ageLimit;
        price = other.price;
        partsCount = other.partsCount;
        cout << "[Debug: Copy Constructor]" << endl;
    }

    // 4. Деструктор
    ~Constructor() {
        cout << "[Debug: ~Constructor()]" << endl;
    }

    // Геттеры и сеттеры
    void setManufacturer(string m) { manufacturer = m; }
    string getManufacturer() const { return manufacturer; }

    void setAgeLimit(int a) { ageLimit = a; }
    int getAgeLimit() const { return ageLimit; }

    void setPrice(double p) { price = p; }
    double getPrice() const { return price; }

    void setPartsCount(int c) { partsCount = c; }
    int getPartsCount() const { return partsCount; }

    // Специфические методы варианта
    void play() {
        cout << "[Debug: play()] Вы начали собирать конструктор от " << manufacturer << "!" << endl;
    }

    void unpack() {
        cout << "[Debug: unpack()] Коробка вскрыта. Внутри " << partsCount << " деталей." << endl;
    }

    void cleanup() {
        cout << "[Debug: cleanup()] Все детали убраны обратно в коробку." << endl;
    }

    void addParts(int extra) {
        cout << "[Debug: addParts()] Добавлено " << extra << " деталей." << endl;
        partsCount += extra;
    }

    // Перегрузка оператора присваивания
    Constructor& operator=(const Constructor& other) {
        cout << "[Debug: operator=]" << endl;
        if (this != &other) {
            manufacturer = other.manufacturer;
            ageLimit = other.ageLimit;
            price = other.price;
            partsCount = other.partsCount;
        }
        return *this;
    }

    // Перегрузка операторов сравнения
    bool operator==(const Constructor& other) const {
        cout << "[Debug: operator==]" << endl;
        return (partsCount == other.partsCount && ageLimit == other.ageLimit && manufacturer == other.manufacturer);
    }

    bool operator!=(const Constructor& other) const {
        return !(*this == other);
    }

    // Бинарный «+» — соединить две игрушки (складываем детали)
    Constructor operator+(const Constructor& other) const {
        cout << "[Debug: operator+]" << endl;
        return Constructor(
            manufacturer + " & " + other.manufacturer,
            max(ageLimit, other.ageLimit),
            price + other.price,
            partsCount + other.partsCount
        );
    }

    // Унарный постфиксный «++»
    Constructor operator++(int) {
        cout << "[Debug: operator++ (postfix)]" << endl;
        Constructor temp = *this;
        partsCount++;
        ageLimit++; // Увеличиваем возрастное ограничение согласно заданию
        return temp;
    }

    // Унарный постфиксный «--»
    Constructor operator--(int) {
        cout << "[Debug: operator-- (postfix)]" << endl;
        Constructor temp = *this;
        if (partsCount > 0) partsCount--;
        if (ageLimit > 0) ageLimit--;
        return temp;
    }

    // Ввод/вывод (дружественные функции)
    friend ostream& operator<<(ostream& os, const Constructor& obj) {
        os << "\n--- Данные объекта Constructor ---\n"
           << "Производитель: " << obj.manufacturer << "\n"
           << "Возрастное ограничение: " << obj.ageLimit << "+\n"
           << "Цена: " << obj.price << "\n"
           << "Количество деталей: " << obj.partsCount << "\n"
           << "----------------------------------\n";
        return os;
    }

    friend istream& operator>>(istream& is, Constructor& obj) {
        cout << "Введите производителя: "; is >> obj.manufacturer;
        cout << "Введите возр. ограничение: "; is >> obj.ageLimit;
        cout << "Введите цену: "; is >> obj.price;
        cout << "Введите кол-во деталей: "; is >> obj.partsCount;
        return is;
    }
};

// Функция для отображения меню
void showMenu() {
    cout << "\n===== МЕНЮ ТЕСТИРОВАНИЯ =====" << endl;
    cout << "1. Ввести данные объекта" << endl;
    cout << "2. Показать данные объекта (operator<<)" << endl;
    cout << "3. Вызвать метод play()" << endl;
    cout << "4. Вызвать метод unpack()" << endl;
    cout << "5. Вызвать метод cleanup()" << endl;
    cout << "6. Добавить детали (addParts)" << endl;
    cout << "7. Тест operator++ (увеличить детали и возраст)" << endl;
    cout << "8. Тест operator-- (уменьшить детали и возраст)" << endl;
    cout << "9. Тест operator+ (сложить с другим объектом)" << endl;
    cout << "10. Тест operator== (сравнение)" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    Constructor mainObj("Lego", 6, 1500.0, 250);
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                cin >> mainObj;
                break;
            case 2:
                cout << mainObj;
                break;
            case 3:
                mainObj.play();
                break;
            case 4:
                mainObj.unpack();
                break;
            case 5:
                mainObj.cleanup();
                break;
            case 6:
                int p;
                cout << "Сколько деталей добавить? "; cin >> p;
                mainObj.addParts(p);
                break;
            case 7:
                mainObj++;
                cout << "Выполнено." << endl;
                break;
            case 8:
                mainObj--;
                cout << "Выполнено." << endl;
                break;
            case 9: {
                Constructor secondObj("MegaBloks", 3, 500.0, 50);
                Constructor result = mainObj + secondObj;
                cout << "Результат сложения:" << result;
                break;
            }
            case 10: {
                Constructor testObj;
                cout << "Введите данные второго объекта для сравнения:" << endl;
                cin >> testObj;
                if (mainObj == testObj) cout << "Объекты равны!" << endl;
                else cout << "Объекты разные." << endl;
                break;
            }
            case 0:
                cout << "Завершение работы." << endl;
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);

    return 0;
}