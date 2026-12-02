#include "uincampus/carte_campus.hpp"
#include <stdexcept>
namespace uin {
CarteCampus::CarteCampus(std::string numero, std::string matricule, double soldeInitial)
    : numero_(std::move(numero)), matricule_(std::move(matricule)), solde_(soldeInitial), bloquee_(false) {
    if (numero_.empty() || matricule_.empty()) throw std::invalid_argument("Carte: champ vide");
    if (solde_ < 0.0) throw std::invalid_argument("Carte: solde >= 0");
}
const std::string& CarteCampus::numero() const { return numero_; }
const std::string& CarteCampus::matricule() const { return matricule_; }
double CarteCampus::solde() const { return solde_; }
bool CarteCampus::estBloquee() const { return bloquee_; }
const std::vector<std::string>& CarteCampus::historique() const { return historique_; }
bool CarteCampus::recharger(double montant) {
    if (bloquee_ || montant <= 0.0) return false;
    solde_ += montant;
    historique_.push_back("Recharge +" + std::to_string((long long)montant) + " FCFA");
    return true;
}
bool CarteCampus::payer(double montant, const std::string& libelle) {
    if (bloquee_ || montant <= 0.0 || montant > solde_) return false;
    solde_ -= montant;
    historique_.push_back("Paiement -" + std::to_string((long long)montant) + " FCFA (" + libelle + ")");
    return true;
}
void CarteCampus::bloquer() { bloquee_ = true; }
void CarteCampus::debloquer() { bloquee_ = false; }
}
