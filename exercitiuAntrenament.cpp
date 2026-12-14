#include <iostream>
#include <string>
using namespace std;

class Antrenament {
private:
    string sport;
    int nrTure;
    int* minute;

public:
    // 1. Constructor implicit
    Antrenament() {
        this->sport = "Necunoscut";
        this->nrTure = 0;
        this->minute = nullptr;
    }

    // 2. Constructor cu parametri
    Antrenament(string sport, int nrTure, const int* durate) {
        this->sport = sport;

        if (nrTure > 0 && durate != nullptr) {
            this->nrTure = nrTure;
            this->minute = new int[nrTure];

            for (int i = 0; i < nrTure; i++) {
                this->minute[i] = durate[i];
            }
        }
        else {
            this->nrTure = 0;
            this->minute = nullptr;
        }
    }

    // 3. Constructor de copiere. Obiectul nou primeste propriul vector.
    Antrenament(const Antrenament& a) {
        this->sport = a.sport;
        this->nrTure = a.nrTure;
        this->minute = nullptr;

        if (a.nrTure > 0) {
            this->minute = new int[a.nrTure];

            for (int i = 0; i < a.nrTure; i++) {
                this->minute[i] = a.minute[i];
            }
        }
    }

    // 4. Operator =. Obiectul din stanga exista deja.
    Antrenament& operator=(const Antrenament& a) {
        if (this != &a) {
            this->sport = a.sport;

            // Pregatim vectorul nou inainte sa il stergem pe cel vechi.
            int* copie = nullptr;
            if (a.nrTure > 0) {
                copie = new int[a.nrTure];
                for (int i = 0; i < a.nrTure; i++) {
                    copie[i] = a.minute[i];
                }
            }

            delete[] this->minute;
            this->minute = copie;
            this->nrTure = a.nrTure;
        }
        return *this;
    }

    // 5. Operator +. Adaugam o tura doar in rezultat.
    Antrenament operator+(int durata) const {
        if (durata <= 0) {
            return *this;
        }

        Antrenament rezultat;
        rezultat.sport = this->sport;
        rezultat.nrTure = this->nrTure + 1;
        rezultat.minute = new int[rezultat.nrTure];

        for (int i = 0; i < this->nrTure; i++) {
            rezultat.minute[i] = this->minute[i];
        }

        // Pentru 3 ture, indicii vechi sunt 0, 1, 2. Tura noua are indicele 3.
        rezultat.minute[this->nrTure] = durata;
        return rezultat;
    }

    // 6. Modificarea unei ture. Prima tura are indicele 0.
    void modificaTura(int index, int durata) {
        if (index >= 0 && index < this->nrTure && durata > 0) {
            this->minute[index] = durata;
