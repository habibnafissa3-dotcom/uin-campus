#pragma once
#include "uincampus/note.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/regles.hpp"
#include <string>
#include <utility>
#include <vector>

namespace uin {
struct Identite {
  std::string matricule;
  std::string nom;
  std::string prenom;
};

class Etudiant {
 public:
  Etudiant(Identite identite);
  [[nodiscard]] const std::string& matricule() const;
  [[nodiscard]] const std::string& nom() const;
  [[nodiscard]] const std::string& prenom() const;
  void ajouterResultat(UE ue, Note note);
  [[nodiscard]] const std::vector<std::pair<UE, Note>>& resultats() const;
  [[nodiscard]] double moyennePonderee() const;
  [[nodiscard]] int creditsValides() const;
  [[nodiscard]] Mention mention() const;

 private:
  Identite identite_;
  std::vector<std::pair<UE, Note>> resultats_;
};
}  // namespace uin
