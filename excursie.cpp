#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#include <stdexcept>

using namespace std;

class Excursie {
private:
	char* denumire;
	float pret;
	int zile;
	bool ghidata;
	int nrOpriri;
	string* opriri;
	const int id;
	static int contor;
public:
#pragma region Constructori
	friend class Turist;
	Excursie():id(contor++) {
		this->denumire = new char[strlen("Brasov")+1];
		strcpy(denumire, "Brasov");
		this->pret = 15;
		this->zile = 5;
		this->ghidata = true;
		this->nrOpriri = 3;
		this->opriri = new string[this->nrOpriri];
		this->opriri[0] = "Rasnov";
		this->opriri[1] = "Bran";
		this->opriri[2] = "Predeal";
	}
	Excursie(const char*denumire,float pret):id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->pret = pret;
		this->zile = 5;
		this->ghidata = true;
		this->nrOpriri = 3;
		this->opriri = new string[this->nrOpriri];
		this->opriri[0] = "Rasnov";
		this->opriri[1] = "Bran";
		this->opriri[2] = "Predeal";
	}
	
	Excursie(const Excursie& p):id(contor++) {
		this->denumire = new char[strlen(p.denumire) + 1];
		strcpy(this->denumire, p.denumire);

		this->pret = p.pret;
		this->zile = p.zile;
		this->ghidata = p.ghidata;
		this->nrOpriri = p.nrOpriri;

		this->opriri = new string[this->nrOpriri];
		for (int i = 0; i < this->nrOpriri; i++) {
			this->opriri[i] = p.opriri[i];
		}
	}
	Excursie(const char* denumire, float pret, int zile, bool ghidata, int nrOpriri, const string* opriri ) :id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->pret = pret;
		this->zile = zile;
		this->ghidata = ghidata;
		this->nrOpriri = nrOpriri;
		this->opriri = new string[this->nrOpriri];
		for (int i = 0; i < nrOpriri; i++)
		{
			this->opriri[i] = opriri[i];
		}
	}
	~Excursie();//declarare destructor
	Excursie& operator=(const Excursie& P1) {
		if (this != &P1) {

			this->zile = P1.zile;
			if (this->denumire != NULL)
				delete[]this->denumire;
			this->denumire = new char[strlen(P1.denumire) + 1];
			strcpy(this->denumire, P1.denumire);
			this->ghidata = P1.ghidata;
			this->pret = P1.pret;
			this->nrOpriri = P1.nrOpriri;
			if (this->opriri != NULL)
				delete[]this->opriri;
			this->opriri = new string[this->nrOpriri];
			for (int i = 0;i < P1.nrOpriri; i++)
				this->opriri[i] = P1.opriri[i];
		}

		return *this;
	}

#pragma endregion

#pragma region geteri si seteri
	int getZile() {
		return this->zile;
	}
	int getNrOpriri() {
		return this->nrOpriri;
	}
	float getPret() {
		return this->pret;
	}
	static int getContor() {
		return contor;
	}

#pragma endregion
#pragma region operatori
	Excursie operator+(const Excursie& p) {
		Excursie result = *this;
		result.pret = this->pret + p.pret;
		result.zile = this->zile + p.zile;
		return result;
	}
	string& operator[](int pozitie)
	{
		if (pozitie >= 0 && pozitie < this->nrOpriri)
			return this->opriri[pozitie];
		throw out_of_range("Pozitie invalida");
	}
	explicit operator float()
	{
		return this->pret;
	}
	explicit operator int()
	{
		return this->zile;
	}
	float operator()()
	{
		return this->costMediuZi();
	}
	float operator()(float TVA)
	{
		if (this->zile == 0) return 0;
		return (this->pret + (TVA * this->pret))/this->zile;
	}
	float operator()(int discount)
	{
		if (this->zile == 0) return 0;
		return (this->pret - (discount / 100.0)* this->pret)/this->zile;
	}
	bool operator==(const Excursie& excursie) const
	{
		if (strcmp(this->denumire, excursie.denumire) != 0)
			return false;
		if (this->zile != excursie.zile)
			return false;
		if (this->ghidata != excursie.ghidata)
			return false;
		if (this->nrOpriri != excursie.nrOpriri)
			return false;
		return true;
	}
	Excursie &operator-=(const Excursie &p) {
		if (this->pret > p.pret) {
			this->pret = this->pret - p.pret;
		}
		else {
			this->pret = 0;
		}
		return *this;
	}

	Excursie& operator+=(string oprire) {
		string* aux = new string[this->nrOpriri + 1];
		for (int i = 0;i < this->nrOpriri;i++) {
			aux[i] = this->opriri[i];
		}
		aux[this->nrOpriri] = oprire;
		delete[] this->opriri;
		this->opriri = aux;
		this->nrOpriri++;
		return *this;
	}

	friend ostream& operator<<(ostream& os, const Excursie& p) {
		os
			<< p.id << ' '
			<< p.denumire << ' '
			<< p.pret << ' '
			<< p.zile
			<< " GHID: " << (p.ghidata ? "DA" : "NU") << ' '
			<< p.nrOpriri << '\n';
		
		for (int i = 0; i < p.nrOpriri; i++)
			os << p.opriri[i] << ' ';

		os << '\n';

		return os;
	}

	friend istream& operator>> (istream& is, Excursie& p) {
		
		string nume;
		float pret;
		int zile, nrOpriri;
		bool ghidata;
		if (!(is >> nume >> pret >> zile >> ghidata >> nrOpriri))
			return is;
		if (nrOpriri < 0 || zile < 0) {
			is.setstate(ios::failbit);
			return is;
		}
		string* lista = new string[nrOpriri];
		for (int i = 0; i < nrOpriri; i++) {
			if (!(is >> lista[i])) {
				delete[] lista;
				return is;
			}
		}
		p.modificaDenumire(nume.c_str());
		delete[] p.opriri;
		p.opriri = lista;
		p.nrOpriri = nrOpriri;
		p.zile = zile;
		p.ghidata = ghidata;
		p.pret = pret;
		return is;
	}
#pragma endregion
	void afisare()
	{
		cout << "Denumire: " << this->denumire << endl;
		cout << "Pret: " << this->pret << endl;
		cout << "Zile: " << this->zile<< endl;
		cout << "GHID: " << (this->ghidata ? "DA" : "NU") << endl;
		cout << "Numar Opriri: " << this->nrOpriri << endl;
		cout << "Lista: ";
		for (int i = 0;i < this->nrOpriri;i++)
		{
			cout << this->opriri[i] << "; ";
		}
		cout << endl;

	}
	float costMediuZi() {
		if (this->zile == 0) {
			return 0;
		}
		else {
			return this->pret / this->zile;
		}
	}

	void modificaDenumire(const char* denumire) {
		delete[] this->denumire;

		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
	}


};

int Excursie::contor = 100;

Excursie::~Excursie() {//implementare destructor
	delete[] this->denumire;
	delete[] this->opriri;
}
float calculeazaZileTotala(Excursie* excursii, int nr_excursii) {
	float total = 0;

	for (int p = 0; p < nr_excursii; p++)
		total += excursii[p].getZile();
	
	return total;
}

float calculeazaPretPerOpriri(Excursie p) {
	if (p.getNrOpriri() != 0)
		return p.getPret() / p.getNrOpriri();

	return 0;
}


class Turist {
private:
	string nume;
	Excursie excursie;
public:
	Turist() {
		this->nume = "Andrei";
	}
	Turist(string nume, Excursie p) {
		this->nume = nume;
		this->excursie = p;
	}
	string getNume() {
		return this->nume;
	}
	Excursie getExcursie() {
		return this->excursie;
	}
	void setNume(string nume) {
		this->nume = nume;
	}
	void setExcursie(Excursie p) {
		this->excursie = p;
	}
	float calculeazaBuget(float buget) {
		float nrTotal = buget * this->excursie.getZile();
		return nrTotal;
	}
	void afiseazaExcursie() {
		cout << this->nume << " participa la excursia " << this->excursie.denumire << endl;
	}

	friend ostream& operator<<(ostream& os, const Turist& stud) {
		os << stud.nume << '\n';

		os << stud.excursie << '\n';

		return os;
	}
};

class ExcursieMontana : public Excursie {
private:
	bool dificila;
	float altitudine;
public:
	ExcursieMontana(): Excursie("Montana", 10)
	{
		this->dificila = true;
		this->altitudine = 150;
	}
	ExcursieMontana(float altitudine, bool dificila) :Excursie()
	{
		this->dificila = dificila;
		this->altitudine = altitudine;
	}
	ExcursieMontana(float altitudine, bool dificila, const char* denumire, float pret, int zile, bool ghidata, int nrOpriri, const string* opriri) :Excursie(denumire, pret, zile, ghidata, nrOpriri, opriri)
	{
		this->dificila = dificila;
		this->altitudine = altitudine;
	}
	ExcursieMontana(const ExcursieMontana& special): Excursie(special)
	{
		this->dificila = special.dificila;
		this->altitudine = special.altitudine;
	}
	ExcursieMontana& operator=(const ExcursieMontana& special)
	{
		if (this != &special)
		{
			Excursie::operator=(special);
			this->dificila = special.dificila;
			this->altitudine = special.altitudine;
		}
		return *this;
	}
	ExcursieMontana& operator=(const Excursie& p)
	{
		Excursie::operator=(p);
		this->dificila = 0;
		this->altitudine = 0;
		return *this;
	}

	friend ostream& operator<<(ostream& os, const ExcursieMontana& special) {
		os << static_cast<const Excursie&>(special);

		os
			<< "Dificila: " << (special.dificila ? "DA " : "NU ")
			<< " Altitudine: " << special.altitudine;

		os << '\n';

		return os;
	}

	friend istream& operator>>(istream& is, ExcursieMontana& special) {

		is >> static_cast<Excursie&>(special);
				
		is >> special.dificila >> special.altitudine;

		return is;
	}

	~ExcursieMontana()
	{}

};

int main() {
	Excursie p;
	string lista[] = {"Bran", "Predeal"};
	Excursie p1("Circuit", 60, 3, true, 2, lista);
	Excursie copie(p1);
	copie[0] = "Sinaia";
	cout << p1[0] << " / " << copie[0] << endl;
	p = p1;
	p += "Azuga";
	p.afisare();
	cout << (float)p << ' ' << (int)p << endl;
	cout << p() << ' ' << p(0.21f) << ' ' << p(10) << endl;
	cout << (p == p1) << endl;
	cout << p + p1;
	p -= p1;
	cout << p.getPret() << endl;

	ExcursieMontana special1;
	ExcursieMontana special2(200, true);
	ExcursieMontana special3(special2);
	special1 = special3;
	cout << special1;
	Turist s("Ana", special1);
	s.afiseazaExcursie();
	cout << s;
	// Pentru citire de la tastatura, decomenteaza linia urmatoare.
	// cin >> special1;
	return 0;
}