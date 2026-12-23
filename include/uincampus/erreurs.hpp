#pragma once
#include <stdexcept>
#include <string_view>

namespace uin {

// Classe de base pour toutes les erreurs du domaine UIN-Campus
class ErreurUIN : public std::runtime_error {
  public:
    explicit ErreurUIN(std::string_view message)
        : std::runtime_error(std::string(message)) {}
};

// Deux données différentes pour la même clé (ex : même matricule, 2 noms)
class ConflitDonnees : public ErreurUIN {
  public:
    explicit ConflitDonnees(std::string_view message) : ErreurUIN(message) {}
};

// Conteneur plein (ex : promotion à 200 étudiants)
class CapaciteAtteinte : public ErreurUIN {
  public:
    explicit CapaciteAtteinte(std::string_view message) : ErreurUIN(message) {}
};

// L'utilisateur a fait Ctrl+D, fin de fichier sur std::cin
class SaisieInterrompue : public ErreurUIN {
  public:
    SaisieInterrompue()
        : ErreurUIN("Saisie interrompue par l'utilisateur (Ctrl+D)") {}
};

} // namespace uin
