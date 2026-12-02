#include "uincampus/saisie.hpp"
#include <iostream>
#include <limits>
namespace uin {
std::string lireTexte(std::string_view invite) {
    std::cout << invite;
    std::string s; std::getline(std::cin, s);
    return s;
}
int lireEntier(std::string_view invite, int min, int max) {
    while (true) {
        std::cout << invite; int v;
        if (std::cin >> v && v >= min && v <= max) { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return v; }
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Valeur invalide, recommence.\n";
    }
}
double lireDouble(std::string_view invite, double min, double max) {
    while (true) {
        std::cout << invite; double v;
        if (std::cin >> v && v >= min && v <= max) { std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); return v; }
        std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Valeur invalide, recommence.\n";
    }
}
}
namespace uin {
std::string lireTexteNonVide(const std::string& invite) {
    while (true) {
        std::cout << invite;
        std::string s;
        std::getline(std::cin, s);
        if (!s.empty() && s.find_first_not_of(" \t\r\n") != std::string::npos) return s;
        std::cout << "Saisie vide, reessayez.\n";
    }
}
}
