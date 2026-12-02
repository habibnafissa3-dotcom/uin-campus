#include "uincampus/calculs.hpp"
#include "uincampus/note.hpp"
#include <cassert>
#include <cmath>
#include <numeric>

namespace uin {
double somme(std::span<const double> valeurs) {
    return std::accumulate(valeurs.begin(), valeurs.end(), 0.0);
}
double moyenne(std::span<const double> notes) {
    assert(!notes.empty() && "moyenne : aucune note");
    return somme(notes) / static_cast<double>(notes.size());
}
double moyennePonderee(std::span<const double> notes, std::span<const double> coefficients) {
    assert(!notes.empty() && "moyenne ponderee : aucune note");
    assert(notes.size() == coefficients.size() && "tailles differentes");
    double total{0.0};
    double sommeCoeff{0.0};
    for (std::size_t i = 0; i < notes.size(); ++i) {
        total += notes[i] * coefficients[i];
        sommeCoeff += coefficients[i];
    }
    assert(sommeCoeff != 0 && "somme des coefficients = 0");
    return total / sommeCoeff;
}
Statistiques calculerStatistiques(std::span<const double> notes) {
    assert(!notes.empty());
    double mini{notes[0]}, maxi{notes[0]};
    for (double n : notes) { mini = std::min(mini, n); maxi = std::max(maxi, n); }
    double moy{moyenne(notes)};
    double var{0.0};
    for (double n : notes) var += (n - moy) * (n - moy);
    var /= static_cast<double>(notes.size());
    return {mini, maxi, moy, std::sqrt(var)};
}
int compterValides(std::span<const double> notes, double seuil) {
    int c{0};
    for (double n : notes) if (Note(n).estValidee(seuil)) ++c;
    return c;
}
double arrondir(double valeur, int decimales) {
    double p{std::pow(10.0, decimales)};
    return std::round(valeur * p) / p;
}
}
