#include "uincampus/ue.hpp"
#include <stdexcept>
namespace uin {
UE::UE(std::string code, std::string intitule, int credits)
    : UE(std::move(code), std::move(intitule), credits, credits) {}
UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_(std::move(code)), intitule_(std::move(intitule)), credits_(credits), coefficient_(coefficient) {
    if (code_.empty() || intitule_.empty()) throw std::invalid_argument("UE: code/intitule vide");
    if (credits_ < 0) throw std::invalid_argument("UE: credits >= 0");
    if (coefficient_ <= 0.0) throw std::invalid_argument("UE: coefficient > 0");
}
const std::string& UE::code() const { return code_; }
const std::string& UE::intitule() const { return intitule_; }
int UE::credits() const { return credits_; }
double UE::coefficient() const { return coefficient_; }
}
