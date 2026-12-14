#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;

class Abonament {
private:
    static int nrAbonamente;
    int nrSedinte;
    float pret;
    char* sala;

public:
    // 1. Constructor implicit
    Abonament() {
        this->nrSedinte = 10;
        this->pret = 200;

        this->sala = new char[strlen("World Class") + 1];
        strcpy(this->sala, "World Class");

        nrAbonamente++;
    }

    // 2. Constructor cu parametri si validari
    Abonament(int nrSedinte, float pret, const char* sala) {

        if (nrSedinte > 0) {
            this->nrSedinte = nrSedinte;
        }
        else {
            this->nrSedinte = 10;
        }

        if (pret > 0) {
            this->pret = pret;
        }
        else {
            this->pret = 200;
        }

        if (sala != nullptr && strlen(sala) > 0) {
            this->sala = new char[strlen(sala) + 1];
            strcpy(this->sala, sala);
        }
        else {
            this->sala = new char[strlen("Necunoscuta") + 1];
            strcpy(this->sala, "Necunoscuta");
        }

        nrAbonamente++;
    }

    // 3. Destructor
    ~Abonament() {
        if (this->sala != nullptr) {
            delete[] this->sala;
        }
    }

    // 4. Constructor de copiere
    Abonament(const Abonament& a) {
        this->nrSedinte = a.nrSedinte;
        this->pret = a.pret;

        this->sala = new char[strlen(a.sala) + 1];
        strcpy(this->sala, a.sala);

        nrAbonamente++;
    }

    // 5. Getter si setter pret
    float getPret() {
        return this->pret;
    }

    void setPret(float pret) {
        if (pret > 0) {
            this->pret = pret;
        }
    }

    // 6. Getter si setter nrSedinte
    int getNrSedinte() {
        return this->nrSedinte;
    }

    void setNrSedinte(int nrSedinte) {
        if (nrSedinte > 0) {
            this->nrSedinte = nrSedinte;
        }
    }

    // 7. Operator =
    Abonament& operator=(const Abonament& a) {
        if (this != &a) {

            char* copie = new char[strlen(a.sala) + 1];
            strcpy(copie, a.sala);

            if (this->sala != nullptr) {
                delete[] this->sala;
            }

            this->sala = copie;
            this->nrSedinte = a.nrSedinte;
            this->pret = a.pret;
        }

        return *this;
    }

    // 8. Operator << pentru consola
    friend ostream& operator<<(ostream& out, const Abonament& a) {

        out << a.nrAbonamente << "; "
            << a.nrSedinte << "; "
            << a.pret << "; "
            << a.sala;

        return out;
    }

    // 9. Operator << pentru fisier text
    friend ofstream& operator<<(ofstream& f, const Abonament& a) {

        f << a.nrSedinte << endl
          << a.pret << endl
          << a.sala << endl;

        return f;
    }

    // 10. Operator >> pentru fisier text
    friend ifstream& operator>>(ifstream& f, Abonament& a) {

        int nrSedinte = 0;
        float pret = 0;
        char buffer[100] = {};

        if (!(f >> nrSedinte >> pret)) {
            return f;
        }

        f >> ws;

        if (!f.getline(buffer, 100)) {
            return f;
        }

        char* copie = new char[strlen(buffer) + 1];
        strcpy(copie, buffer);

        if (a.sala != nullptr) {
            delete[] a.sala;
        }

        a.sala = copie;
        a.nrSedinte = nrSedinte;
        a.pret = pret;

        return f;
    }

    // 11. Scriere in fisier binar
    void scrieBinar(ofstream& f) const {

        f.write((const char*)&this->nrSedinte, sizeof(int));

        f.write((const char*)&this->pret, sizeof(float));

        int lg = (int)strlen(this->sala);

        f.write((const char*)&lg, sizeof(int));

        f.write(this->sala, lg);
    }

    // 12. Citire din fisier binar
    void citesteBinar(ifstream& f) {

        int nrSedinte = 0;
        float pret = 0;
        int lg = 0;

        f.read((char*)&nrSedinte, sizeof(int));

        f.read((char*)&pret, sizeof(float));

        f.read((char*)&lg, sizeof(int));

        if (!f || lg <= 0 || lg > 1000) {
            f.setstate(ios::failbit);
            return;
        }

        char* copie = new char[lg + 1];

        if (!f.read(copie, lg)) {
            delete[] copie;
            return;
        }

        copie[lg] = '\0';

        if (this->sala != nullptr) {
            delete[] this->sala;
        }

        this->sala = copie;
        this->nrSedinte = nrSedinte;
        this->pret = pret;
    }
};

// Initializare atribut static
int Abonament::nrAbonamente = 0;

int main() {

    // Constructor implicit
    Abonament a1;

    // Constructor cu parametri
    Abonament a2(20, 300, "World Class");

    // Constructor de copiere
    Abonament a3(a2);

    // Getter si setter pret
    cout << a3.getPret() << endl;
    a1.setPret(400);
    cout << a1.getPret() << endl;

    // Getter si setter nrSedinte
    cout << a3.getNrSedinte() << endl;
    a1.setNrSedinte(25);
    cout << a1.getNrSedinte() << endl;

    // Operator =
    a1 = a2;

    // Verificare autoatribuire
    a1 = a1;

    // Operator << consola
    cout << a1 << endl;
    cout << a2 << endl;
    cout << a3 << endl;

    // Verificare validari constructor
    Abonament a4(-10, -50, nullptr);
    cout << a4 << endl;

    // Scriere fisier text
    ofstream f("abonament.txt");

    f << a2;

    f.close();

    // Citire fisier text
    Abonament a5;

    ifstream g("abonament.txt");

    if (g >> a5) {
        cout << a5 << endl;
    }

    g.close();

    // Scriere fisier binar
    ofstream fb("abonament.bin", ios::binary);

    a2.scrieBinar(fb);

    fb.close();

    // Citire fisier binar
    Abonament a6;

    ifstream gb("abonament.bin", ios::binary);

    a6.citesteBinar(gb);

    if (gb) {
        cout << a6 << endl;
    }

    gb.close();

    return 0;
}