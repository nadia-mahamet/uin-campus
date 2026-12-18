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
            std::println("  -> matricule attribué : {}", attribue);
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

uin::EtatCivil saisirEtatCivil() {
    return uin::EtatCivil{.nom = uin::lireTexteNonVide(" Nom : "),
                          .prenom = uin::lireTexteNonVide(" Prenom : ")};
}

uin::Grade saisirGrade() {
    std::println("Grade : 1=Assistant, 2=Maitre-assistant, 3=Maitre de "
                 "conferences, 4=Professeur");
    const int choix = uin::lireEntier(" Choix (1-4) : ", 1, 4);
    return static_cast<uin::Grade>(choix - 1);
}

void afficherSignataire(const uin::Personne &p, const std::string &titre) {
    std::println("\n--- {} ---", titre);
    std::println("{}", p.nomComplet());
}
void afficherReleve(const uin::Etudiant &e, const uin::Enseignant &responsable,
                    const uin::Administratif &agent) {
    std::println("\n{:=<64}", "");
    std::println("Releve - {} ({})", e.nomComplet(), e.matricule());
    std::println("{:=<64}", "");
    for (const auto &r : e.resultats()) {
        std::println("{:<32} {:>6.2f}", r.ue.intitule(), r.note.valeur());
    }
    std::println("Moyenne : {:.2f} - {}", uin::arrondir(e.moyenne()),
                 uin::libelle(e.mention()));
    afficherSignataire(responsable, "Visa du responsable");
    afficherSignataire(agent, "Visa de l'agent de scolarite");
}

void afficherClassement(const uin::Promotion &promotion,
                        const uin::Enseignant &responsable) {
    std::println("\n{:=<64}", "");
    std::println("Classement - {} ({} etudiant(s))", promotion.nom(),
                 promotion.effectif());
    std::println("{:=<64}", "");
    for (const auto &ligne : promotion.classement()) {
        std::println("Responsable : {}", responsable.nomComplet());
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
        std::println("\nResponsable pedagogique");
        const uin::EtatCivil ec1 = saisirEtatCivil();
        const uin::Grade grade = saisirGrade();
        const std::string spec = uin::lireTexteNonVide(" Specialite : ");
        const uin::Enseignant responsable{ec1, grade, spec};

        std::println("\nAgent de scolarite");
        const uin::EtatCivil ec2 = saisirEtatCivil();
        const std::string fonction = uin::lireTexteNonVide(" Fonction : ");
        const uin::Administratif agent{ec2, fonction, "Scolarite"};

        for (const uin::Etudiant &e : promotion.etudiants()) {
            afficherReleve(e, responsable, agent);
        }
        afficherClassement(promotion, responsable);
    } catch (const std::exception &e) {
        std::println(std::cerr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
