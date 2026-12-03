#include "uincampus/note.hpp"
#include <format>
#include <stdexcept>
namespace uin {
Note::Note(double valeur) : valeur_(valeur) {
    if (!estNoteValide(valeur)) {
        throw std::invalid_argument(std::format("Note invalide : {}", valeur));
    }
}
Note Note::depuisBareme(double valeur, double bareme) {
    if (!(bareme > 0.0)) {
        throw std::invalid_argument(
            std::format("Barème invalide : {}", bareme));
    }
    return Note{valeur * noteMax / bareme};
}
} // namespace uin
