#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/version.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void afficherResultatsEtudiant(const uin::Etudiant& etudiant) {
    if (etudiant.notes.empty()) {
        std::cout << "\nAucune note saisie pour " << etudiant.nom << ".\n";
        return;
    }
    const uin::Statistiques stats = uin::calculerStatistiques(etudiant.notes);
    const int nbValidees = uin::compterValidees(etudiant.notes);
    std::cout << "\n--- Resultats pour " << etudiant.nom << " ---\n";
    std::cout << "Moyenne : " << uin::arrondir(stats.moyenne) << "\n";
    std::cout << "Minimum : " << uin::arrondir(stats.minimum) << "\n";
    std::cout << "Maximum : " << uin::arrondir(stats.maximum) << "\n";
    std::cout << "Ecart-type : " << uin::arrondir(stats.ecartType) << "\n";
    std::cout << "Notes validees : " << nbValidees << " / " << etudiant.notes.size() << "\n";
    std::cout << (stats.moyenne >= uin::seuilValidation ? "Statut : ADMIS" : "Statut : ECHEC") << "\n";
}

std::vector<double> saisirCoefficients(std::size_t nbNotes) {
    std::vector<double> coefficients;
    coefficients.reserve(nbNotes);
    for (std::size_t i = 0; i < nbNotes; ++i) {
        std::cout << "Coefficient pour la note " << (i + 1) << " : ";
        double coeff = 0.0;
        std::cin >> coeff;
        if (coeff < 0.0) {
            throw std::invalid_argument("Le coefficient ne peut pas etre negatif.");
        }
        coefficients.push_back(coeff);
    }
    return coefficients;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--version") {
        std::cout << "UIN-Campus version " << uin::version() << "\n";
        return 0;
    }
    try {
        std::cout << "=== UIN-Campus - Gestion des notes ===\n\n";
        std::vector<uin::Etudiant> etudiants;
        do {
            etudiants.push_back(uin::saisirEtudiant());
        } while (uin::saisirOuiNon("Ajouter un autre etudiant ?"));

        std::cout << "\n===== RESULTATS =====\n";
        for (const auto& etudiant : etudiants) {
            afficherResultatsEtudiant(etudiant);
        }

        if (uin::saisirOuiNon("\nCalculer une moyenne ponderee ?")) {
            std::cout << "\n--- Moyenne ponderee ---\n";
            const int nbNotes = uin::saisirEntierPositif("Nombre de notes");
            std::vector<double> notes;
            notes.reserve(static_cast<std::size_t>(nbNotes));
            for (int i = 0; i < nbNotes; ++i) {
                notes.push_back(uin::saisirNote("Note " + std::to_string(i + 1)));
            }
            const std::vector<double> coefficients = saisirCoefficients(notes.size());
            const double moyPonderee = uin::moyenne(notes, coefficients);
            std::cout << "Moyenne ponderee : " << uin::arrondir(moyPonderee) << "\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
