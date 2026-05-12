#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>

// Bazovyi klas
class Pet {
protected:
    std::string imya;
    int vik;
    std::string kolir;
    inline static std::string vlasnyk = "Ne vkazano";

public:
    Pet(const std::string& n, int a, const std::string& c)
        : imya(n), vik(a), kolir(c) {}

    virtual ~Pet() {}

    virtual void makeSound() const {
        std::cout << imya << " vydaye zvuk...\n";
    }

    virtual void info() const {
        std::cout << "Imya: " << imya << ", Vik: " << vik << ", Kolir: " << kolir << "\n";
    }

    std::string getImya() const {
        return imya;
    }

    static void setVlasnyk(const std::string& newVlasnyk) {
        vlasnyk = newVlasnyk;
    }

    static void printVlasnyk() {
        std::cout << "Vlasnyk tvarin: " << vlasnyk << "\n";
    }

    friend std::ostream& operator<<(std::ostream& os, const Pet& p) {
        os << "[Tvaryna] Imya: " << p.imya << ", Vik: " << p.vik << ", Kolir: " << p.kolir;
        return os;
    }
};

// Pokhidnyi klas
class Kishka : public Pet {
    std::string poroda;
    bool domashnya;

public:
    Kishka(const std::string& n, int a, const std::string& c,
           const std::string& p, bool d)
        : Pet(n, a, c), poroda(p), domashnya(d) {}

    void makeSound() const override {
        std::cout << imya << " kaze: Myau!\n";
    }

    void info() const override {
        std::cout << "Kishka: " << imya << ", Vik: " << vik << ", Kolir: " << kolir
                  << ", Poroda: " << poroda
                  << ", Domashnya: " << (domashnya ? "Tak" : "Ni") << "\n";
    }

    friend std::ostream& operator<<(std::ostream& os, const Kishka& k) {
        os << "[Kishka] Imya: " << k.imya << ", Vik: " << k.vik
           << ", Kolir: " << k.kolir << ", Poroda: " << k.poroda
           << ", Domashnya: " << (k.domashnya ? "Tak" : "Ni");
        return os;
    }
};

// Kontener
std::vector<std::shared_ptr<Pet>> tvaryny;

void addPet(const std::shared_ptr<Pet>& pet) {
    tvaryny.push_back(pet);
}

void removePetByImya(const std::string& name) {
    tvaryny.erase(std::remove_if(tvaryny.begin(), tvaryny.end(),
        [&name](const std::shared_ptr<Pet>& p) {
            return p->getImya() == name;
        }), tvaryny.end());
}

std::shared_ptr<Pet> findPetByImya(const std::string& name) {
    for (const auto& pet : tvaryny) {
        if (pet->getImya() == name)
            return pet;
    }
    return nullptr;
}

void printAll() {
    for (const auto& p : tvaryny) {
        p->info();
    }
}

// === Demonstratsiya ===
int main() {
    Pet::setVlasnyk("Anna");
    Pet::printVlasnyk();

    auto k1 = std::make_shared<Kishka>("Murka", 3, "Bila", "Persydska", true);
    auto k2 = std::make_shared<Kishka>("Barsyk", 5, "Rudyy", "Meyn-kun", false);
    auto k3 = std::make_shared<Kishka>("Snizhok", 2, "Siryj", "Sfinks", true);

    addPet(k1);
    addPet(k2);
    addPet(k3);

    std::cout << "\n--- Vsya kolektsiya ---\n";
    printAll();

    std::cout << "\n--- Zvuky tvarin ---\n";
    for (const auto& p : tvaryny) p->makeSound();

    std::cout << "\n--- Vydalennia 'Barsyk' ---\n";
    removePetByImya("Barsyk");
    printAll();

    std::cout << "\n--- Poshuk tvaryny po imeni ---\n";
    std::cout << "Vvedit imya dlya poshuku: ";
    std::string zapyt;
    std::getline(std::cin, zapyt);

    auto found = findPetByImya(zapyt);
    if (found)
        std::cout << "Znaideno: " << *found << "\n";
    else
        std::cout << "Tvaryna z takim imyam ne znaydena.\n";

    return 0;
}
