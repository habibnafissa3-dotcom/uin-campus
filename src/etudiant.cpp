#include "uincampus/etudiant.hpp"
#include <utility>

namespace uin {
Etudiant::Etudiant(Identite identite) : identite_(std::move(identite)) {}
const std::string& Etudiant::matricule() const { return identite_.matricule; }
const std::string& Etudiant::nom() const { return identite_.nom; }
const std::string& Etudiant::prenom() const { return identite_.prenom; }
void Etudiant::ajouterResultat(UE ue, Note note) {
  resultats_.emplace_back(std::move(ue), note);
}
const std::vector<std::pair<UE, Note>>& Etudiant::resultats() const { return resultats_; }
double Etudiant::moyennePonderee() const {
  double somme = 0.0;
  double total = 0.0;
  for (const auto& [ue, note] : resultats_) {
    somme += note.valeur() * ue.credits();
    total += ue.credits();
  }
  return total == 0.0 ? 0.0 : somme / total;
}
int Etudiant::creditsValides() const {
  int total = 0;
  for (const auto& [ue, note] : resultats_) {
    if (note.estValidee()) total += ue.credits();
  }
  return total;
}
Mention Etudiant::mention() const { return mentionPour(moyennePonderee()); }
}  // namespace uin
