#include <iostream>
#include "uincampus/etudiant.hpp"
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

int main() {
  uin::Etudiant e{{.matricule = "UIN001", .nom = "Diallo", .prenom = "Amina"}};
  e.ajouterResultat(uin::UE{"INF101", "Algorithmique", 6, 2.0},
                    uin::Note::depuisBareme(15.0, 20.0));
  e.ajouterResultat(uin::UE{"MAT101", "Mathematiques", 4, 1.0},
                    uin::Note::depuisBareme(32.0, 40.0));
  std::cout << e.prenom() << " " << e.nom() << " (" << e.matricule() << ")\n";
  std::cout << "Moyenne: " << e.moyennePonderee() << "/20\n";
  std::cout << "Credits valides: " << e.creditsValides() << "\n";
  std::cout << "Mention: " << uin::libelleMention(e.mention()) << "\n";
  return 0;
}
