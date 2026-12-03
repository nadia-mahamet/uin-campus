#include <print>
#include <string>
#include <memory>

class Trace {
public:
    explicit Trace(std::string nom) : nom_{std::move(nom)} {
        std::println("+{}", nom_);
    }
    Trace(const Trace& autre) : nom_{autre.nom_} {
        std::println("copie de {}", nom_);
    }
    ~Trace() {
        std::println("-{}", nom_);
    }
private:
    std::string nom_;
};

class Salle {
public:
    Salle() : tableau_{"tableau"}, projecteur_{"projecteur"} {
        std::println("Salle prête");
    }
    ~Salle() { std::println("Salle fermée"); }
private:
    Trace tableau_;
    Trace projecteur_;
};
void A2() {
    std::println("\n=== A.2 avec const ===");
    {
        const Trace& ref = Trace{"prolongé"};
        std::println("fin du bloc");
    }
}

int main() {
    std::println("=== A.1 ===");
    {
        Salle s;
        std::println("cours");
    }
        A2();

    std::println("\n=== A.3 ===");
    {
        auto* p = new Trace{"dynamique"};
        std::println("fin du bloc, pas de delete");
        (void)p;
    }

    std::println("\n=== A.4 ===");
    {
        auto p = std::make_unique<Trace>("dynamique");
        std::println("dans le bloc");
    }
    std::println("après le bloc");
}
