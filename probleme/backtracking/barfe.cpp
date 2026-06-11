#include <iostream>
using namespace std;

#define nr 5

int graf[nr][nr] = {
    {0, 1, 1, 0, 0},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 0, 1},
    {0, 1, 0, 0, 1},
    {0, 0, 1, 1, 0}
};

class nod {
public:
    nod* prev=nullptr, *next=nullptr;
    int valoare=0;
    nod(int val) {
        valoare=val;
    }
};

class lista {
public:
    nod* cap=nullptr;
    int dim=0;
    void adauga(nod* adaugat) {
        if (!adaugat) return;
        if (cap==nullptr) {
            cap=adaugat;
            adaugat->prev=nullptr;
            adaugat->next=nullptr;
        }
        else {
            adaugat->next=cap;
            cap->prev=adaugat;
            cap=adaugat;
            adaugat->prev=nullptr;
        }
        dim++;
    }
    void elimina() {
        if (dim<=0 || cap==nullptr) return;
        if (cap->next==nullptr) {
            cap=nullptr;
        } else {
            nod* prev=cap->next;
            cap=prev;
            cap->prev=nullptr;
        }
        dim--;
    }
};

lista copii[nr];
bool vizitat[nr];

void construiesteArbore(int nod_) {
    vizitat[nod_]=true;
    for(int i=0;i<nr;i++) {
        if(graf[nod_][i]!=0 && !vizitat[i]) {
            nod* barfa=new nod(i);
            copii[nod_].adauga(barfa);
            construiesteArbore(i);
        }
    }
}

void postordine(int nod_) {
    nod* aux=copii[nod_].cap;
    cout<<"Postordine\n";
    while(aux!=nullptr) {
        postordine(aux->valoare);
        cout<<"Nod "<<aux->valoare<<" "<<nod_<<endl;
        aux=aux->next;
    }
}

void preordine(int nod_) {
    nod* aux=copii[nod_].cap;
    cout<<"Preordine\n";
    while(aux!=nullptr) {
        cout<<"Nod "<<nod_<<" "<<aux->valoare<<endl;
        preordine(aux->valoare);
        aux=aux->next;
    }
}

int main() {
    for(int i=0;i<nr;i++) vizitat[i]=false;
    construiesteArbore(0);
    postordine(0);
    cout<<endl;
    preordine(0);
    return 0;
}