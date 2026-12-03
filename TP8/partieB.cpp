#include <print>
#include <string>
#include <stdexcept>

class Trace {
public:
    explicit Trace(std::string nom) : nom_{std::move(nom)} {
        std::println("+{}", nom_);
    }
    ~Trace() { std::println("-{}", nom_); }
private:
    std::string nom_;
};

class Fragile {
public:
    explicit Fragile(bool echouer) : premier_{"premier"}, second_{"second"} {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }
    ~Fragile() { std::println(" corps du destructeur de Fragile"); }
private:
    Trace premier_;
    Trace second_;
};

int main() {
    std::println("=== B.1 avec true ===");
    try {
        Fragile f{true};
        std::println("on ne doit jamais voir ça");
    } catch (const std::exception& e) {
        std::println("exception : {}", e.what());
    }

    std::println("\n=== B.2 avec false ===");
    try {
        Fragile f{false};
        std::println("construction réussie");
    } catch (const std::exception& e) {
        std::println("exception : {}", e.what());
    }
}
