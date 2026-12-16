#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#include <stdexcept>
#include <sstream>
#include <utility>

using namespace std;

class Curs {
private:
	char* denumire;
	float pret;
	int ore;
	bool acreditat;
	int nrModule;
	string* module;
	const int id;
	static int contor;
public:
#pragma region Constructori

	Curs():id(contor++) {
		this->denumire = new char[strlen("Programare")+1];
		strcpy(denumire, "Programare");
		this->pret = 15;
		this->ore = 5;
		this->acreditat = true;
		this->nrModule = 3;
		this->module = new string[this->nrModule];
		this->module[0] = "variabile";
		this->module[1] = "functii";
		this->module[2] = "clase";
	}
	Curs(const char*denumire,float pret):id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->pret = pret;
		this->ore = 5;
		this->acreditat = true;
		this->nrModule = 3;
		this->module = new string[this->nrModule];
		this->module[0] = "variabile";
		this->module[1] = "functii";
		this->module[2] = "clase";
	}
	
	Curs(const Curs& p):id(contor++) {
		this->denumire = new char[strlen(p.denumire) + 1];
		strcpy(this->denumire, p.denumire);

		this->pret = p.pret;
		this->ore = p.ore;
		this->acreditat = p.acreditat;
		this->nrModule = p.nrModule;

		this->module = new string[this->nrModule];
		for (int i = 0; i < this->nrModule; i++) {
			this->module[i] = p.module[i];
		}
	}
	Curs(const char* denumire, float pret, int ore, bool acreditat, int nrModule, const string* module ) :id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->pret = pret;
		this->ore = ore;
		this->acreditat = acreditat;
		this->nrModule = nrModule;
		this->module = new string[this->nrModule];
		for (int i = 0; i < nrModule; i++)
		{
			this->module[i] = module[i];
		}
	}
	~Curs();//declarare destructor
	Curs& operator=(const Curs& P1) {
		if (this != &P1) {

			Curs copie(P1);
			swap(this->denumire, copie.denumire);
			swap(this->module, copie.module);
			this->nrModule = copie.nrModule;
			this->ore = copie.ore;
			this->acreditat = copie.acreditat;
			this->pret = copie.pret;
		}

		return *this;
	}

#pragma endregion

#pragma region Getteri si setteri
	int getId() const {
		return this->id;
	}
	int getOre() const {
		return this->ore;
	}
	int getNrModule() const {
		return this->nrModule;
	}
	float getPret() const {
		return this->pret;
	}
	static int getContor() { // urmatorul ID disponibil, inclusiv dupa copii temporare
		return contor;
	}

#pragma endregion
#pragma region operatori
	Curs operator+(const Curs& p) {
		Curs result = *this;
		result.pret = this->pret + p.pret;
		result.ore = this->ore + p.ore;
		return result;
	}
	string& operator[](int pozitie)
	{
		if (pozitie >= 0 && pozitie < this->nrModule)
			return this->module[pozitie];
		throw out_of_range("Pozitie invalida");
	}
	explicit operator float()
	{
		return this->pret;
	}
	explicit operator int()
	{
		return this->ore;
	}
	float operator()()
	{
		return this->costMediuPeOra();
	}
	float operator()(float TVA)
	{
		if (this->ore == 0) return 0;
		return (this->pret + (TVA * this->pret))/this->ore;
	}
	float operator()(int discount)
	{
		if (this->ore == 0) return 0;
		return (this->pret - (discount / 100.0)* this->pret)/this->ore;
	}
	bool operator==(const Curs& curs) const
	{
		if (this->pret != curs.pret || strcmp(this->denumire, curs.denumire) != 0)
			return false;
		if (this->ore != curs.ore)
			return false;
		if (this->acreditat != curs.acreditat)
			return false;
		if (this->nrModule != curs.nrModule)
			return false;
		for (int i = 0; i < this->nrModule; i++) {
			if (this->module[i] != curs.module[i])
				return false;
		}
		return true;
	}
	Curs &operator-=(const Curs &p) {
		if (this->pret > p.pret) {
			this->pret = this->pret - p.pret;
		}
		else {
			this->pret = 0;
		}
		return *this;
	}

	Curs& operator+=(string modul) {
		string* aux = new string[this->nrModule + 1];
		for (int i = 0;i < this->nrModule;i++) {
			aux[i] = this->module[i];
		}
		aux[this->nrModule] = modul;
		delete[] this->module;
		this->module = aux;
		this->nrModule++;
		return *this;
	}

	friend ostream& operator<<(ostream& os, const Curs& p) {
		os
			<< p.id << ' '
			<< p.denumire << ' '
			<< p.pret << ' '
			<< p.ore
			<< " ACREDITAT: " << (p.acreditat ? "DA" : "NU") << ' '
			<< p.nrModule << '\n';
		
		for (int i = 0; i < p.nrModule; i++)
			os << p.module[i] << ' ';

		os << '\n';

		return os;
	}

	friend istream& operator>> (istream& is, Curs& p) {
		
		string nume;
		float pret;
		int ore, nrModule;
		bool acreditat;
		if (!(is >> nume >> pret >> ore >> acreditat >> nrModule))
			return is;
		if (nrModule < 0 || ore < 0 || pret < 0) {
			is.setstate(ios::failbit);
			return is;
		}
		string* lista = new string[nrModule];
		for (int i = 0; i < nrModule; i++) {
			if (!(is >> lista[i])) {
				delete[] lista;
				return is;
			}
		}
		p.modificaDenumire(nume.c_str());
		delete[] p.module;
		p.module = lista;
		p.nrModule = nrModule;
		p.ore = ore;
		p.acreditat = acreditat;
		p.pret = pret;
		return is;
	}
#pragma endregion
	void afisare()
	{
		cout << "Denumire: " << this->denumire << endl;
		cout << "Pret: " << this->pret << endl;
		cout << "Ore: " << this->ore<< endl;
		cout << "ACREDITAT: " << (this->acreditat ? "DA" : "NU") << endl;
		cout << "Numar Module: " << this->nrModule << endl;
		cout << "Lista: ";
		for (int i = 0;i < this->nrModule;i++)
		{
			cout << this->module[i] << "; ";
		}
		cout << endl;

	}
	float costMediuPeOra() {
		if (this->ore == 0) {
			return 0;
		}
		else {
			return this->pret / this->ore;
		}
	}

	void modificaDenumire(const char* denumire) {
		delete[] this->denumire;

		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
	}

};

int Curs::contor = 100;

Curs::~Curs() {//implementare destructor
	delete[] this->denumire;
	delete[] this->module;
}
int calculeazaTotalOre(const Curs* cursuri, int nr_cursuri) {
	int total = 0;

	for (int p = 0; p < nr_cursuri; p++)
		total += cursuri[p].getOre();
	
	return total;
}

float calculeazaPretPerModul(const Curs& p) {
	if (p.getNrModule() != 0)
		return p.getPret() / p.getNrModule();

	return 0;
}

int main() {
	// 1. Constructori, ID si copiere profunda
	Curs implicit;
	Curs scurt("Excel", 80);
	string module[] = {"Clase", "Operatori"};
	Curs poo("POO", 120, 6, true, 2, module);
	Curs copie(poo);
	copie[0] = "Pointeri";
	copie.modificaDenumire("POO_avansat");
	cout << "Original si copie: " << poo[0] << " / " << copie[0] << endl;
	cout << "ID-uri diferite: " << poo.getId() << " / " << copie.getId() << endl;
	int idInitial = implicit.getId();
	implicit = scurt = poo;
	cout << "Atribuire inlantuita, ID pastrat: " << (implicit.getId() == idInitial) << endl;

	// 2. Operatori si functii globale
	cout << "Continut egal dupa atribuire: " << (scurt == poo) << endl;
	scurt += "Mostenire";
	scurt.afisare();
	cout << "Pret si ore: " << (float)poo << " lei, " << (int)poo << " ore" << endl;
	cout << "Cost pe ora: " << poo() << " lei" << endl;
	cout << "Cu TVA: " << poo(0.21f) << "; cu reducere: " << poo(10) << endl;
	Curs pachet = poo + scurt;
	pachet -= poo;
	cout << "Pachet dupa scadere: " << pachet;
	Curs grupa[] = {poo, scurt};
	cout << "Total ore: " << calculeazaTotalOre(grupa, 2) << endl;
	cout << "Pret pe modul: " << calculeazaPretPerModul(poo) << endl;

	// 3. Citire si afisare
	istringstream date("Excel 90 3 1 2 Formule Grafice");
	if (date >> implicit)
		cout << implicit << endl;
	cout << poo.getOre() << " ore, " << poo.getPret() << " lei" << endl;
	cout << poo.getNrModule() << " module" << endl;
	cout << poo.costMediuPeOra() << " lei pe ora" << endl;
	cout << "Urmatorul ID: " << Curs::getContor() << endl;
	return 0;
}

