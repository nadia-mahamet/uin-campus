#include "uincampus/etudiant.hpp"
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/version.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <string>
#include <utility>

namespace {

void afficherReleve(const uin::Etudiant &etudiant) {
    std::cout << std::format("\n=== Relevé : {} ({}) ===\n",
                             etudiant.nomComplet(), etudiant.matricule());
    for (const auto &ligne : etudiant.resultats()) {
        std::cout << std::format(
            "  - {} ({}) : {:.2f}/20 [crédits : {}, coeff : {:.2f}]\n",
            ligne.ue.code(), ligne.ue.intitule(), ligne.note.valeur(),
            ligne.ue.credits(), ligne.ue.coefficient());
    }
    std::cout << std::format("Moyenne générale : {:.2f}/20\n",
                             etudiant.moyenne());
    std::cout << std::format(
        "Mention          : {}\n",
        etudiant.mention() == uin::Mention::TresBien    ? "Tres bien"
        : etudiant.mention() == uin::Mention::Bien      ? "Bien"
        : etudiant.mention() == uin::Mention::AssezBien ? "Assez bien"
        : etudiant.mention() == uin::Mention::Passable  ? "Passable"
                                                        : "Aucune");
    std::cout << std::format("Crédits          : {} / {}\n",
                             etudiant.creditsObtenus(),
                             etudiant.creditsInscrits());
}

} // namespace

[[nodiscard]] uin::UE saisirUE(int numero) {
    std::cout << "\nUE " << numero << '\n';
    std::string code = uin::lireTexteNonVide(" Code : ");
    std::string intitule = uin::lireTexteNonVide(" Intitulé : ");
    const int credits = uin::lireEntier(" Crédits (1 à 30) : ", 1, 30);
    const int coefficient = uin::lireEntier(
        " Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);
    if (coefficient == 0) {
        return uin::UE{std::move(code), std::move(intitule), credits};
    }
    return uin::UE{std::move(code), std::move(intitule), credits,
                   static_cast<double>(coefficient)};
}

int main() {
    try {
        std::cout << std::format("UIN Campus - version {}\n", uin::version());
        uin::Etudiant etudiant{{
            .matricule = uin::lireTexteNonVide("Matricule : "),
            .nom = uin::lireTexteNonVide("Nom : "),
            .prenom = uin::lireTexteNonVide("Prénom : "),
        }};
        const int nbUE = uin::lireEntier("Nombre d'UE : ", 1, 50);
        for (int i = 1; i <= nbUE; ++i) {
            uin::UE ue = saisirUE(i);
            const double note = uin::lireNote(" Note (/20) : ");
            etudiant.enregistrerResultat(ue, uin::Note{note});
        }
        afficherReleve(etudiant);
        return EXIT_SUCCESS;
    } catch (const std::exception &e) {
        std::cerr << std::format("Erreur : {}\n", e.what());
        return EXIT_FAILURE;
    }
}
