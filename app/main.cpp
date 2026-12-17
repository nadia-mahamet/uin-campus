#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <format>
#include <iostream>
#include <print>
#include <utility>
#include <vector>

[[nodiscard]] uin::Matricule
saisirMatricule(uin::Matricule::Generateur &generateur) {
    while (true) {
        const std::string saisie =
            uin::lireTexte("  Matricule (Entrée = attribution automatique) : ");
        if (saisie.empty()) {
            uin::Matricule attribue = generateur.suivant();
            std::println("  -> matricule attribué : {}", attribue.texte());
            return attribue;
        }
        if (uin::Matricule::estValide(saisie)) {
            return uin::Matricule{saisie};
        }
        std::println("  Format attendu : {}-AAAA-NNN (ex. {}-2026-001)",
                     uin::Matricule::prefixe, uin::Matricule::prefixe);
    }
}
uin::UE saisirUE(int numero) {
    std::println("\nUE {}", numero);
    return uin::UE{uin::lireTexteNonVide(" Code : "),
                   uin::lireTexteNonVide(" Intitule : "),
                   uin::lireEntier(" Credits (1 a 30) : ", 1, 30),
                   uin::lireEntier(" Coefficient (1 a 10) : ", 1, 10)};
}

void afficherReleve(const uin::Etudiant &e) {
    std::println("\n{:=<64}", "");
    std::println("Releve - {} ({})", e.nomComplet(), e.matricule());
    std::println("{:=<64}", "");
    for (const auto &r : e.resultats()) {
        std::println("{:<32} {:>6.2f}", r.ue.intitule(), r.note.valeur());
    }
    std::println("Moyenne : {:.2f} - {}", uin::arrondir(e.moyenne()),
                 uin::libelle(e.mention()));
}

void afficherClassement(const uin::Promotion &promotion) {
    std::println("\n{:=<64}", "");
    std::println("Classement - {} ({} etudiant(s))", promotion.nom(),
                 promotion.effectif());
    std::println("{:=<64}", "");
    for (const auto &ligne : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", ligne.rang,
                     ligne.etudiant->nomComplet(),
                     uin::arrondir(ligne.etudiant->moyenne()),
                     uin::libelle(ligne.etudiant->mention()));
    }
}

int main(int argc, char *argv[]) {
    try {
        std::println("UIN-Campus {} - Saisie d'une promotion\n",
                     uin::version());
        uin::Promotion promotion{
            uin::lireTexteNonVide("Nom de la promotion : ")};
        const int nbUE =
            uin::lireEntier("Nombre d'UE du semestre (1 a 30) : ", 1, 30);
        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }
        const int anneeEntree =
            uin::lireEntier("\nAnnee d'entree (2000 a 2100) : ", 2000, 2100);
        uin::Matricule::Generateur generateur{anneeEntree};
        const int nbEtudiants =
            uin::lireEntier("\nNombre d'etudiants (1 a 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nEtudiant {}", i);
            uin::Etudiant etudiant{
                uin::Identite{
                    .matricule = saisirMatricule(generateur),
                    .nom = uin::lireTexteNonVide("  Nom : "),
                    .prenom = uin::lireTexteNonVide("  Prenom : "),
                },
            };
            for (const uin::UE &ue : ues) {
                const double note =
                    uin::lireNote(std::format(" Note en {} : ", ue.code()));
                etudiant.enregistrerResultat(ue, uin::Note{note});
            }
            try {
                promotion.inscrire(std::move(etudiant));
            } catch (const std::invalid_argument &e) {
                std::println(std::cerr, " {} - etudiant ignore", e.what());
            }
        }
        for (const uin::Etudiant &e : promotion.etudiants()) {
            afficherReleve(e);
        }
        afficherClassement(promotion);
    } catch (const std::exception &e) {
        std::println(std::cerr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
