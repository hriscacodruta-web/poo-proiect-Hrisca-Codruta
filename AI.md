# AI.md

1. Am cerut structura de baza cu clasele Produs, ProdusAlimentar, ProdusElectronic si Magazin. Am folosit mostenirea publica, constructorii cu this-> si membrul static.
2. Am cerut exemple de supraincarcare si redefinire de metode. Am folosit calculeazaPretFinal() supraincarcat si redefinit in clasele derivate.
3. Am cerut citirea datelor din date.in cu validare. Am folosit ifstream si verificari pentru valori valide inainte de adaugarea obiectelor.
4. Am cerut un meniu in consola cu validare la intrari gresite. Am folosit cin.clear() si cin.ignore() cand se introduc caractere invalide.
5. Am cerut salvarea unui raport in raport.out si structura README.md. Am folosit ofstream pentru a scrie produsele, totalul obiectelor si suma preturilor.

Greseala corectata: Am observat ca stergerea unui element din vector fara delete elibera doar pointerul din vector, nu si memoria obiectului, asa ca am adaugat delete inainte de erase si in destructorul clasei Magazin.

Lucrand cu asistentul AI, am invatat cum sa organizez mai clar o aplicatie POO in C++ si sa verific memoria si validarea datelor.
