#include <iostream>
#include <string>
using namespace std;

class Antrenament {
private:
    string sport;
    int nrTure;
    int* minute;

public:
    // Constructor implicit
    Antrenament() : sport("Necunoscut"), nrTure(0), minute(nullptr) {
    }

    // Constructor cu parametri
    Antrenament(string sport, int nrTure, const int* durate)
        : sport(sport), nrTure(0), minute(nullptr) {
        if (nrTure > 0 && durate != nullptr) {
            minute = new int[nrTure];
            this->nrTure = nrTure;

            for (int i = 0; i < nrTure; i++) {
                minute[i] = durate[i];
            }
        }
    }

    // Constructor de copiere
    Antrenament(const Antrenament& a)
        : Antrenament(a.sport, a.nrTure, a.minute) {
    }

    // Operator de atribuire
    Antrenament& operator=(const Antrenament& a) {
        if (this != &a) {
            Antrenament copie(a);
            sport.swap(copie.sport);
            std::swap(nrTure, copie.nrTure);
            std::swap(minute, copie.minute);
        }
        return *this;
    }

    // Operatorul + adauga o tura si returneaza un antrenament nou
    Antrenament operator+(int durata) const {
        if (durata <= 0) {
            return *this;
        }

        Antrenament rezultat;
        rezultat.sport = sport;
        rezultat.nrTure = nrTure + 1;
        rezultat.minute = new int[rezultat.nrTure];

        for (int i = 0; i < nrTure; i++) {
            rezultat.minute[i] = minute[i];
        }
        rezultat.minute[nrTure] = durata;

        return rezultat;
    }

    void modificaTura(int index, int durata) {
        if (index >= 0 && index < nrTure && durata > 0) {
            minute[index] = durata;
        }
    }

    void afisare() const {
        cout << sport << " (" << nrTure << " ture): ";
        for (int i = 0; i < nrTure; i++) {
            cout << minute[i] << " min ";
        }
        cout << '\n';
    }

    ~Antrenament() {
        delete[] minute;
    }
};

int main() {
    int durate[] = {10, 20, 15};
    Antrenament a1("Ciclism", 3, durate);

    Antrenament a2 = a1;       // Constructor de copiere
    a2.modificaTura(0, 30);    // Modificam prima tura din a2

    Antrenament a3;            // Constructor implicit
    a3 = a1;                   // Operator =
    Antrenament a4 = a1 + 12;  // Operator +

    a1.afisare();  // Ciclism (3 ture): 10 min 20 min