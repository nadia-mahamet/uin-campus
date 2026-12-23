#pragma once
#include "uincampus/note.hpp"
#include <expected>
#include <optional>
#include <string>
#include <string_view>

namespace uin {

/// Lit une ligne de texte. @throws SaisieInterrompue en fin d'entree
std::string lireTexte(std::string_view invite);
/// Lit une ligne non vide. @throws SaisieInterrompue en fin d'entree
std::string lireTexteNonVide(std::string_view invite);
/// Lit un entier dans [min, max], en redemandant si necessaire. @throws
/// SaisieInterrompue
int lireEntier(std::string_view invite, int min, int max);
/// Lit une note valide (virgule acceptee), en redemandant si necessaire.
/// @throws SaisieInterrompue
Note lireNote(std::string_view invite);

/// Conversion d'un texte en entier : la valeur, ou rien.
[[nodiscard]] std::optional<int> versEntier(std::string_view texte);
/// Conversion d'un texte en reel : la valeur, ou un message d'erreur.
[[nodiscard]] std::expected<double, std::string>
versReel(std::string_view texte);

} // namespace uin
