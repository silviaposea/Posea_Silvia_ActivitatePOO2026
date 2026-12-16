#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

class Concert{
    private:
        char* artist;
        int nrBilete;
        float pret;
    public:
        Concert(){
            this->artist= new char[strlen("Don Toliver")+1];
            strcpy(this->artist, "Don Toliver");
            this->nrBilete=1000;
            this->pret=599;
        }
        Concert(const char*artist, int nrBilete, float pret){
            if(this->artist != NULL&&strlen(artist)>0){
                this->artist=new char[strlen(artist)+1];
                strcpy(this->artist, artist);
            }
            if(nrBilete>0){
                this->nrBilete=nrBilete;
            }
            if(pret){
                this->pret=pret;
            }
        }
        //constructor copiere
        Concert(const Concert&c){
            this->artist=new char[strlen(c.artist)+1];
            strcpy(this->artist,c.artist);
            this->nrBilete=c.nrBilete;
            this->pret=c.pret;
        }
        //supraincarcare operator=
        Concert& operator=(const Concert&c){
            if(this != &c){
                if(this->artist != NULL){
                    delete []this->artist;
                }
                this->artist=new char[strlen(c.artist)+1];
                strcpy(this->artist, c.artist);
                this->nrBilete=c.nrBilete;
                this->pret=c.pret;
            }
            return *this;
        }
        Concert& operator+(int bilete){
            Concert result= *this;
            result.nrBilete=this->nrBilete+bilete;
            return result;
        }
        friend ostream& operator<<(ostream& out,const Concert&c){
            out<<c.artist<<"; ";
            out<<c.nrBilete<<"; ";
            out<<c.pret;
            return out;
        }
        //operator de cast explicit
        explicit operator float()const{
            return this->nrBilete* this->pret;
        }
        //operator de cast implicit
        operator int()const{
            return this->nrBilete;
        }
        friend ofstream& operator<<(ofstream&f, const Concert&c){
            f<<c.artist<<"; ";
            f<<c.nrBilete<<"; ";
            f<<c.pret;
            return f;
        }
        int getNrBilete()const{
            return this->nrBilete;
        }
        int getPret() const{
            return this->pret;
        }
        void setNrBilete( int nrBilete){
            if(nrBilete > 0){
                this->nrBilete= nrBilete;
            }
        }
        void setPret( int pret){
            if(pret> 0){
                this->pret=pret;
            }
        }

};

//mostenire
class ConcertCaritabil : public Concert{
    private:
        float procentDonat;
    public:
        ConcertCaritabil():Concert(){
            this->procentDonat=50;
        }
        ConcertCaritabil(const char*artist,int nrBilete, float pret, float procentDonat) : Concert(artist, nrBilete, pret){
            if(procentDonat>0){
                this->procentDonat=procentDonat;
            }
        }
        ConcertCaritabil(const ConcertCaritabil&cc) : Concert(cc){
            this->procentDonat=cc.procentDonat;
        }
        ConcertCaritabil& operator=(const ConcertCaritabil&cc){
            if(this != &cc){
                Concert ::operator=(cc);
                this->procentDonat=cc.procentDonat;
            }
        }
        float sumaDonata() const{
            return ((this->getNrBilete() * this->getPret() )* (this->procentDonat/100));
        }

};

int main(){
    Concert c1;
    Concert c2("Travis Scott",1299,700);
    Concert c3(c2);
    c3=c1;
    Concert c4=c1+50;
    cout<<c1<<endl;
    cout<<c2<<endl;
    cout<<c3<<endl;
    cout<<c4<<endl;
    cout<<(float)c2<<endl;
    ofstream f("concert.txt");
    f<<c3;
    f.close();
    cout<<c3.getNrBilete()<<endl;
    c3.setNrBilete(299);
    cout<<c3.getPret()<<endl;
    c3.setPret(400);
    int bilete=c1;
    ConcertCaritabil cc1;
    ConcertCaritabil cc2("Drake",1500, 600, 50);
    ConcertCaritabil cc3(cc2);
    cc3=cc1;
    cout<<cc3.sumaDonata()<<endl;
    return 0;
}