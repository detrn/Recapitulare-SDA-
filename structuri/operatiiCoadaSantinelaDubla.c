#include <stdlib.h>
#include <stdio.h>

//coada simpla inlantuita, doar urm 
typedef struct nod{
  int valoare;
  struct nod* urm;
}nod;

nod* prim=NULL, *ultim=NULL, *s,*t;
s=malloc(sizeof(nod)); t=malloc(sizeof(nod));
s->urm=prim;t->prev=ultim;
//avem tot cinci operatii ca si la cea doubla inlantuita 
void adaugaLaInceput(int val){
  nod* ob= malloc(sizeof(nod));
  ob->valoare=val;
  ob->urm=s->urm;
  s->urm=ob;
  //la asta cu doua santinele sanatate null ca nu mai avem treaba cu ele 
}
//mai avem patru operatii 
void adaugaLaFinal(int val){
  nod* ob=malloc(sizeof(nod));
  ob->valoare=val;
  ob->urm=t;
  nod* p=s;
  while(p->urm!=t){
    p=p->urm;
  }
  p->urm=ob;
 }
//acum stergerile 
void stergeLaInceput(){
  nod* p = s->urm;
  if(s==t) return;
  s->urm=p->urm;
  free(p);
  //adica am s -> ceva -> t 
  //dar in cel mai rau caz am s-> t->null
  //deci daca fac un pointer de p = s->urm acesta in cel mai rau caz pointeaza spre t
  //apoi s->urm = p->urm 
  //merge deoarece lista n are cum sa fie goala ca iesea deja la returnul de mai sus 
}

int main(){

  return 0;
}
