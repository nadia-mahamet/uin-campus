#include <print>
#include <string>
#include <vector>
#include <utility>

int nb_copies = 0;

class Traceur {
public:
    explicit Traceur(std::string nom) : nom_{std::move(nom)} {}
    Traceur(const Traceur& autre) : nom_{autre.nom_} {
        nb_copies++;
        std::println("copie de {}", nom_);
    }
private:
    std::string nom_;
};

int main() {
    std::println("1 : push_back sans reserve");
    {
        nb_copies = 0;
        std::vector<Traceur> v;
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
        std::println("-> {} copies", nb_copies);
    }

    std::println("\n2 : push_back avec reserve");
    {
        nb_copies = 0;
        std::vector<Traceur> v;
        v.reserve(3);
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
        std::println("-> {} copies", nb_copies);
    }

    std::println("\n3 : emplace_back sans reserve");
    {
        nb_copies = 0;
        std::vector<Traceur> v;
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
        std::println("-> {} copies", nb_copies);
    }

    std::println("\n4 : emplace_back avec reserve");
    {
        nb_copies = 0;
        std::vector<Traceur> v;
        v.reserve(3);
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
        std::println("-> {} copies", nb_copies);
    }
}
