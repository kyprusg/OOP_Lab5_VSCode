#include <iostream>

class Base {
public:
    int value = 10;

    Base() {
        std::cout << "Base()\n";
    }

    Base(Base* obj) : value(obj->value) {
        std::cout << "Base(Base*)\n";
    }

    Base(Base& obj) : value(obj.value) {
        std::cout << "Base(Base&)\n";
    }

    virtual const char* type() const {
        return "Base";
    }

    virtual ~Base() {
        std::cout << "~Base(), value = " << value << '\n';
    }
};

class Desc : public Base {
public:
    int extra = 100;

    Desc() {
        std::cout << "Desc()\n";
    }

    Desc(Desc* obj) : Base(obj), extra(obj->extra) {
        std::cout << "Desc(Desc*)\n";
    }

    Desc(Desc& obj) : Base(obj), extra(obj.extra) {
        std::cout << "Desc(Desc&)\n";
    }

    const char* type() const override {
        return "Desc";
    }

    ~Desc() override {
        std::cout << "~Desc(), extra = " << extra << '\n';
    }
};

void printObject(const char* functionName, Base& obj) {
    std::cout << functionName << ": type = " << obj.type()
              << ", value = " << obj.value
              << ", can cast to Desc = "
              << (dynamic_cast<Desc*>(&obj) != nullptr)
              << '\n';
}

// По значению. У функции своя копия Base.
void func1(Base obj) {
    ++obj.value;
    printObject("func1", obj);
}

// По указателю. Через адрес обращаемся к исходному объекту.
void func2(Base* obj) {
    if (obj == nullptr) {
        std::cout << "func2: nullptr\n";
        return;
    }

    ++obj->value;
    printObject("func2", *obj);
}

// По ссылке. Параметр obj привязан к исходному объекту.
void func3(Base& obj) {
    ++obj.value;
    printObject("func3", obj);
}

int main() {
    std::cout << std::boolalpha;

    Base base;
    Desc desc;

    std::cout << "\nPass Base\n";
    func1(base);
    std::cout << "Original after func1: " << base.value << '\n';
    func2(&base);
    func3(base);
    std::cout << "Original after func3: " << base.value << '\n';

    std::cout << "\nPass Desc\n";
    func1(desc);
    std::cout << "Original after func1: " << desc.value << '\n';
    func2(&desc);
    func3(desc);
    std::cout << "Original after func3: " << desc.value << '\n';

    std::cout << "\nPass nullptr\n";
    func2(nullptr);

    std::cout << "\nExplicit constructor calls\n";
    {
        Base baseFromPointer(&base);
        Desc descFromPointer(&desc);
        Desc descFromReference(desc);
    }
}