#include "uincampus/uincampus.hpp"
#include <algorithm>
#include <cstdlib>
#include <format>
#include <iostream>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

void afficherAide() {
    std::cout << "Usage : uin-campus [--version] [--aide]\n";
    std::cout << "  --version : affiche la version et les informations de "
                 "construction\n";
    std::cout << "  --aide : affiche cette aide\n";
}

[[nodiscard]] Suite traiterOptions(std::span<char *> arguments) {
    if (arguments.size() <= 1) {
        return Suite::Continuer;
    }
    for (const std::string_view option : arguments.subspan(1)) {
        if (option == "--version") {
            std::cout << std::format("{}\n", uin::informationsConstruction());
            return Suite::Terminer;
        }
        if (option == "--aide") {
            afficherAide();
            return Suite::Terminer;
        }
        std::cerr << std::format("Option inconnue : {}\n", option);
        afficherAide();
        return Suite::Erreur;
    }
    return Suite::Continuer;
}

std::string demanderNom() {
    std::cout << "Nom de l'étudiant : ";
    std::string nom;
    std::getline(std::cin, nom);
    return nom;
}

std::vector<double> demanderNotes() {
    std::cout << "Notes séparées par des espaces (Entrée pour finir) : ";
    std::string ligne;
    std::getline(std::cin, ligne);
    std::istringstream flux{ligne};
    std::vector<double> notes;
    double note = 0.0;
    while (flux >> note) {
        notes.push_back(note);
    }
    return notes;
}

double calculerMediane(std::vector<double> notes) {
    if (notes.empty()) {
        return 0.0;
    }
    std::sort(notes.begin(), notes.end());
    const std::size_t n = notes.size();
    if (n % 2 == 1) {
        return notes[n / 2];
    }
    return (notes[n / 2 - 1] + notes[n / 2]) / 2.0;
}

std::string texteMention(double moyenne) {
    if (moyenne < 10.0)
        return "Ajourné";
    if (moyenne < 12.0)
        return "Passable";
    if (moyenne < 14.0)
        return "Assez Bien";
    if (moyenne < 16.0)
        return "Bien";
    return "Très Bien";
}

void afficherLigne(const std::string &nom, const std::vector<double> &notes,
                   double moyenne, double mediane, const std::string &mention) {
    std::cout << std::format("Étudiant : {}\n", nom);
    std::cout << "Notes : ";
    for (const double note : notes) {
        std::cout << std::format("{:.2f} ", note);
    }
    std::cout << std::format("\nMoyenne : {:.2f}\n", moyenne);
    std::cout << std::format("Médiane : {:.2f}\n", mediane);
    std::cout << std::format("Mention : {}\n", mention);
}

} // namespace

int main(int argc, char *argv[]) {
    const Suite suite =
        traiterOptions(std::span<char *>{argv, static_cast<std::size_t>(argc)});
    if (suite == Suite::Terminer) {
        return EXIT_SUCCESS;
    }
    if (suite == Suite::Erreur) {
        return EXIT_FAILURE;
    }

    std::cout << "UIN-Campus - Relevé de notes\n";
    const std::string nom = demanderNom();
    const std::vector<double> notes = demanderNotes();

    const double moyenne = uin::moyenne(notes);
    const double mediane = calculerMediane(notes);
    const std::string mention = texteMention(moyenne);

    afficherLigne(nom, notes, moyenne, mediane, mention);
    return EXIT_SUCCESS;
}
