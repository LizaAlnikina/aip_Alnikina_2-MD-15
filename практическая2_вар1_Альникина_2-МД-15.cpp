#include <iostream>
#include <string>
#include <vector>
#include <typeinfo>

using namespace std;

// Базовый абстрактный класс
class Toy {
protected:
    string name;
    int minAge;
    int maxAge;
    double price;

public:
    Toy() : name("NoName"), minAge(0), maxAge(0), price(0.0) {}
    Toy(string n, int mi, int ma, double p) : name(n), minAge(mi), maxAge(ma), price(p) {}
    Toy(const Toy& other) : name(other.name), minAge(other.minAge), maxAge(other.maxAge), price(other.price) {}
    virtual ~Toy() { cout << "[Debug: ~Toy() - " << name << " удалена]" << endl; }

    // Геттеры и сеттеры
    void setName(string n) { name = n; }
    string getName() const { return name; }
    void setPrice(double p) { price = p; }
    double getPrice() const { return price; }

    // виртуальные методы
    virtual void printClassName() = 0;
    virtual string getInfo() = 0;
    virtual void play() = 0;
    virtual void unpack() = 0;
    virtual void cleanup() = 0;
};

// НАСЛЕДНИК 1: КОНСТРУКТОР
class Lego : public Toy {
private:
    int partsCount;
public:
    Lego() : Toy(), partsCount(0) {}
    Lego(string n, int mi, int ma, double p, int pc) : Toy(n, mi, ma, p), partsCount(pc) {}
    
    void printClassName() override { cout << "Класс: Lego (Конструктор)" << endl; }
    
    string getInfo() override {
        return "Тип: Конструктор, Имя: " + name + ", Возраст: " + to_string(minAge) + "-" + 
               to_string(maxAge) + ", Цена: " + to_string(price) + ", Деталей: " + to_string(partsCount);
    }

    void play() override { cout << "Собираем модель из " << partsCount << " деталей Lego!" << endl; }
    void unpack() override { cout << "Открываем коробку Lego, высыпаем детали." << endl; }
    void cleanup() override { cout << "Пылесосим комнату, чтобы не наступить на детали." << endl; }

    // Уникальный метод
    void showBlueprints() {
        cout << ">>> Уникальный метод: Просматриваем инструкцию по сборке замка." << endl;
    }
};

// НАСЛЕДНИК 2: КУКЛА
class Doll : public Toy {
private:
    string material;
public:
    Doll() : Toy(), material("Plastic") {}
    Doll(string n, int mi, int ma, double p, string mat) : Toy(n, mi, ma, p), material(mat) {}

    void printClassName() override { cout << "Класс: Doll (Кукла)" << endl; }

    string getInfo() override {
        return "Тип: Кукла, Имя: " + name + ", Материал: " + material + ", Цена: " + to_string(price);
    }

    void play() override { cout << "Устраиваем чаепитие с куклой " << name << "." << endl; }
    void unpack() override { cout << "Аккуратно разрезаем крепления в коробке с куклой." << endl; }
    void cleanup() override { cout << "Сажаем куклу на полку." << endl; }

    // Уникальный метод
    void changeOutfit() {
        cout << ">>> Уникальный метод: Меняем платье кукле." << endl;
    }
};

// ГЛАВНАЯ ПРОГРАММА С МЕНЮ
void showMenu() {
    cout << "\n МЕНЮ \n"
         << "1. Добавить Конструктор\n"
         << "2. Добавить Куклу\n"
         << "3. Вызвать метод play() для ВСЕХ объектов (Полиморфизм)\n"
         << "4. Вывести информацию о всех объектах\n"
         << "5. Вызвать УНИКАЛЬНЫЙ метод для выбранного объекта (Dynamic Cast)\n"
         << "0. Выход\n"
         << "Ваш выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    vector<Toy*> storage; // Контейнер для хранения указателей на базу
    int choice;

    do {
        showMenu();
        cin >> choice;

        if (choice == 1) {
            storage.push_back(new Lego("Star Wars", 8, 99, 5000, 1200));
            cout << "Конструктор добавлен!" << endl;
        } 
        else if (choice == 2) {
            storage.push_back(new Doll("Barbie", 3, 12, 1500, "Vinyl"));
            cout << "Кукла добавлена!" << endl;
        }
        else if (choice == 3) {
            cout << "\n--- Коллективная игра ---\n";
            for (auto t : storage) t->play();
        }
        else if (choice == 4) {
            cout << "\n--- Список всех игрушек ---\n";
            for (auto t : storage) {
                t->printClassName();
                cout << t->getInfo() << endl;
            }
        }
        else if (choice == 5) {
            if (storage.empty()) { cout << "Сначала добавьте игрушку!"; continue; }
            int idx;
            cout << "Введите номер объекта (0 - " << storage.size()-1 << "): "; cin >> idx;
            
            if (idx >= 0 && idx < storage.size()) {
                // Проверка типа через typeid (как в задании)
                cout << "Проверка через typeid: " << typeid(*storage[idx]).name() << endl;

                // Вызов через dynamic_cast
                Lego* l = dynamic_cast<Lego*>(storage[idx]);
                Doll* d = dynamic_cast<Doll*>(storage[idx]);

                if (l) l->showBlueprints();
                else if (d) d->changeOutfit();
            }
        }

    } while (choice != 0);

    // Очистка памяти
    for (auto t : storage) delete t;
    storage.clear();

    return 0;
}