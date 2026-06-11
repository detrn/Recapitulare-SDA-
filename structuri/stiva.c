#include <stdlib.h>
#include <stdio.h>

typedef struct nod{
  int val;
  struct nod* urm;
}nod;

nod* varf=NULL;
void push(int val){
  nod* aux = malloc(sizeof(nod));
  //IMPORTANT:
  //stiva functioneaza de sus in jos cum s ar zice 
  //varf e utlimul element adaugat, deci la inceput este baza 
  //SA NU SE VIZUALIZEZE CA SI O COADA. E COMPLET DIFERIT 
  //Vizualizeaza de sus in jos si devine intuitiv
  aux->val=val; //punem valoarea in nod 
  //acum trebuie sa facem legaturile; e mai usor decat la coada 
  aux->urm = varf; //nu ne intereseaza daca varf e null; daca e null inseamna ca nu mai avem nici urm 
  //varf devine aux, adica pastram ultimul element usor de accesat
  varf=aux; 
  //la final relatia functioneaza perfect
}
void pop(){ //pop evident da ultimul nod afara 
  if(!varf){ //daca varf e null stiva este goala, deci sanatate
    return;
  } 
  else{
    nod* aux = varf; 
    varf=varf->urm;
    free(aux);
  }
}
void parcurge(){
  nod* p = varf; 
  while(p){
    printf("%d ",p->val);
    p=p->urm;
  }
}


int main(){
  return 0;
}
