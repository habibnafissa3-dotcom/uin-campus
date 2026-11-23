#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/version.hpp"
#include <cstdlib>
#include <format>
#include <print>
#include <span>
#include <string_view>
#include <vector>

namespace {
enum class Suite { Continuer, Terminer, Erreur };
void afficherAide() {
    std::println("Usage : uin-campus [--version] [--aide]");
    std::println("  --version   affiche la version");
    std::println("  --aide      affiche cette aide");
}
[[nodiscard]] Suite traiterOptions(std::span<char*> arguments) {
    if (arguments.size() <= 1) return Suite::Continuer;
    for (std::string_view option : arguments.subspan(1)) {
        if (option == "--version") { std::println("uin-campus {}", uin::version()); return Suite::Terminer; }
        if (option == "--aide") { afficherAide(); return Suite::Terminer; }
        std::println(stderr, "Option inconnue : {}", option);
        afficherAide();
        return Suite::Erreur;
    }
    return Suite::Continuer;
}
void afficherLigne(std::string_view libelle, std::string_view valeur) {
    std::println("{:<24}: {}", libelle, valeur);
}
}

int main(int argc, char* argv[]) {
    switch (traiterOptions(std::span(argv, static_cast<std::size_t>(argc)))) {
        case Suite::Terminer: return EXIT_SUCCESS;
        case Suite::Erreur: return EXIT_FAILURE;
        case Suite::Continuer: break;
    }
    std::println("UIN-Campus {} - Releve d'un etudiant", uin::version());
    const std::string nom{uin::lireTexte("Nom de l'etudiant : ")};
    const int nbUE{uin::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30)};
    std::vector<double> notes;
    std::vector<double> coefficients;
    notes.reserve(static_cast<std::size_t>(nbUE));
    coefficients.reserve(static_cast<std::size_t>(nbUE));
    for (int i{1}; i <= nbUE; ++i) {
        notes.push_back(uin::lireDouble(std::format("Note de l'UE {} : ", i), uin::noteMin, uin::noteMax));
        coefficients.push_back(static_cast<double>(uin::lireEntier(std::format("Coefficient de l'UE {} : ", i), 1, 10)));
    }
    const double moyenneGenerale{uin::arrondir(uin::moyennePonderee(notes, coefficients))};
    const auto [mini, maxi, moyenneSimple, ecartType]{uin::calculerStatistiques(notes)};
    const int valides{uin::compterValides(notes)};
    std::println("{:=^44}", "");
    afficherLigne("Etudiant", nom);
    afficherLigne("Moyenne ponderee", std::format("{:.2f}", moyenneGenerale));
    afficherLigne("Moyenne simple", std::format("{:.2f}", moyenneSimple));
    afficherLigne("Note min", std::format("{:.2f}", mini));
    afficherLigne("Note max", std::format("{:.2f}", maxi));
    afficherLigne("Ecart-type", std::format("{:.2f}", ecartType));
    afficherLigne("UE validees", std::format("{}/{}", valides, nbUE));
    afficherLigne("Mention", uin::libelleMention(uin::mentionPour(moyenneGenerale)));
    return EXIT_SUCCESS;
}
