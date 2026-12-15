#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;

class Bicicleta{
    private:
        static int nrBiciclete;
        char*model;
        int nrPinioane;
        float pret;
    public:
        Bicicleta(){
            nrBiciclete++;
            this->model= new char[strlen("cube c68x")+1];
            strcpy(this->model, "cube c68x");
            this->nrPinioane=12;
            this->pret= 9999;
        }
        Bicicleta(char*model,int nrPinioane,float pret){
            nrBiciclete++;
            if(this->model != NULL && strlen(model) > 0){
                this->model= new char[strlen(model)+1];
                strcpy(this->model, model);
            }
            else{
                this->model= new char[strlen("City Bike")+1];
                strcpy(this->model, "City Bike");
            }
            if(nrPinioane > 0){
                this->nrPinioane=nrPinioane;
            }
            if(pret >= 0){
                this->pret= pret;
            }
        }
        Bicicleta(const Bicicleta& b){
            nrBiciclete++;
            this->model = new char[strlen(b.model)+1];
            strcpy(this->model,b.model);
            this->nrPinioane=b.nrPinioane;
            this->pret=b.pret;
        }
        ~Bicicleta(){
            delete []this->model;
        }

        //getteri si setteri
        int getNrPinioane(){
            return this->nrPinioane;
        }
        void setNrPinioane(int nrPinioane){
            if(nrPinioane > 0){
                this->nrPinioane=nrPinioane;
            }
        }
        int getPret(){
            this->pret;
        }
        void setPret(float pret){
            if(pret > 0){
                this->pret = pret;
            }
        }
        Bicicleta& operator=(const Bicicleta& b){
            if(this != &b){
                if(this->model != NULL){
                    this->model = new char[strlen(b.model)+1];
                    strcpy(this->model,b.model);
                }
                    this->nrPinioane=b.nrPinioane;
                    this->pret=b.pret;
                
            }
            return *this;
        }
        //operator << la consola
        friend ostream& operator<<(ostream& out, const Bicicleta &b){
            out<<b.nrBiciclete<<"; ";
            out<<b.model<<"; ";
            out<<b.nrPinioane<<"; ";
            out<<b.pret<<"; ";
            return out;
        }
    //operator cast la implicit
        operator int() const{
            return this->nrPinioane;
        }
    //comparam preturile <
        bool operator<(const Bicicleta&b){
            return this->pret < b.pret;
        }
    //operator << la fisier
        friend ofstream& operator<<(ofstream& f, const Bicicleta& b){
            f<<b.model<<"; ";
            f<<b.nrPinioane<<"; ";
            f<<b.pret<<"; ";
            return f;
        }
};

//mostenire
class BicicletaElectrica : public Bicicleta{
    private:
        int autonomie;
        int putereBaterie;
    public:
        BicicletaElectrica() : Bicicleta(){
            this->autonomie=50;
            this->putereBaterie=10;
        }
        BicicletaElectrica(char*model,int nrPinioane, float pret,int autonomie, int putereBaterie) : Bicicleta(model,nrPinioane,pret)

};



int main()
{
    Bicicleta b1;//constructor implicit
    Bicicleta b2("Trek",11,8999);//constructor cu parametrii
    Bicicleta b3(b2);//constructor de copiere
    cout<<b3.getNrPinioane()<<endl;//getteri
    b3.setNrPinioane(11);//setteri
    cout<<b3.getPret()<<endl;
    b3.setPret(2999);
    return 0;
}