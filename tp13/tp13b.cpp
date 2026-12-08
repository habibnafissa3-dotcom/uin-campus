#include <array>
#include <cstddef>
#include <format>
#include <memory>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

// ---------- Note minimale (0 à 20) ----------
struct Note {
    double valeur_{0};
    explicit Note(double v) : valeur_{v} {
        if (v < 0.0 || v > 20.0) throw std::invalid_argument("Note hors [0 ; 20]");
    }
    [[nodiscard]] double valeur() const { return valeur_; }
};

// ---------- Base NVI ----------
class ModeEvaluation {
public:
    virtual ~ModeEvaluation() = default;

    // Publique NON virtuelle : vérifie une seule fois
    [[nodiscard]] Note noteFinale(std::span<const Note> epreuves) const {
        if (epreuves.size() != nombreEpreuves()) {
            throw std::invalid_argument(std::format(
                "{} : {} note(s) attendue(s), {} reçue(s)",
                description(), nombreEpreuves(), epreuves.size()));
        }
        return Note{calculer(epreuves)}; // Note garantit [0 ; 20]
    }

    [[nodiscard]] std::string libelleEpreuve(std::size_t indice) const {
        if (indice >= nombreEpreuves()) throw std::invalid_argument("Indice invalide");
        return libelle(indice);
    }

    [[nodiscard]] virtual std::size_t nombreEpreuves() const = 0;
    [[nodiscard]] virtual std::string description() const = 0;
    [[nodiscard]] virtual std::unique_ptr<ModeEvaluation> cloner() const = 0;

protected:
    ModeEvaluation() = default;
    ModeEvaluation(const ModeEvaluation&) = default;
    ModeEvaluation& operator=(const ModeEvaluation&) = default;
    ModeEvaluation(ModeEvaluation&&) noexcept = default;
    ModeEvaluation& operator=(ModeEvaluation&&) noexcept = default;

private:
    [[nodiscard]] virtual double calculer(std::span<const Note> epreuves) const = 0;
    [[nodiscard]] virtual std::string libelle(std::size_t indice) const = 0;
};

// ---------- Examen seul ----------
class ExamenSeul final : public ModeEvaluation {
public:
    [[nodiscard]] std::size_t nombreEpreuves() const override { return 1; }
    [[nodiscard]] std::string description() const override { return "Examen final"; }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<ExamenSeul>(*this);
    }
private:
    [[nodiscard]] double calculer(std::span<const Note> epreuves) const override {
        return epreuves[0].valeur();
    }
    [[nodiscard]] std::string libelle(std::size_t) const override { return "Examen"; }
};

// ---------- CC + Examen ----------
class ControleContinuEtExamen final : public ModeEvaluation {
public:
    explicit ControleContinuEtExamen(double poidsCC = 0.4) : poidsCC_{poidsCC} {
        if (!(poidsCC_ > 0.0 && poidsCC_ < 1.0))
            throw std::invalid_argument(std::format("Poids CC invalide : {}", poidsCC_));
    }
    [[nodiscard]] std::size_t nombreEpreuves() const override { return 2; }
    [[nodiscard]] std::string description() const override {
        return std::format("Contrôle continu {:.0f} % + examen {:.0f} %",
                           100.0 * poidsCC_, 100.0 * (1.0 - poidsCC_));
    }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<ControleContinuEtExamen>(*this);
    }
private:
    [[nodiscard]] double calculer(std::span<const Note> epreuves) const override {
        return poidsCC_ * epreuves[0].valeur() + (1.0 - poidsCC_) * epreuves[1].valeur();
    }
    [[nodiscard]] std::string libelle(std::size_t indice) const override {
        return std::string{libelles_[indice]};
    }
    static constexpr std::array<std::string_view, 2> libelles_{"Contrôle continu", "Examen"};
    double poidsCC_;
};

// ---------- Moyenne des devoirs ----------
class MoyenneDesDevoirs final : public ModeEvaluation {
public:
    explicit MoyenneDesDevoirs(int nb) : nombre_{nb < 2 ? 0 : static_cast<std::size_t>(nb)} {
        if (nombre_ < 2) throw std::invalid_argument(std::format("Nombre de devoirs invalide : {}", nb));
    }
    [[nodiscard]] std::size_t nombreEpreuves() const override { return nombre_; }
    [[nodiscard]] std::string description() const override {
        return std::format("Moyenne de {} devoirs", nombre_);
    }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<MoyenneDesDevoirs>(*this);
    }
private:
    [[nodiscard]] double calculer(std::span<const Note> epreuves) const override {
        double somme{0};
        for (const Note& n : epreuves) somme += n.valeur();
        return somme / static_cast<double>(epreuves.size());
    }
    [[nodiscard]] std::string libelle(std::size_t indice) const override {
        return std::format("Devoir {}", indice + 1);
    }
    std::size_t nombre_;
};

// ---------- main ----------
int main() {
    // Cas 1 du PDF : CC 40% -> 10 et 15 = 13,00
    ControleContinuEtExamen cc{0.4};
    std::vector<Note> e1{Note{10}, Note{15}};
    std::println("{} : {:.2f} (attendu 13,00)", cc.description(), cc.noteFinale(e1).valeur());

    // Cas 2 du PDF : moyenne 12, 14, 16 = 14,00
    MoyenneDesDevoirs moy{3};
    std::vector<Note> e2{Note{12}, Note{14}, Note{16}};
    std::println("{} : {:.2f} (attendu 14,00)", moy.description(), moy.noteFinale(e2).valeur());

    // Cas 3 : examen seul
    ExamenSeul ex;
    std::vector<Note> e3{Note{17.5}};
    std::println("{} : {:.2f} (attendu 17,50)", ex.description(), ex.noteFinale(e3).valeur());

    // Cas 4 : polymorphisme + cloner via base
    std::vector<std::unique_ptr<ModeEvaluation>> modes;
    modes.push_back(std::make_unique<ControleContinuEtExamen>(0.4));
    modes.push_back(std::make_unique<MoyenneDesDevoirs>(3));
    modes.push_back(std::make_unique<ExamenSeul>());
    std::println("\nPolymorphisme :");
    for (const auto& m : modes) {
        std::println(" - {} : {} epreuve(s)", m->description(), m->nombreEpreuves());
        auto copie = m->cloner();
        std::println("   clone -> {}", copie->description());
    }

    // Cas 5 : erreur NVI -> mauvais nombre d'épreuves
    try {
        std::vector<Note> mauvais{Note{10}};
        (void)cc.noteFinale(mauvais);
    } catch (const std::exception& e) {
        std::println("\nErreur attendue : {}", e.what());
    }
}
