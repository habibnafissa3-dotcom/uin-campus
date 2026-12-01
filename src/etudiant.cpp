#include "uincampus/etudiant.hpp"
#include "uincampus/calculs.hpp"
#include <stdexcept>
namespace uin {
Etudiant::Etudiant(std::string matricule, std::string nom, std::string prenom)
    : matricule_(std::move(matricule)), nom_(std::move(nom)), prenom_(std::move(prenom)) {
    if (matricule_.empty() || nom_.empty() || prenom_.empty()) throw std::invalid_argument("Etudiant: champ vide");
}
const std::string& Etudiant::matricule() const { return matricule_; }
const std::string& Etudiant::nom() const { return nom_; }
const std::string& Etudiant::prenom() const { return prenom_; }
void Etudiant::ajouterResultat(UE ue, Note note) {
    for (auto& r : resultats_) {
        if (r.first.code() == ue.code()) {
            r.second = note;
            return;
        }
    }
    resultats_.emplace_back(std::move(ue), note);
}
const std::vector<std::pair<UE, Note>>& Etudiant::resultats() const { return resultats_; }
double Etudiant::moyennePonderee() const {
    if (resultats_.empty()) return 0.0;
    double num = 0.0, den = 0.0;
    for (auto& [ue, note] : resultats_) { num += note.valeur() * ue.coefficient(); den += ue.coefficient(); }
    return den == 0.0 ? 0.0 : num / den;
}
int Etudiant::creditsValides() const {
    int total = 0;
    for (auto& [ue, note] : resultats_) if (note.estValidee()) total += ue.credits();
    return total;
}
Mention Etudiant::mention() const { return mentionPour(moyennePonderee()); }
}
