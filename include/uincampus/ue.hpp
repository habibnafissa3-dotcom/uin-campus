#pragma once
#include <string>
namespace uin {
class UE {
public:
UE(std::string code, std::string intitule, int credits);
UE(std::string code, std::string intitule, int credits, double coefficient);    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& intitule() const;
    [[nodiscard]] int credits() const;
    [[nodiscard]] double coefficient() const;
private:
    std::string code_;
    std::string intitule_;
    int credits_;
    double coefficient_;
};
}
