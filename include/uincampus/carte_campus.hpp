#pragma once
#include <string>
#include <vector>
namespace uin {
class CarteCampus {
public:
    CarteCampus(std::string numero, std::string matricule, double soldeInitial = 0.0);
    [[nodiscard]] const std::string& numero() const;
    [[nodiscard]] const std::string& matricule() const;
    [[nodiscard]] double solde() const;
    [[nodiscard]] bool estBloquee() const;
    [[nodiscard]] const std::vector<std::string>& historique() const;
    bool recharger(double montant);
    bool payer(double montant, const std::string& libelle);
    void bloquer();
    void debloquer();
private:
    std::string numero_;
    std::string matricule_;
    double solde_;
    bool bloquee_;
    std::vector<std::string> historique_;
};
}
