#include <stdlib.h>
#include <stdio.h>

typedef struct nod{
  int valoare;
  struct nod* prev, *urm; 
}nod;

nod* prim=NULL, *ultim=NULL;

void insereazaLaCapat(int val){
  nod* ob=malloc(sizeof(nod));
  ob->valoare=val;
  ob->urm=NULL;
  if(ultim){ //lista nu este goala
    ultim->urm=ob;
    ob->prev= ultim;
    ultim=ob;
  }//lista este goala, deci adaugam primul element aici 
  else{
    ultim=ob; 
    prim=ob;
    ob->prev=NULL; 
  }
}
void inserareLaInceput(int val){
  nod* ob=malloc(sizeof(nod));
  ob->valoare=val;
  ob->prev=NULL;
  if(prim){ //coada nu este goala
    ob->urm=prim; 
    prim->prev=ob;
    prim=ob;
  }
  else{ //lista este goala,deci ne ocupat de tot 
    prim=ob;
    ultim=ob;
    ultim->urm=NULL;
    prim->prev=NULL;
  }
}
//2 din 5
//mai raman 3 : stergerea la inceput, la final si parcurgerea 
void stergeInceput(){
  nod* aux=prim;
  if(prim){ //lista nu este goala
    // prim -> prim-> urm 
    // prim <- prim->urm->prev  
    prim = prim->urm; 
    prim->prev=NULL;
  }
  if(prim == ultim){
      prim=ultim=NULL;
  }
  else{
    return; //e gol deci ce mai facem?
  }
  free(aux); //pentru memory leak
}
//3 din 5 mai raman sterge la final si parcurge 
void stergeFinal(){
   if(!ultim){ //daca ultimul e null n avem ce sa facem 
    return;
  }
  nod* aux = ultim;
  if(prim == ultim){
    //avem doar un element in lista, deci ne ocupam si de inceput si de final 
    prim=ultim=NULL;
  }
  else{
    ultim=ultim->prev;
    ultim->urm=NULL;
  }
  free(aux);
}
void parcurge(){
  if(prim == NULL) return;
  nod* p=prim;
  while(p){
    printf("%d ",p->valoare);
    p=p->urm;
  }
}
//5 din 5 pentru parcurgerea pe o coada dubla inlantuita 
int main(){

  return 0;
}
