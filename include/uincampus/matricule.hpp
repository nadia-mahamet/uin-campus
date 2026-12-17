#pragma once

#include <string>
#include <string_view>

namespace uin {

class Matricule {
  public:
    static constexpr std::string_view prefixe = "UIN";
    static constexpr int numeroMax = 999;

    class Generateur {
      public:
        Generateur(int annee, int dernierNumero = 0);
        Matricule suivant();

      private:
        int annee_;
        int dernierNumero_;
    };

    Matricule(std::string texte);

    [[nodiscard]] static bool estValide(std::string_view texte);
    [[nodiscard]] int annee() const;
    [[nodiscard]] int numero() const;
    [[nodiscard]] const std::string &texte() const { return texte_; }

  private:
    std::string texte_;
};

} // namespace uin
