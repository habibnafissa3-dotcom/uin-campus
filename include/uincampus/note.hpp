#pragma once
namespace uin {
class Note {
public:
    explicit Note(double valeur, double coefficient = 1.0);
    
static Note depuisBareme(double sur20, double sur, double coefficient = 1.0);[[nodiscard]] double valeur() const;
    [[nodiscard]] double coefficient() const;
    [[nodiscard]] bool estValidee() const;
    [[nodiscard]] bool estValidee(double seuil) const;
private:
    double valeur_;
    double coefficient_;
};
}
