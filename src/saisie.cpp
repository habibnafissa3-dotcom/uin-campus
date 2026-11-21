#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace uin {

double saisirNote(const std::string& libelle) {
    double note = 0.0;
    while (true) {
        std::cout << libelle << " (" << noteMin << "-" << noteMax << ") : ";
        if (!(std::cin >> note)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entree invalide. Veuillez saisir un nombre.\n";
            continue;
        }
        if (note < noteMin || note > noteMax) {
            std::cout << "La note doit etre entre " << noteMin << " et " << noteMax << ".\n";
            continue;
        }
        return note;
    }
}

Etudiant saisirEtudiant() {
    Etudiant etudiant;
    std::cout << "Nom de l'etudiant : ";
    std::getline(std::cin, etudiant.nom);
    if (etudiant.nom.empty()) {
        std::getline(std::cin, etudiant.nom);
    }
    const int nbNotes = saisirEntierPositif("Nombre de notes");
    if (nbNotes < 0) {
        throw std::invalid_argument("Le nombre de notes ne peut pas etre negatif.");
    }
    etudiant.notes.reserve(static_cast<std::size_t>(nbNotes));
    for (int i = 0; i < nbNotes; ++i) {
        etudiant.notes.push_back(saisirNote("Note " + std::to_string(i + 1)));
    }
    return etudiant;
}

bool saisirOuiNon(const std::string& question) {
    char reponse = '\0';
    while (true) {
        std::cout << question << " (o/n) : ";
        std::cin >> reponse;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (reponse == 'o' || reponse == 'O') return true;
        if (reponse == 'n' || reponse == 'N') return false;
        std::cout << "Reponse invalide. Veuillez saisir 'o' ou 'n'.\n";
    }
}

int saisirEntierPositif(const std::string& libelle) {
    int valeur = 0;
    while (true) {
        std::cout << libelle << " : ";
        if (!(std::cin >> valeur)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entree invalide. Veuillez saisir un nombre entier.\n";
            continue;
        }
        if (valeur < 0) {
            std::cout << "La valeur doit etre positive.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return valeur;
    }
}

} // namespace uin
