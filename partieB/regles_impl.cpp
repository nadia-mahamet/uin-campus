module;
#include <array>
#include <string_view>
module uin.regles;

namespace uin {
Mention mentionPour(double moyenne) {
    int rang{0};
    for (double seuil : seuilsMentions) {
        if (moyenne >= seuil) ++rang;
    }
    return static_cast<Mention>(rang);
}

std::string_view libelle(Mention mention) {
    using enum Mention;
    switch (mention) {
        case Ajourne: return "Ajourné";
        case Passable: return "Passable";
        case AssezBien: return "Assez bien";
        case Bien: return "Bien";
        case TresBien: return "Très bien";
    }
    return "Inconnue";
 }
}// <--ferme le 1 er namespace

namespace uin {
  std::string_view secret() {
    return "secret"; 
 }
}
