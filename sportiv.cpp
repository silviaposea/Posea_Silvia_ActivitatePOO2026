#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;

class Sportiv{
    private:
        static int nrSportivi;
        char* nume;
        int varsta;
        float bursa;
    public:
        Sportiv(){
            nrSportivi++;
            this->nume= new char[strlen("Posea")+1];
            strcpy(this->nume,"Posea");
            this->varsta=20;
            this->bursa=2000;
        }
        Sportiv(const char* nume, int varsta, float bursa){
            nrSportivi++;
            if(this->nume != NULL && strlen(nume) > 0){
                this->nume= new char[strlen(nume)+1];
                strcpy(this->nume, nume);
            }
            if(varsta > 5){
                this->varsta = varsta;
            }
            if(bursa > 0){
                this->bursa = bursa;
            }
        }
        Sportiv(const Sportiv& s){
            nrSportivi++;
            this->nume = new char[strlen(s.nume)+1];
            strcpy(this->nume, s.nume);
            this->varsta=s.varsta;
            this->bursa=s.bursa;
        }
        int getVarsta() const{
            return this->varsta;
        }
        void setVarsta(int varsta){
            if(varsta > 14){
                this->varsta= varsta;
            }
        }
        float getBursa(){
            return this->bursa;
        }
        void setBursa(float bursa){
            if(bursa > 0){
                this->bursa= bursa;
            }
        }
        Sportiv& operator=(const Sportiv& s){
            if(this != &s){
                if(this->nume != NULL){
                    delete []this->nume;
                }
                this->nume = new char[strlen(s.nume)+1];
                strcpy(this->nume, s.nume);
                this->varsta = s.varsta;
                this->bursa = s.bursa;
            }
            return*this;
        }
        ~Sportiv(){
            delete[] this->nume;
        }
        friend ostream& operator<<(ostream& out, const Sportiv& s){
            out << s.nrSportivi << "; ";
            out << s.nume << "; ";
            out << s.varsta <<"; ";
            out << s.bursa <<"; ";
            return out;
        }



};

//mostenire
class SportivPerformanta : public Sportiv{
    private:
        int nrMedaliiAur;
        float premiu;
    public:
    //constructor implicit
        SportivPerformanta() : Sportiv(){
            this->nrMedaliiAur=4;
            this->premiu= 1500;
        }
    //constructor cu parametrii
        SportivPerformanta(const char*nume, int varsta, float bursa, int nrMedaliiAur, float premiu) : Sportiv(nume,varsta,bursa){
            if(nrMedaliiAur > 0){
                this->nrMedaliiAur = nrMedaliiAur;
            }
            if(premiu > 0){
                this->premiu= premiu;
            }
        }
    //constructor copiere
    /*prin : Sportiv() apelam constructorul clasei parinte inainte de 
    executarea corpului constructorului copil*/
        SportivPerformanta(const SportivPerformanta& sp) : Sportiv(sp){
            this->nrMedaliiAur=sp.nrMedaliiAur;
            this->premiu=sp.premiu;
        }
    //operator =
        SportivPerformanta& operator=(const SportivPerformanta& sp){
            if(this != &sp){
                Sportiv :: operator=(sp);//::operator de rezolutie
                //:: permite sa precizezi carei clase ii apartine un atribut sau o metoda
                this->nrMedaliiAur= sp.nrMedaliiAur;
                this->premiu=sp.premiu;
            }
            return *this;

        }
        // operator << afisare consola
        friend ostream& operator<<(ostream& out, const SportivPerformanta& sp){
            out << (const Sportiv)sp << "; ";
            out << sp.nrMedaliiAur << "; ";
            out << sp.premiu;
            return out;
        }



};

int main(){
    Sportiv s1;
    Sportiv s2("popescu",21,1999);
    Sportiv s3(s2);
    cout << s3.getVarsta() << endl; //getter-returneaza valoarea
    s3.setVarsta(21);
    cout << s3.getBursa() << endl;
    s3.setBursa(2999);
    s1=s2;//operator=

    //clasa copil
    SportivPerformanta sp1;//constructor implicit
    SportivPerformanta sp2("popescu", 21, 1999, 5, 500);//constructor cu parametrii
    SportivPerformanta sp3(sp2);//constructor copiere
    sp1 = sp2; //operator =
    //operator <<
    cout<< sp1 << endl;
    cout<< sp2 << endl;
    cout<< sp3 << endl;
    return 0;

}