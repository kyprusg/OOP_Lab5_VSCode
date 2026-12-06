#include <iostream>
#include <memory>

class Base {
public:
    Base() {
        std::cout << "Created #" << id << '\n';
    }

    Base(const Base& other) {
        std::cout << "Copied #" << other.id << " into #" << id << '\n';
    }

    ~Base() {
        std::cout << "Destroyed #" << id << '\n';
    }

    int number() const {
        return id;
    }

private:
    inline static int nextId = 0;
    int id = ++nextId;
};

// 1. Возвращаем копию локального static.
Base func1() {
    static Base obj;
    return obj;
}

// 2. Возвращаем адрес локального static.
Base* func2() {
    static Base obj;
    return &obj;
}

// 3. Возвращаем ссылку на локальный static.
Base& func3() {
    static Base obj;
    return obj;
}

// 4. Возвращаем копию объекта, созданного через new.
Base func4() {
    std::unique_ptr<Base> obj(new Base);
    return *obj;
}

// 5. Возвращаем адрес объекта, созданного через new.
Base* func5() {
    return new Base;
}

// 6. Возвращаем ссылку на объект, созданный через new.
Base& func6() {
    return *new Base;
}

int main() {
    {
        std::cout << "\n1. Static object by value\n";
        Base a = func1();
        std::cout << "Result #" << a.number() << '\n';

        std::cout << "\n2. Pointer to static object\n";
        Base* b = func2();
        std::cout << "Result #" << b->number() << '\n';

        std::cout << "\n3. Reference to static object\n";
        Base& c = func3();
        std::cout << "Result #" << c.number() << '\n';

        std::cout << "\n4. Dynamic object by value\n";
        Base d = func4();
        std::cout << "Result #" << d.number() << '\n';

        std::cout << "\n5. Pointer to dynamic object\n";
        Base* e = func5();
        std::cout << "Result #" << e->number() << '\n';
        delete e;

        std::cout << "\n6. Reference to dynamic object\n";
        Base& f = func6();
        std::cout << "Result #" << f.number() << '\n';
        // func6 вернула ссылку на объект, созданный через new.
        delete &f;

        std::cout << "\nEnd of inner block\n";
    }
}