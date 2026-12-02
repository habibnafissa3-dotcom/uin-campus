#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include <stdexcept>
namespace uin {
Note::Note(double valeur, double coefficient) : valeur_(valeur), coefficient_(coefficient) {
    if (valeur < noteMin || valeur > noteMax) throw std::out_of_range("Note hors [0,20]");
    if (coefficient <= 0.0) throw std::invalid_argument("Coefficient > 0");
}
Note Note::depuisBareme(double sur20, double sur, double coefficient) {
    if (sur <= 0.0) throw std::invalid_argument("Bareme > 0");
    return Note(sur20 / sur * 20.0, coefficient);
}
double Note::valeur() const { return valeur_; }
double Note::coefficient() const { return coefficient_; }
bool Note::estValidee() const { return valeur_ >= seuilValidation; }
bool Note::estValidee(double seuil) const { return valeur_ >= seuil; }
}
