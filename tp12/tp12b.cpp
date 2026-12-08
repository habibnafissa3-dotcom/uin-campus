#include <iostream>
#include <string>
#include <optional>
using namespace std;

class Personne {
public:
    Personne(string nom) : nom_(nom) {}
    string getNom() { return nom_; }
private:
    string nom_;
};

struct Contrat {
    int indemnite;
    string ue;
};

class Etudiant : public Personne {
public:
    Etudiant(string nom, string matricule)
        : Personne(nom), matricule_(matricule) {}

    void signerContrat(int indemnite, string ue) {
        contrat_ = Contrat{indemnite, ue};
    }
    void terminerContrat() {
        contrat_.reset();
    }
    bool estMoniteur() {
        return contrat_.has_value();
    }
    void afficher() {
        cout << getNom() << " " << matricule_;
        if (estMoniteur()) {
            cout << " encadre " << contrat_->ue
                 << " pour " << contrat_->indemnite << " F";
        }
        cout << endl;
    }
private:
    string matricule_;
    optional<Contrat> contrat_;
};

int main() {
    Etudiant e("Garba", "UIN-2026-042");
    e.afficher();
    e.signerContrat(45000, "INF201");
    e.afficher();
    e.terminerContrat();
    e.afficher();
    return 0;
}
