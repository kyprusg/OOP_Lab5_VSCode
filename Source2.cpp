#include <iostream>
#include <string>
#include <typeinfo>

class Base {
public:
    virtual ~Base() = default;

    virtual std::string classname() {
        return "Base";
    }

    virtual bool isA(std::string name) {
        return name == "Base";
    }
};

class Desc : public Base {
public:
    std::string classname() override {
        return "Desc";
    }

    bool isA(std::string name) override {
        return name == "Desc" || Base::isA(name);
    }

    void special() {
        std::cout << "Desc::special\n";
    }
};

class MoreDesc : public Desc {
public:
    std::string classname() override {
        return "MoreDesc";
    }

    bool isA(std::string name) override {
        return name == "MoreDesc" || Desc::isA(name);
    }
};

void check(Base* obj) {
    std::cout << "\nclassname() = " << obj->classname() << '\n';
    std::cout << "classname() == Desc: "
              << (obj->classname() == "Desc") << '\n';
    std::cout << "isA(Desc): " << obj->isA("Desc") << '\n';
    std::cout << "isA(Base): " << obj->isA("Base") << '\n';

    // Перед static_cast проверяем, что объект можно использовать как Desc.
    if (obj->isA("Desc")) {
        Desc* desc = static_cast<Desc*>(obj);
        std::cout << "isA + static_cast: ";
        desc->special();
    } else {
        std::cout << "isA + static_cast: skipped\n";
    }

    if (Desc* desc = dynamic_cast<Desc*>(obj)) {
        std::cout << "dynamic_cast<Desc*>: ";
        desc->special();
    } else {
        std::cout << "dynamic_cast<Desc*>: nullptr\n";
    }

    try {
        Desc& desc = dynamic_cast<Desc&>(*obj);
        std::cout << "dynamic_cast<Desc&>: ";
        desc.special();
    } catch (const std::bad_cast&) {
        std::cout << "dynamic_cast<Desc&>: std::bad_cast\n";
    }
}

int main() {
    std::cout << std::boolalpha;

    Base base;
    Desc desc;
    MoreDesc moreDesc;

    check(&base);
    check(&desc);
    check(&moreDesc);

}