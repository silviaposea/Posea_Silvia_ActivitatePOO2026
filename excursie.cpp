#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#include <stdexcept>
using namespace std;

class Excursie {
private:
    char* denumire = nullptr;
    float pret;
    int zile, nrOpriri;
    bool ghidata;
    string* opriri = nullptr;
    const int id;
    static int contor;

    void puneOpriri(int n, const string* lista) {
        if (n < 0 || lista == nullptr)
            n = 0;

        string* aux = new string[n];

        for (int i = 0; i < n; i++)
            aux[i] = lista[i];

        delete[] opriri;
        opriri = aux;
        nrOpriri = n;
    }

public:
    void modificaDenumire(const char* nume) {
        if (nume == nullptr)
            nume = "Necunoscuta";

        char* aux = new char[strlen(nume) + 1];
        strcpy(aux, nume);

        delete[] denumire;
        denumire = aux;
    }

    // Constructor implicit
    Excursie() : id(contor++) {
        modificaDenumire("Necunoscuta");
        pret = 0;
        zile = 0;
        ghidata = false;
        nrOpriri = 0;
    }

    // Constructor cu parametri
    Excursie(const char* nume, float pret, int zile,
        bool ghid, int n, const string* lista) : id(contor++) {

        modificaDenumire(nume);
        this->pret = pret;
        this->zile = zile;
        this->ghidata = ghid;
        puneOpriri(n, lista);
    }

    // Constructor de copiere
    Excursie(const Excursie& e) : id(contor++) {
        *this = e;
    }

    // Operator =
    Excursie& operator=(const Excursie& e) {
        if (this != &e) {
            modificaDenumire(e.denumire);
            puneOpriri(e.nrOpriri, e.opriri);

            this->pret = e.pret;
            this->zile = e.zile;
            this->ghidata = e.ghidata;
        }
        return *this;
    }

    // Destructor
    ~Excursie() {
        delete[] denumire;
        delete[] opriri;
    }

    // Cost mediu pe zi
    float costMediuZi() const {
        if (zile == 0)
            return 0;

        return pret / zile;
    }

    // Cast explicit la float
    explicit operator float() const {
        return pret;
    }

    // Cast explicit la int
    explicit operator int() const {
        return zile;
    }

    // Operator ()
    float operator()() const {
        return costMediuZi();
    }

    // Operator () cu TVA
    float operator()(float tva) const {
        return costMediuZi() * (1 + tva);
    }

    // Operator () cu reducere
    float operator()(int reducere) const {
        return costMediuZi() * (1 - reducere / 100.0f);
    }

    // Operator []
    string& operator[](int i) {
        if (i >= 0 && i < nrOpriri)
            return opriri[i];

        throw out_of_range("Pozitie invalida");
    }

    // Operator +
    Excursie operator+(const Excursie& e) const {
        Excursie rezultat(*this);

        rezultat.pret = this->pret + e.pret;
        rezultat.zile = this->zile + e.zile;

        return rezultat;
    }

    // Operator -=
    Excursie& operator-=(const Excursie& e) {
        pret -= e.pret;

        if (pret < 0)
            pret = 0;

        return *this;
    }

    // Operator +=
    Excursie& operator+=(string oras) {
        string* aux = new string[nrOpriri + 1];

        for (int i = 0; i < nrOpriri; i++)
            aux[i] = opriri[i];

        aux[nrOpriri] = oras;

        delete[] opriri;
        opriri = aux;
        nrOpriri++;

        return *this;
    }

    // Operator ==
    bool operator==(const Excursie& e) const {
        return strcmp(denumire, e.denumire) == 0 &&
            zile == e.zile &&
            ghidata == e.ghidata &&
            nrOpriri == e.nrOpriri;
    }

    // Operator <<
    friend ostream& operator<<(ostream& out, const Excursie& e) {
        out << e.id << "; ";
        out << e.denumire << "; ";
        out << e.pret << "; ";
        out << e.zile << "; ";
        out << e.ghidata << "; ";
        out << e.nrOpriri << "; ";

        for (int i = 0; i < e.nrOpriri; i++)
            out << e.opriri[i] << " ";

        return out;
    }
};

int Excursie::contor = 100;

int main() {

    string lista[] = {"Bran", "Predeal"};

    // Constructor implicit
    Excursie a;

    // Constructor cu parametri
    Excursie b("Circuit", 60, 3, true, 2, lista);

    // Constructor de copiere
    Excursie c(b);

    // Operator =
    a = b;

    // Operator <<
    cout << a << endl;
    cout << b << endl;
    cout << c << endl;

    // Operator []
    c[0] = "Sinaia";
    cout << c << endl;

    // Operator +=
    a += "Azuga";
    cout << a << endl;

    // Operator +
    Excursie d = a + b;
    cout << d << endl;

    // Operator -=
    d -= b;
    cout << d << endl;

    // Operator ==
    if (a == b)
        cout << "Excursii egale" << endl;
    else
        cout << "Excursii diferite" << endl;

    // Cast explicit
    cout << (float)b << endl;
    cout << (int)b << endl;

    // Operator ()
    cout << b() << endl;
    cout << b(0.21f) << endl;
    cout << b(10) << endl;

    return 0;
}
