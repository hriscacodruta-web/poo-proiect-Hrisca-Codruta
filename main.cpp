#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;
class Produs {
protected:
    int id;
    string nume;
    int pret;
    int stoc;

private:
    static int totalObiecte;

public:
    
    Produs() {
        id = 0;
        nume = "Necunoscut";
        pret = 1;
        stoc = 0;
        totalObiecte++;
    }

 
    Produs(int id, string nume, int pret, int stoc) {
        this->id = (id > 0) ? id : 1;
        this->nume = nume;
        this->pret = (pret > 0) ? pret : 1;
        this->stoc = (stoc >= 0) ? stoc : 0;
        totalObiecte++;
    }

    Produs(const Produs& sursa) {
        id = sursa.id;
        nume = sursa.nume + " (copie)";
        pret = sursa.pret;
        stoc = sursa.stoc;
        totalObiecte++;
    }

   
    virtual ~Produs() {
        cout << "S-a sters produsul: " << nume << " (ID " << id << ")" << endl;
    }

 
    static int getTotalObiecte() {
        return totalObiecte;
    }

   
    int getId() const { return id; }
    string getNume() const { return nume; }
    int getPret() const { return pret; }
    int getStoc() const { return stoc; }


    void setPret(int p) {
        if (p > 0) {
            pret = p;
        } else {
            cout << "Pret invalid! Trebuie sa fie > 0." << endl;
        }
    }

    void setStoc(int s) {
        if (s >= 0) {
            stoc = s;
        } else {
            cout << "Stoc invalid! Nu poate fi negativ." << endl;
        }
    }

    
    virtual int calculeazaPretFinal() const {
        return pret;
    }

    int calculeazaPretFinal(int reducereLei) const {
        int pf = calculeazaPretFinal() - reducereLei;
        return (pf > 0) ? pf : 1;
    }

    
    virtual void afiseaza() const {
        cout << "ID: " << id << " | " << nume
             << " | Pret final: " << calculeazaPretFinal() << " lei"
             << " | Stoc: " << stoc << endl;
    }

    virtual string tipProdus() const {
        return "PRODUS";
    }
};
