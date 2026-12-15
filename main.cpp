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
void incarcaDinFisier(string numeFisier) {
        ifstream fin(numeFisier);
        if (!fin.is_open()) {
            cout << "Nu s-a putut deschide " << numeFisier << ". Se porneste fara date initiale." << endl;
            return;
        }

        string tip, nume;
        int id, pret, stoc, extra;
        int count = 0;

        while (fin >> tip >> id >> nume >> pret >> stoc >> extra) {
            if (pret <= 0 || stoc < 0 || id <= 0) {
                cout << "Date invalide la ID " << id << " - rand ignorat." << endl;
                continue;
            }
            if (tip == "ALIMENTAR" && extra > 0) {
                adaugaObiect(new ProdusAlimentar(id, nume, pret, stoc, extra));
                count++;
            } else if (tip == "ELECTRONIC" && extra >= 0) {
                adaugaObiect(new ProdusElectronic(id, nume, pret, stoc, extra));
                count++;
            } else {
                cout << "Rand invalid in fisier (ignorat)." << endl;
            }
        }
        fin.close();
        cout << "Incarcate " << count << " produse din " << numeFisier << "." << endl;
    }

    void afiseazaToate() const {
        if (produse.empty()) {
            cout << "Lista este goala." << endl;
            return;
        }
        for (const Produs* p : produse) {
            p->afiseaza();
        }
    }

    void adaugaDinMeniu() {
        int tip, id, pret, stoc, extra;
        string nume;

        cout << "Tip (1 - Alimentar, 2 - Electronic): ";
        if (!(cin >> tip) || (tip != 1 && tip != 2)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Tip invalid!" << endl;
            return;
        }

        cout << "ID (>0): ";
        cin >> id;
        cout << "Nume (fara spatii, ex: Lapte_Bio): ";
        cin >> nume;
        cout << "Pret (>0): ";
        cin >> pret;
        cout << "Stoc (>=0): ";
        cin >> stoc;

        if (cin.fail() || id <= 0 || pret <= 0 || stoc < 0) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Date invalide! Produsul nu a fost adaugat." << endl;
            return;
        }

        if (tip == 1) {
            cout << "Zile valabilitate (>0): ";
            cin >> extra;
            if (cin.fail() || extra <= 0) {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Valabilitate invalida!" << endl;
                return;
            }
            adaugaObiect(new ProdusAlimentar(id, nume, pret, stoc, extra));
        } else {
            cout << "Garantie luni (>=0): ";
            cin >> extra;
            if (cin.fail() || extra < 0) {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Garantie invalida!" << endl;
                return;
            }
            adaugaObiect(new ProdusElectronic(id, nume, pret, stoc, extra));
        }
        cout << "Produs adaugat!" << endl;
    }

    void cautaDupaId() const {
        int id;
        cout << "Introdu ID-ul cautat: ";
        if (!(cin >> id)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "ID invalid!" << endl;
            return;
        }
        int pos = gasestePozitie(id);
        if (pos == -1) {
            cout << "Produsul cu ID " << id << " nu exista." << endl;
        } else {
            produse[pos]->afiseaza();
        }
    }

    void modificaPretSiStoc() {
        int id, nouPret, nouStoc;
        cout << "Introdu ID-ul produsului de modificat: ";
        if (!(cin >> id)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "ID invalid!" << endl;
            return;
        }
        int pos = gasestePozitie(id);
        if (pos == -1) {
            cout << "Produsul nu a fost gasit." << endl;
            return;
        }

        cout << "Noul pret (>0): ";
        cin >> nouPret;
        cout << "Noul stoc (>=0): ";
        cin >> nouStoc;
        if (cin.fail()) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Intrare invalida!" << endl;
            return;
        }

        produse[pos]->setPret(nouPret);
        produse[pos]->setStoc(nouStoc);
        cout << "Actualizare realizata." << endl;
    }

    void stergeDupaId() {
        int id;
        cout << "Introdu ID-ul produsului de sters: ";
        if (!(cin >> id)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "ID invalid!" << endl;
            return;
        }
        int pos = gasestePozitie(id);
        if (pos == -1) {
            cout << "Produsul nu exista." << endl;
            return;
        }

        delete produse[pos];
        produse.erase(produse.begin() + pos);
        cout << "Produs sters." << endl;
    }

    void statistici() const {
        if (produse.empty()) {
            cout << "Nu exista produse pentru statistici." << endl;
            return;
        }

        int sumaPreturi = 0;
        int celMaiScumpPret = produse[0]->calculeazaPretFinal();
        string celMaiScumpNume = produse[0]->getNume();

        for (const Produs* p : produse) {
            int pf = p->calculeazaPretFinal();
            sumaPreturi += pf;
            if (pf > celMaiScumpPret) {
                celMaiScumpPret = pf;
                celMaiScumpNume = p->getNume();
            }
        }

        double media = (double)sumaPreturi / produse.size();
        cout << "Numar produse in magazin: " << produse.size() << endl;
        cout << "Total obiecte create (static): " << Produs::getTotalObiecte() << endl;
        cout << "Suma preturilor finale: " << sumaPreturi << " lei" << endl;
        cout << "Media preturilor finale: " << media << " lei" << endl;
        cout << "Cel mai scump produs: " << celMaiScumpNume << " (" << celMaiScumpPret << " lei)" << endl;
    }

    void salveazaRaport(string numeFisier = "raport.out") const {
        ofstream fout(numeFisier);
        if (!fout.is_open()) {
            cout << "Eroare la scrierea in " << numeFisier << endl;
            return;
        }

        int suma = 0;
        fout << "=== RAPORT MAGAZIN ===" << endl;
        for (const Produs* p : produse) {
            fout << p->tipProdus() << " | ID: " << p->getId()
                 << " | " << p->getNume()
                 << " | Pret final: " << p->calculeazaPretFinal() << " lei"
                 << " | Stoc: " << p->getStoc() << endl;
            suma += p->calculeazaPretFinal();
        }
        fout << "Total obiecte create: " << Produs::getTotalObiecte() << endl;
        fout << "Suma preturilor finale: " << suma << " lei" << endl;
        fout.close();
        cout << "Raport salvat in " << numeFisier << endl;
    }
};


int main() {
    Magazin magazin;
    magazin.incarcaDinFisier("date.in");

    int opt;
    do {
        cout << "\n--- MENIU ---" << endl;
        cout << "1. Afisare produse" << endl;
        cout << "2. Adaugare produs" << endl;
        cout << "3. Cautare produs dupa ID" << endl;
        cout << "4. Modificare pret si stoc" << endl;
        cout << "5. Stergere produs" << endl;
        cout << "6. Statistici" << endl;
        cout << "7. Salvare raport in raport.out" << endl;
        cout << "0. Iesire" << endl;
        cout << "Optiune: ";

        if (!(cin >> opt)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Optiune invalida! Introdu un numar." << endl;
            opt = -1;
            continue;
        }

        switch (opt) {
            case 1: magazin.afiseazaToate(); break;
            case 2: magazin.adaugaDinMeniu(); break;
            case 3: magazin.cautaDupaId(); break;
            case 4: magazin.modificaPretSiStoc(); break;
            case 5: magazin.stergeDupaId(); break;
            case 6: magazin.statistici(); break;
            case 7: magazin.salveazaRaport(); break;
            case 0: cout << "Iesire din program..." << endl; break;
            default: cout << "Optiune inexistenta!" << endl; break;
        }
    } while (opt != 0);

    return 0;
}
