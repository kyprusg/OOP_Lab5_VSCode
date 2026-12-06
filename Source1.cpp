#include <iostream>
class Base {
public:
    Base() {
        std::cout << "Base constructor calls\n";
    }

    void ordinary() {
        std::cout << "Base::ordinary\n";
    }

    virtual void action() {
        std::cout << "Base::action\n";
    }

    virtual void inherited() {
        std::cout << "Base::inherited\n";
    }

    void callOrdinary() {
        ordinary();
    }

    void callVirtual() {
        action();
    }

    virtual ~Base() {
        std::cout << "Base destructor calls ";
        action();
    }
};

class Desc : public Base {
public:
    Desc() {
        std::cout << "Desc constructor\n";
    }

    void ordinary() {
        std::cout << "Desc::ordinary\n";
    }

    void action() override {
        std::cout << "Desc::action\n";
    }

    ~Desc() override {
        std::cout << "Desc destructor\n";
    }
};

int main() {
    Desc* derived = new Desc;
    Base* base = derived;

    std::cout << "\nOrdinary methods\n";
    base->ordinary();
    derived->ordinary();

    std::cout << "\nVirtual methods\n";
    base->action();
    derived->action();

    std::cout << "\nCalls from Base methods\n";
    derived->callOrdinary();
    derived->callVirtual();

    std::cout << "\nInherited and explicitly selected methods\n";
    derived->inherited();
    base->Base::action();

    std::cout << "\nDelete through Base*\n";
    delete base;
}
