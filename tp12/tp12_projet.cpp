#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ---------- Personne (base) ----------
struct EtatCivil {
    string nom;
    string prenom;
};

class Personne {
public:
    Personne(EtatCivil e) : etat_(e) {}
    string nom() const { return etat_.nom; }
    string prenom() const { return etat_.prenom; }
    string nomComplet() const { return prenom() + " " + nom(); }
private:
    EtatCivil etat_;
};

// ---------- Etudiant ----------
class Etudiant : public Personne {
public:
    Etudiant(string nom, string prenom, string matricule)
        : Personne({nom, prenom}), matricule_(matricule) {}
    string matricule() const { return matricule_; }
private:
    string matricule_;
};

// ---------- Enseignant ----------
enum class Grade { Assistant, MaitreAssistant, MaitreConferences, Professeur };

string libelle(Grade g) {
    if (g == Grade::Assistant) return "Assistant";
    if (g == Grade::MaitreAssistant) return "Maitre-assistant";
    if (g == Grade::MaitreConferences) return "Maitre de conferences";
    return "Professeur titulaire";
}

string titre(Grade g) {
    if (g == Grade::MaitreAssistant) return "Dr";
    if (g == Grade::MaitreConferences) return "Dr";
    if (g == Grade::Professeur) return "Pr";
    return "";
}

class Enseignant : public Personne {
public:
    Enseignant(string nom, string prenom, Grade grade, string specialite)
        : Personne({nom, prenom}), grade_(grade), specialite_(specialite) {}
    Grade grade() const { return grade_; }
    string nomComplet() const {
        string t = titre(grade_);
        if (t.empty()) return Personne::nomComplet();
        return t + " " + Personne::nomComplet();
    }
private:
    Grade grade_;
    string specialite_;
};

// ---------- Administratif ----------
class Administratif : public Personne {
public:
    Administratif(string nom, string prenom, string service, string fonction)
        : Personne({nom, prenom}), service_(service), fonction_(fonction) {}
private:
    string service_;
    string fonction_;
};

// ---------- Affichage ----------
void afficherSignataire(string role, const Personne& p) {
    cout << role << " " << p.nomComplet() << endl;
}

int main() {
    Etudiant e("Garba", "Ibrahim", "UIN-2026-042");
    Enseignant resp("Garba", "Ibrahim", Grade::MaitreAssistant, "POO");
    Administratif agent("Souley", "Aicha", "Scolarite", "Secretaire");

    cout << "Responsable : " << resp.nomComplet()
         << " (" << libelle(resp.grade()) << ")" << endl;
    cout << "Etudiant : " << e.nomComplet() << " " << e.matricule() << endl;
    cout << "---" << endl;
    afficherSignataire("Visa du responsable :", resp);
    afficherSignataire("Etabli par :", agent);
    return 0;
}
