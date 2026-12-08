#include <algorithm>
#include <exception>
#include <format>
#include <memory>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

// ---------- Base NVI ----------
class Notificateur {
public:
    virtual ~Notificateur() = default;

    // Publique NON virtuelle : c'est elle qui garantit le contrat
    // @throws invalid_argument si message vide ou destinataire invalide
    void envoyer(std::string_view destinataire, std::string_view message) {
        if (message.empty()) {
            throw std::invalid_argument("Message vide");
        }
        if (!destinataireValide(destinataire)) {
            throw std::invalid_argument(std::format("Destinataire invalide pour {} : {}", canal(), destinataire));
        }
        transmettre(destinataire, message);
        ++nombreEnvois_; // compté seulement si transmission réussie
    }

    [[nodiscard]] int nombreEnvois() const { return nombreEnvois_; }
    [[nodiscard]] virtual std::string_view canal() const = 0;

protected:
    Notificateur() = default;
    Notificateur(const Notificateur&) = default;
    Notificateur& operator=(const Notificateur&) = default;
    Notificateur(Notificateur&&) noexcept = default;
    Notificateur& operator=(Notificateur&&) noexcept = default;

private:
    [[nodiscard]] virtual bool destinataireValide(std::string_view destinataire) const = 0;
    virtual void transmettre(std::string_view destinataire, std::string_view message) = 0;
    int nombreEnvois_{0};
};

// ---------- Capacité facultative ----------
class AvecAccuseReception {
public:
    virtual ~AvecAccuseReception() = default;
    [[nodiscard]] virtual bool accuseRecu(std::string_view destinataire) const = 0;

protected:
    AvecAccuseReception() = default;
    AvecAccuseReception(const AvecAccuseReception&) = default;
    AvecAccuseReception& operator=(const AvecAccuseReception&) = default;
};

// ---------- SMS ----------
class NotificateurSMS final : public Notificateur {
public:
    [[nodiscard]] std::string_view canal() const override { return "SMS"; }

private:
    static constexpr std::size_t longueurMax = 160;
    [[nodiscard]] bool destinataireValide(std::string_view numero) const override {
        constexpr std::string_view indicatif = "+227";
        return numero.size() == indicatif.size() + 8 && numero.starts_with(indicatif) &&
               std::ranges::all_of(numero.substr(indicatif.size()),
                                   [](char c) { return c >= '0' && c <= '9'; });
    }
    void transmettre(std::string_view numero, std::string_view message) override {
        std::println("[SMS → {}] {}", numero, message.substr(0, longueurMax));
    }
};

// ---------- Courriel ----------
class NotificateurCourriel final : public Notificateur, public AvecAccuseReception {
public:
    [[nodiscard]] std::string_view canal() const override { return "Courriel"; }
    [[nodiscard]] bool accuseRecu(std::string_view adresse) const override {
        return adresse == dernierDestinataire_; // simulation
    }

private:
    [[nodiscard]] bool destinataireValide(std::string_view adresse) const override {
        const auto arobase = adresse.find('@');
        return arobase != std::string_view::npos && arobase > 0 &&
               adresse.find('.', arobase) != std::string_view::npos;
    }
    void transmettre(std::string_view adresse, std::string_view message) override {
        std::println("[Courriel → {}] {}", adresse, message);
        dernierDestinataire_ = adresse;
    }
    std::string dernierDestinataire_;
};

// ---------- main ----------
int main() {
    std::vector<std::unique_ptr<Notificateur>> canaux;
    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());

    const auto message = "UIN : les résultats du semestre 1 sont disponibles sur votre espace.";
    const auto tenter = [&](Notificateur& n, std::string_view destinataire) {
        try {
            n.envoyer(destinataire, message);
        } catch (const std::exception& e) {
            std::println(stderr, "Échec : {}", e.what());
        }
    };

    tenter(*canaux[0], "+22790123456");
    tenter(*canaux[0], "90123456"); // indicatif manquant -> échec
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne");
    tenter(*canaux[1], "adresse-invalide"); // -> échec

    std::println("\nStatistiques :");
    for (const auto& n : canaux) {
        std::println(" {:<9} {} envoi(s)", n->canal(), n->nombreEnvois());
    }

    std::println("\nAccusés de réception :");
    for (const auto& n : canaux) {
        if (const auto* suivi = dynamic_cast<const AvecAccuseReception*>(n.get())) {
            std::println(" {} : reçu = {}", n->canal(), suivi->accuseRecu("a.moussa@etudiant.uin.ne"));
        } else {
            std::println(" {} : non pris en charge", n->canal());
        }
    }
}
