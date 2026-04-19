#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <typeinfo>
#include <locale.h>
using namespace std;

// ========================= БАЗОВЫЙ АБСТРАКТНЫЙ КЛАСС =========================
class Cat {
protected:
    double weight;   // вес (кг)
    string gender;   // пол
    int age;         // возраст (годы)
    string name;     // имя

public:
    // Конструктор без параметров
    Cat() : weight(0.0), gender("unknown"), age(0), name("noname") {}

    // Конструктор с параметрами
    Cat(double w, const string& g, int a, const string& n)
        : weight(w), gender(g), age(a), name(n) {
    }

    // Конструктор копирования
    Cat(const Cat& other)
        : weight(other.weight), gender(other.gender), age(other.age), name(other.name) {
    }

    // Виртуальный деструктор (важен для полиморфизма)
    virtual ~Cat() {}

    // Геттеры и сеттеры
    double getWeight() const { return weight; }
    void setWeight(double w) { weight = w; }

    string getGender() const { return gender; }
    void setGender(const string& g) { gender = g; }

    int getAge() const { return age; }
    void setAge(int a) { age = a; }

    string getName() const { return name; }
    void setName(const string& n) { name = n; }

    // Чисто виртуальные методы (обязательны к реализации в наследниках)
    virtual void play() const = 0;          // играть
    virtual void feed() const = 0;          // покормить
    virtual void pet() const = 0;           // погладить

    // Метод вывода имени класса
    virtual void printClassName() const = 0;

    // Метод вывода всей информации об объекте
    virtual string toString() const = 0;
};

// ========================= ПРОИЗВОДНЫЕ КЛАССЫ =========================

// 1. Шотландская вислоухая
class ScottishFold : public Cat {
private:
    bool isFoldEared; // уникальное поле: вислоухость

public:
    // Конструкторы
    ScottishFold() : Cat(), isFoldEared(true) {}
    ScottishFold(double w, const string& g, int a, const string& n, bool fold)
        : Cat(w, g, a, n), isFoldEared(fold) {
    }
    ScottishFold(const ScottishFold& other)
        : Cat(other), isFoldEared(other.isFoldEared) {
    }

    ~ScottishFold() {}

    // Геттер/сеттер уникального поля
    bool getIsFoldEared() const { return isFoldEared; }
    void setIsFoldEared(bool fold) { isFoldEared = fold; }

    // Реализация чисто виртуальных методов
    void play() const override {
        cout << name << " (шотландская вислоухая) играет с мячиком.\n";
    }
    void feed() const override {
        cout << name << " ест рыбу и пьёт молоко.\n";
    }
    void pet() const override {
        cout << name << " мурлычет и трётся головой.\n";
    }
    void printClassName() const override {
        cout << "Класс: ScottishFold (шотландская вислоухая)\n";
    }
    string toString() const override {
        return "Шотландская вислоухая: имя=" + name + ", пол=" + gender +
            ", возраст=" + to_string(age) + ", вес=" + to_string(weight) +
            ", вислоухость=" + (isFoldEared ? "да" : "нет");
    }

    // Уникальный метод
    void shakeEars() const {
        cout << name << " трясёт ушами! Очень мило.\n";
    }
};

// 2. Мейн-кун
class MaineCoon : public Cat {
private:
    double tailLength; // длина хвоста (см) — уникальное поле

public:
    MaineCoon() : Cat(), tailLength(30.0) {}
    MaineCoon(double w, const string& g, int a, const string& n, double tail)
        : Cat(w, g, a, n), tailLength(tail) {
    }
    MaineCoon(const MaineCoon& other) : Cat(other), tailLength(other.tailLength) {}
    ~MaineCoon() {}

    double getTailLength() const { return tailLength; }
    void setTailLength(double len) { tailLength = len; }

    void play() const override {
        cout << name << " (мейн-кун) приносит игрушку в зубах.\n";
    }
    void feed() const override {
        cout << name << " ест курицу с большим аппетитом.\n";
    }
    void pet() const override {
        cout << name << " громко мурлычет, как трактор.\n";
    }
    void printClassName() const override {
        cout << "Класс: MaineCoon (мейн-кун)\n";
    }
    string toString() const override {
        return "Мейн-кун: имя=" + name + ", пол=" + gender +
            ", возраст=" + to_string(age) + ", вес=" + to_string(weight) +
            ", длина хвоста=" + to_string(tailLength) + " см";
    }

    // Уникальный метод
    void hunt() const {
        cout << name << " охотится на игрушечную мышь.\n";
    }
};

// 3. Персидская кошка
class Persian : public Cat {
private:
    string furColor; // цвет шерсти — уникальное поле

public:
    Persian() : Cat(), furColor("white") {}
    Persian(double w, const string& g, int a, const string& n, const string& color)
        : Cat(w, g, a, n), furColor(color) {
    }
    Persian(const Persian& other) : Cat(other), furColor(other.furColor) {}
    ~Persian() {}

    string getFurColor() const { return furColor; }
    void setFurColor(const string& color) { furColor = color; }

    void play() const override {
        cout << name << " (персидская) лениво катает клубок.\n";
    }
    void feed() const override {
        cout << name << " ест деликатесный корм.\n";
    }
    void pet() const override {
        cout << name << " щурится от удовольствия.\n";
    }
    void printClassName() const override {
        cout << "Класс: Persian (персидская)\n";
    }
    string toString() const override {
        return "Персидская: имя=" + name + ", пол=" + gender +
            ", возраст=" + to_string(age) + ", вес=" + to_string(weight) +
            ", цвет шерсти=" + furColor;
    }

    // Уникальный метод
    void sleepOnSofa() const {
        cout << name << " спит на диване, свернувшись калачиком.\n";
    }
};

// 4. Сфинкс
class Sphynx : public Cat {
private:
    int skinFolds; // количество складок кожи — уникальное поле

public:
    Sphynx() : Cat(), skinFolds(5) {}
    Sphynx(double w, const string& g, int a, const string& n, int folds)
        : Cat(w, g, a, n), skinFolds(folds) {
    }
    Sphynx(const Sphynx& other) : Cat(other), skinFolds(other.skinFolds) {}
    ~Sphynx() {}

    int getSkinFolds() const { return skinFolds; }
    void setSkinFolds(int folds) { skinFolds = folds; }

    void play() const override {
        cout << name << " (сфинкс) греется на солнце и играет.\n";
    }
    void feed() const override {
        cout << name << " ест мясное пюре.\n";
    }
    void pet() const override {
        cout << name << " тёплый и бархатистый на ощупь.\n";
    }
    void printClassName() const override {
        cout << "Класс: Sphynx (сфинкс)\n";
    }
    string toString() const override {
        return "Сфинкс: имя=" + name + ", пол=" + gender +
            ", возраст=" + to_string(age) + ", вес=" + to_string(weight) +
            ", складок кожи=" + to_string(skinFolds);
    }

    // Уникальный метод
    void warmUp() const {
        cout << name << " залезает под одеяло греться.\n";
    }
};

// ========================= ГЛАВНАЯ ФУНКЦИЯ И МЕНЮ =========================
int main() {
    setlocale(LC_ALL, "Russian");
    vector<shared_ptr<Cat>> cats; // контейнер указателей на базовый класс
    int choice;

    do {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Добавить новую кошку\n";
        cout << "2. Выполнить метод 'играть' для всех кошек\n";
        cout << "3. Выполнить метод 'покормить' для всех кошек\n";
        cout << "4. Выполнить метод 'погладить' для всех кошек\n";
        cout << "5. Вывести информацию о всех кошках\n";
        cout << "6. Выполнить уникальный метод выбранной кошки\n";
        cout << "0. Выйти\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        if (choice == 1) {
            int type;
            cout << "Выберите тип кошки:\n";
            cout << "1. Шотландская вислоухая\n2. Мейн-кун\n3. Персидская\n4. Сфинкс\n";
            cin >> type;

            double w;
            string g, n;
            int a;
            cout << "Вес (кг): "; cin >> w;
            cout << "Пол (male/female): "; cin >> g;
            cout << "Возраст (лет): "; cin >> a;
            cout << "Имя: "; cin >> n;

            switch (type) {
            case 1: {
                bool fold;
                cout << "Вислоухость (1 - да, 0 - нет): "; cin >> fold;
                cats.push_back(make_shared<ScottishFold>(w, g, a, n, fold));
                break;
            }
            case 2: {
                double tail;
                cout << "Длина хвоста (см): "; cin >> tail;
                cats.push_back(make_shared<MaineCoon>(w, g, a, n, tail));
                break;
            }
            case 3: {
                string color;
                cout << "Цвет шерсти: "; cin >> color;
                cats.push_back(make_shared<Persian>(w, g, a, n, color));
                break;
            }
            case 4: {
                int folds;
                cout << "Количество складок кожи: "; cin >> folds;
                cats.push_back(make_shared<Sphynx>(w, g, a, n, folds));
                break;
            }
            default: cout << "Неверный тип!\n";
            }
            cout << "Кошка добавлена!\n";
        }
        else if (choice == 2) {
            for (auto& cat : cats) cat->play();
        }
        else if (choice == 3) {
            for (auto& cat : cats) cat->feed();
        }
        else if (choice == 4) {
            for (auto& cat : cats) cat->pet();
        }
        else if (choice == 5) {
            for (size_t i = 0; i < cats.size(); ++i) {
                cout << i + 1 << ". " << cats[i]->toString() << endl;
            }
        }
        else if (choice == 6) {
            if (cats.empty()) {
                cout << "Нет ни одной кошки!\n";
                continue;
            }
            cout << "Выберите кошку (номер от 1 до " << cats.size() << "): ";
            int idx;
            cin >> idx;
            if (idx < 1 || idx > cats.size()) {
                cout << "Неверный номер!\n";
                continue;
            }
            auto& cat = cats[idx - 1];

            // Проверка типа с помощью typeid и dynamic_cast
            if (typeid(*cat) == typeid(ScottishFold)) {
                dynamic_cast<ScottishFold*>(cat.get())->shakeEars();
            }
            else if (typeid(*cat) == typeid(MaineCoon)) {
                dynamic_cast<MaineCoon*>(cat.get())->hunt();
            }
            else if (typeid(*cat) == typeid(Persian)) {
                dynamic_cast<Persian*>(cat.get())->sleepOnSofa();
            }
            else if (typeid(*cat) == typeid(Sphynx)) {
                dynamic_cast<Sphynx*>(cat.get())->warmUp();
            }
            else {
                cout << "Неизвестный тип кошки.\n";
            }
        }
    } while (choice != 0);

    cout << "Программа завершена.\n";
    return 0;
}