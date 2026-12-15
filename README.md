# Proiect POO – Magazin

## Descriere
Program C++ simplu pentru gestionarea produselor alimentare si electronice dintr-un magazin.

## Clase si relatii
- `Produs` (clasa de baza): contine `id`, `nume`, `pret`, `stoc` si membrul static `totalObiecte`.
- `ProdusAlimentar` (mosteneste public `Produs`): adauga `zileValabilitate` si reduce pretul cu 2 lei daca expirarea este in cel mult 3 zile.
- `ProdusElectronic` (mosteneste public `Produs`): adauga `garantieLuni` si adauga 10 lei taxa verde la pretul final.
- `Magazin`: contine `vector<Produs*>` si gestioneaza meniul, fisierele si statisticile.

## Compilare si rulare
g++ main.cpp -o magazin.exe
./magazin.exe

## Exemplu de rulare
Incarcate 6 produse din date.in.
1. Afisare produse
...
[Alimentar] ID: 101 | Lapte_Bio | Pret final: 8 lei | Stoc: 20 | Valabilitate: 10 zile
