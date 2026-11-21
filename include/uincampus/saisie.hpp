#pragma once

#include <string>
#include <vector>

namespace uin {

struct Etudiant {
    std::string nom;
    std::vector<double> notes;
};

double saisirNote(const std::string& libelle);
Etudiant saisirEtudiant();
bool saisirOuiNon(const std::string& question);
int saisirEntierPositif(const std::string& libelle);

} // namespace uin
