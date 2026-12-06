#include <iostream>
#include <memory>
#include <utility>

class Tracked {
public:
    Tracked(const char* name) : name(name) {
        std::cout << "Created " << name << '\n';
    }

    ~Tracked() {
        std::cout << "Destroyed " << name << '\n';
    }

    void show() const {
        std::cout << "Using " << name << '\n';
    }

private:
    const char* name;
};

// Создаём динамический объект и возвращаем единственного владельца
std::unique_ptr<Tracked> createUnique() {
    return std::make_unique<Tracked>("unique");
}

// Временно обращаемся к объекту через ссылку
void inspect(const Tracked& obj) {
    obj.show();
}

// Получаем владение объектом через параметр
void consume(std::unique_ptr<Tracked> owner) {
    owner->show();
    std::cout << "Leaving consume()\n";
}

// Создаём динамический объект и возвращаем первого владельца
std::shared_ptr<Tracked> createShared() {
    return std::make_shared<Tracked>("shared");
}

// При передаче по значению параметр становится ещё одним владельцем.
std::shared_ptr<Tracked> share(std::shared_ptr<Tracked> owner) {
    std::cout << "Inside share(), owners = " << owner.use_count() << '\n';
    return owner;
}

// При передаче по ссылке новый shared_ptr не создаётся.
void inspectShared(const std::shared_ptr<Tracked>& owner) {
    std::cout << "Inside inspectShared(), owners = "
              << owner.use_count() << '\n';
    owner->show();
}

int main() {
    std::cout << std::boolalpha;

    std::cout << "1. Local object and unique_ptr\n";
    std::unique_ptr<Tracked> uniqueOwner;

    {
        Tracked local("local");
        auto temporaryOwner = createUnique();

        uniqueOwner = std::move(temporaryOwner);
        std::cout << "temporaryOwner is empty: "
                  << (temporaryOwner == nullptr) << '\n';

        std::cout << "Leaving the inner block\n";
    }

    inspect(*uniqueOwner);
    consume(std::move(uniqueOwner));

    std::cout << "uniqueOwner is empty: "
              << (uniqueOwner == nullptr) << '\n';

    std::cout << "\n2. shared_ptr\n";
    auto first = createShared();
    std::cout << "After createShared(), owners = "
              << first.use_count() << '\n';

    auto second = first;
    std::cout << "After copying, owners = " << first.use_count() << '\n';

    auto third = share(first);
    std::cout << "After share(), owners = " << third.use_count() << '\n';

    inspectShared(third);

    first.reset();
    second.reset();
    std::cout << "Before last reset(), owners = "
              << third.use_count() << '\n';

    third.reset();
}