#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
using namespace std;

class Incarcator{
    private:
    static int nrIncarcatoare;
    int putereIncarcare;
    float pret;
    char*producator;

    public:
    //constructor fara parametrii
    Incarcator(){
        this->putereIncarcare=50;
        this->pret= 100;
        this->producator= new char[strlen("Apple")+1];
        strcpy(this->producator, "Apple");
        nrIncarcatoare++;
    }
    //constructor cu parametrii
    Incarcator(int putereIncarcare, float pret, const char*producator){
        if(putereIncarcare>0){
            this->putereIncarcare= putereIncarcare;
        }
        else{
            this->putereIncarcare=50;
        }
        if(pret>0){
            this->pret=pret;
        }
        else{
            this->pret=100;
        }
        if(producator != NULL && strlen(producator)>0){
            this->producator=new char[strlen(producator)+1];
            strcpy(this->producator, producator);
        }
        else{
        this->producator = new char[strlen("necunoscut")+1];
        strcpy(this->producator, "necunoscut");
        }
        nrIncarcatoare++;

    }
    //constructor de copiere
    Incarcator(const Incarcator&i){
        this->putereIncarcare=i.putereIncarcare;
        this->pret=i.pret;
        this->producator= new char[strlen(producator)+1];
        strcpy(this->producator, i.producator);
        nrIncarcatoare++;
    }
    //destructor
    ~Incarcator(){
        delete[] this->producator;
    }
    //getteri si setteri pt pret
    float getPret(){
        return this->pret;
    }
    void setPret(float pret){
        if(pret>0){
            this->pret=pret;
        }
    }
    //getteri si setteri pt putere incarcare
    float getPutereIncarcare(){
        return this->putereIncarcare;
    }
    void setPutereIncarcare(int putereIncarcare){
        if(putereIncarcare > 0){
            this->putereIncarcare = putereIncarcare;
        }
    }
    //supraicarcare operator =
    Incarcator& operator=(const Incarcator&i){
        if(this != &i){ //evitarea autoatribuirii
            if(this->producator!=NULL){
                delete[] this->producator;
            }
            this->producator= new char[strlen(i.producator)+1];
            strcpy(this->producator,i.producator);
            this->putereIncarcare= i.putereIncarcare;
            this->pret= i.pret;
        }
        return *this;
    }
    // supraincarcare operator <<
    friend ostream& operator<<(ostream& out, const Incarcator&i){
        out << i.nrIncarcatoare << "; "
            << i.putereIncarcare << ": "
            << i.pret << "; "
            << i.producator;
        return out;
    }
    //metoda getPretFinal
    float getPretFinal(int tva){
        return this->pret +this->pret*tva/100;
    }
    //operator de cast implicit
    operator int(){
        return this->putereIncarcare;
    }
    //operator >
    bool operator>(const Incarcator &i){
        return this->pret >i.pret;
    }

};

int main(){
    Incarcator p1;//apelare constructor fara parametrii
    Incarcator p2(65,150,"samsung");//apelare constructor cu parametrii
    Incarcator p3(p2);//apelare constructor de copiere
    p3.setPret(200);//setteri pret
    cout<<p3.getPret()<<endl;//getteri pret
    p3.setPutereIncarcare(70);
    cout<<p3.getPutereIncarcare()<<endl;
    p1=p2;//apelare operator = 
    cout << p1 << endl;
    cout << p2 <<endl;//apelare operator <<
    int tva=20;
    float pretFinal=p2.getPretFinal(tva);
    cout<<"pret final: "<<pretFinal<<endl;//apelare getPretFinal
    int putere = p2;
    cout << putere << endl;// cast
    if(p3 > p2){
        cout << "p3 este mai scump decat p2";
    }
    else {

    cout << "p3 este mai ieftin sau are acelasi pret";
    }//operator >

    return 0;
}
