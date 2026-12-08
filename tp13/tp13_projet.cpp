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

// ================= Personne abstraite =================
struct EtatCivil { std::string nom; std::string prenom; };

class Personne {
public:
    virtual ~Personne() = default; // public et virtuel
    [[nodiscard]] const std::string& nom() const { return etatCivil_.nom; }
    [[nodiscard]] const std::string& prenom() const { return etatCivil_.prenom; }
    // Virtuelle : les dérivées peuvent ajouter un titre
    [[nodiscard]] virtual std::string nomComplet() const {
        return std::format("{} {}", prenom(), nom());
    }
    [[nodiscard]] virtual std::string_view statut() const = 0; // -> abstraite
protected:
    explicit Personne(EtatCivil e) : etatCivil_{std::move(e)} {
        if (etatCivil_.nom.empty() || etatCivil_.prenom.empty())
            throw std::invalid_argument("Nom / prénom obligatoire");
    }
    Personne(const Personne&) = default;
    Personne& operator=(const Personne&) = default;
    Personne(Personne&&) noexcept = default;
    Personne& operator=(Personne&&) noexcept = default;
private:
    EtatCivil etatCivil_;
};

class Etudiant : public Personne {
public:
    Etudiant(EtatCivil e, std::string matricule)
        : Personne{std::move(e)}, matricule_{std::move(matricule)} {}
    [[nodiscard]] std::string_view statut() const override { return "Étudiant"; }
    [[nodiscard]] const std::string& matricule() const { return matricule_; }
private:
    std::string matricule_;
};

class Enseignant : public Personne {
public:
    Enseignant(EtatCivil e, std::string specialite)
        : Personne{std::move(e)}, specialite_{std::move(specialite)} {}
    // Vraie redéfinition, vérifiée par override : le titre est de retour
    [[nodiscard]] std::string nomComplet() const override {
        return std::format("Dr {}", Personne::nomComplet());
    }
    [[nodiscard]] std::string_view statut() const override { return "Enseignant"; }
private:
    std::string specialite_;
};

class Administratif final : public Personne {
public:
    Administratif(EtatCivil e, std::string service, std::string fonction)
        : Personne{std::move(e)}, service_{std::move(service)}, fonction_{std::move(fonction)} {}
    [[nodiscard]] std::string_view statut() const override { return "Personnel administratif"; }
private:
    std::string service_, fonction_;
};

void afficherSignataire(std::string_view role, const Personne& p) {
    // Liaison dynamique : nomComplet() + statut() du vrai type
    std::println("{:<26}{} ({})", role, p.nomComplet(), p.statut());
}

void afficherAnnuaire(std::span<const Personne* const> personnes) {
    std::println("\n{:=<64}", "");
    std::println("Annuaire ({} personnes)", personnes.size());
    std::println("{:=<64}", "");
    for (const Personne* p : personnes) {
        std::println("{:<26}{}", p->statut(), p->nomComplet()); // 1 seule boucle
    }
}

// ================= ModeEvaluation NVI =================
struct Note {
    double v{0};
    explicit Note(double x) : v{x} {
        if (x < 0.0 || x > 20.0) throw std::invalid_argument("Note hors [0 ; 20]");
    }
    [[nodiscard]] double valeur() const { return v; }
};

class ModeEvaluation {
public:
    virtual ~ModeEvaluation() = default;
    [[nodiscard]] Note noteFinale(std::span<const Note> epreuves) const {
        if (epreuves.size() != nombreEpreuves())
            throw std::invalid_argument(std::format("{} : {} note(s) attendue(s), {} reçue(s)",
                description(), nombreEpreuves(), epreuves.size()));
        return Note{calculer(epreuves)};
    }
    [[nodiscard]] std::string libelleEpreuve(std::size_t i) const {
        if (i >= nombreEpreuves()) throw std::invalid_argument("Indice invalide");
        return libelle(i);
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
    [[nodiscard]] virtual double calculer(std::span<const Note> e) const = 0;
    [[nodiscard]] virtual std::string libelle(std::size_t i) const = 0;
};

class ExamenSeul final : public ModeEvaluation {
public:
    [[nodiscard]] std::size_t nombreEpreuves() const override { return 1; }
    [[nodiscard]] std::string description() const override { return "Examen final"; }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<ExamenSeul>(*this);
    }
private:
    [[nodiscard]] double calculer(std::span<const Note> e) const override { return e[0].valeur(); }
    [[nodiscard]] std::string libelle(std::size_t) const override { return "Examen"; }
};

class ControleContinuEtExamen final : public ModeEvaluation {
public:
    explicit ControleContinuEtExamen(double poids = 0.4) : poids_{poids} {
        if (!(poids_ > 0.0 && poids_ < 1.0)) throw std::invalid_argument("Poids CC invalide");
    }
    [[nodiscard]] std::size_t nombreEpreuves() const override { return 2; }
    [[nodiscard]] std::string description() const override {
        return std::format("Contrôle continu {:.0f} % + examen {:.0f} %", 100.0 * poids_, 100.0 * (1.0 - poids_));
    }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<ControleContinuEtExamen>(*this);
    }
private:
    [[nodiscard]] double calculer(std::span<const Note> e) const override {
        return poids_ * e[0].valeur() + (1.0 - poids_) * e[1].valeur();
    }
    [[nodiscard]] std::string libelle(std::size_t i) const override {
        return std::string{libelles_[i]};
    }
    static constexpr std::array<std::string_view, 2> libelles_{"Contrôle continu", "Examen"};
    double poids_;
};

class MoyenneDesDevoirs final : public ModeEvaluation {
public:
    explicit MoyenneDesDevoirs(int nb) : nb_{nb < 2 ? 0 : static_cast<std::size_t>(nb)} {
        if (nb_ < 2) throw std::invalid_argument("Nombre de devoirs invalide");
    }
    [[nodiscard]] std::size_t nombreEpreuves() const override { return nb_; }
    [[nodiscard]] std::string description() const override {
        return std::format("Moyenne de {} devoirs", nb_);
    }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<MoyenneDesDevoirs>(*this);
    }
private:
    [[nodiscard]] double calculer(std::span<const Note> e) const override {
        double s{0}; for (const Note& n : e) s += n.valeur();
        return s / static_cast<double>(e.size());
    }
    [[nodiscard]] std::string libelle(std::size_t i) const override {
        return std::format("Devoir {}", i + 1);
    }
    std::size_t nb_;
};

// ================= main =================
int main() {
    // Personne est abstraite : cette ligne ne compile PAS (à tester en décommentant)
    // Personne p{{"Garba", "Ibrahim"}};

    Enseignant responsable{{"Garba", "Ibrahim"}, "Informatique"};
    Administratif agent{{"Souley", "Aïcha"}, "Scolarité", "Agent"};
    Etudiant e1{{"Moussa", "Aïssata"}, "UIN-2026-001"};
    Etudiant e2{{"Hama", "Abdou"}, "UIN-2026-002"};
    Etudiant e3{{"Issoufou", "Mariama"}, "UIN-2026-003"};

    // Visas : le titre Dr est de retour grâce à nomComplet() virtuelle
    afficherSignataire("Visa du responsable :", responsable);
    afficherSignataire("Établi par :", agent);

    // Annuaire : 1 seule boucle, liaison dynamique
    std::vector<const Personne*> annuaire{&responsable, &agent, &e1, &e2, &e3};
    afficherAnnuaire(annuaire);

    // Modes d'évaluation : cas du PDF
    ControleContinuEtExamen cc{0.4};
    std::vector<Note> notesCC{Note{10}, Note{15}};
    std::println("\n{} : {:.2f} (attendu 13,00)", cc.description(), cc.noteFinale(notesCC).valeur());

    MoyenneDesDevoirs moy{3};
    std::vector<Note> notesMoy{Note{12}, Note{14}, Note{16}};
    std::println("{} : {:.2f} (attendu 14,00)", moy.description(), moy.noteFinale(notesMoy).valeur());

    // Polymorphisme : vector<unique_ptr<ModeEvaluation>> + cloner()
    std::vector<std::unique_ptr<ModeEvaluation>> modes;
    modes.push_back(std::make_unique<ControleContinuEtExamen>(0.4));
    modes.push_back(std::make_unique<MoyenneDesDevoirs>(3));
    modes.push_back(std::make_unique<ExamenSeul>());
    std::println("\nModes (polymorphisme) :");
    for (const auto& m : modes)
        std::println(" - {} (clone : {})", m->description(), m->cloner()->description());
}
