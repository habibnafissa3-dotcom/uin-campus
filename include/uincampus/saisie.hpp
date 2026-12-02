#pragma once
#include <string>
namespace uin {
std::string lireTexte(std::string_view invite);
int lireEntier(std::string_view invite, int min, int max);
double lireDouble(std::string_view invite, double min, double max);
    std::string lireTexteNonVide(const std::string& invite);
}
