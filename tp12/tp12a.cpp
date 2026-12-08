#include <iostream>
#include <string>
using namespace std;

class Personne {
public:
    Personne(string nom) : nom_(nom) {}
    string getNom() { return nom_; }
private:
    string nom_;
};

class Etudiant : public virtual Personne {
public:
    Etudiant(string nom, string matricule)
        : Personne(nom), matricule_(matricule) {}
    string getMatricule() { return matricule_; }
private:
    string matricule_;
};

class Employe : public virtual Personne {
public:
    Employe(string nom, int indemnite)
        : Personne(nom), indemnite_(indemnite) {}
    int getIndemnite() { return indemnite_; }
private:
    int indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
    Moniteur(string nom, string matricule, int indemnite, string ue)
        : Personne(nom),
          Etudiant(nom, matricule),
          Employe(nom, indemnite),
          ue_(ue) {}
    string getUe() { return ue_; }
private:
    string ue_;
};

int main() {
    Moniteur m("Garba", "UIN-2026-042", 45000, "INF201");
    cout << m.getNom() << " " << m.getMatricule() << " "
         << m.getIndemnite() << " " << m.getUe() << endl;
    return 0;
}
