#include "uincampus/calculs.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace uin {

double somme(const std::vector<double>& valeurs) {
    return std::accumulate(valeurs.begin(), valeurs.end(), 0.0);
}

double moyenne(const std::vector<double>& notes) {
    if (notes.empty()) {
        throw std::invalid_argument("Impossible de calculer la moyenne d'une liste vide.");
    }
    return somme(notes) / static_cast<double>(notes.size());
}

double moyenne(const std::vector<double>& notes,
               const std::vector<double>& coefficients) {
    if (notes.empty()) {
        throw std::invalid_argument("Impossible de calculer la moyenne d'une liste vide.");
    }
    if (notes.size() != coefficients.size()) {
        throw std::invalid_argument("Le nombre de notes et de coefficients doit etre identique.");
    }
    double totalPondere = 0.0;
    double totalCoefficients = 0.0;
    for (std::size_t i = 0; i < notes.size(); ++i) {
        totalPondere += notes[i] * coefficients[i];
        totalCoefficients += coefficients[i];
    }
    if (totalCoefficients == 0.0) {
        throw std::invalid_argument("La somme des coefficients ne peut pas etre nulle.");
    }
    return totalPondere / totalCoefficients;
}

Statistiques calculerStatistiques(const std::vector<double>& notes) {
    if (notes.empty()) {
        throw std::invalid_argument("Impossible de calculer les statistiques d'une liste vide.");
    }
    const double moy = moyenne(notes);
    const auto [minIt, maxIt] = std::minmax_element(notes.begin(), notes.end());
    double variance = 0.0;
    for (const double note : notes) {
        const double ecart = note - moy;
        variance += ecart * ecart;
    }
    return Statistiques{*minIt, *maxIt, moy, std::sqrt(variance / static_cast<double>(notes.size()))};
}

int compterValidees(const std::vector<double>& notes, double seuil) {
    return static_cast<int>(std::count_if(notes.begin(), notes.end(),
        [seuil](double note) { return note >= seuil; }));
}

double arrondir(double valeur, int decimales) {
    const double facteur = std::pow(10.0, decimales);
    return std::round(valeur * facteur) / facteur;
}

} // namespace uin
