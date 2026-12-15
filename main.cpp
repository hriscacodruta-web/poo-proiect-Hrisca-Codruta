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
class ProdusAlimentar : public Produs {
private:
    int zileValabilitate;

public:
    ProdusAlimentar() : Produs() {
        zileValabilitate = 7;
    }

    ProdusAlimentar(int id, string nume, int pret, int stoc, int zileValabilitate)
        : Produs(id, nume, pret, stoc) {
        this->zileValabilitate = (zileValabilitate > 0) ? zileValabilitate : 1;
    }

    ~ProdusAlimentar() override {
        cout << "Destructor ProdusAlimentar: " << nume << endl;
    }

    int getZileValabilitate() const { return zileValabilitate; }

    void setZileValabilitate(int z) {
        if (z > 0) {
            zileValabilitate = z;
        } else {
            cout << "Zilele de valabilitate trebuie sa fie > 0." << endl;
        }
    }

    string tipProdus() const override {
        return "ALIMENTAR";
    }

  
    int calculeazaPretFinal() const override {
        if (zileValabilitate <= 3 && pret > 2) {
            return pret - 2;
        }
        return pret;
    }

    void afiseaza() const override {
        cout << "[Alimentar] ID: " << id << " | " << nume
             << " | Pret final: " << calculeazaPretFinal() << " lei"
             << " | Stoc: " << stoc
             << " | Valabilitate: " << zileValabilitate << " zile" << endl;
    }
};
class ProdusElectronic : public Produs {
private:
    int garantieLuni;

public:
    ProdusElectronic() : Produs() {
        garantieLuni = 12;
    }

    ProdusElectronic(int id, string nume, int pret, int stoc, int garantieLuni)
        : Produs(id, nume, pret, stoc) {
        this->garantieLuni = (garantieLuni >= 0) ? garantieLuni : 0;
    }

    ~ProdusElectronic() override {
        cout << "Destructor ProdusElectronic: " << nume << endl;
    }

    int getGarantieLuni() const { return garantieLuni; }

    void setGarantieLuni(int g) {
        if (g >= 0) {
            garantieLuni = g;
        } else {
            cout << "Garantia nu poate fi negativa." << endl;
        }
    }

    string tipProdus() const override {
        return "ELECTRONIC";
    }


    int calculeazaPretFinal() const override {
        return pret + 10;
    }

    void afiseaza() const override {
        cout << "[Electronic] ID: " << id << " | " << nume
             << " | Pret final: " << calculeazaPretFinal() << " lei"
             << " | Stoc: " << stoc
             << " | Garantie: " << garantieLuni << " luni" << endl;
    }
};

class Magazin {
private:
    vector<Produs*> produse;

    int gasestePozitie(int id) const {
        for (size_t i = 0; i < produse.size(); i++) {
            if (produse[i]->getId() == id) {
                return (int)i;
            }
        }
        return -1;
    }

public:
    ~Magazin() {
        for (Produs* p : produse) {
            delete p;
        }
        produse.clear();
    }
void adaugaObiect(Produs* p) {
        if (p == nullptr) return;
        if (gasestePozitie(p->getId()) != -1) {
            cout << "Exista deja un produs cu ID " << p->getId() << "!" << endl;
            delete p;
            return;
        }
        produse.push_back(p);
    }
