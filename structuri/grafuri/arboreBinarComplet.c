#include <stdlib.h>
#include <stdio.h>

typedef struct nod{
  int val;
  struct nod* st, *dr;
}nod; 

void swap(int* a,int* b){
  int aux=*a;
  *a=*b;
  *b=aux;
}
nod* faArboreComplet(int arr[], int n, int i){
  if( i >= n ) return NULL; 
  nod* root = malloc(sizeof(nod));
  root->val = arr[i];
  root->st=faArboreComplet(arr,n,2*i+1); //se va face complet, deoarece de la inceput stim ca unele pozitii 
  //vor fi date spre stanga, iar altele spre dreapta 
  //de aceea nici n avem nevoie sa retinem valorile global pentru i, caci nu sunt impartite 
  root->dr=faArboreComplet(arr,n,2*i+2);
  return root; 
}
//heapify top down, adica le rezolvam de sus in jos 
//problema e ca se gestioneaza o singura directie, adica ori stanga ori dreapta, deci nu e convenabil 
void heapify(nod* nod_){
  if(!nod_) return; 
  nod* min = nod_;
  if(nod_->st && nod_->st->val < min->val) min = nod_->st;
  if(nod_->dr && nod_->dr->val < min->val) min = nod_->dr;
  if(min!=nod_){
    swap(&min->val, &nod_->val);
    heapify(min);
  }
}
void buildHeap(nod* root){
  if(!root) return;
  //nu folosim heapify, deoarece ar face exact ceea ce am incercat sa prevenim prin functia asta,
  //adica ce am scris mai sus 
  //folosim buildHeap ca sa mergem de jos in sus folosind stiva de apeluri recursive, astfel suntem siguri 
  //ca heapul este corect implementant 
  buildHeap(root->st);
  buildHeap(root->dr);
  heapify(root);
}
nod* arboreCautare(nod* root, int x){
  //ne gandim la faptul ca trebuie sa verificam toate nodurile ca sa fim siguri, deci nu se verifica doar 
  //primul nivel, ci toate, altfel nu se mai pastreaza proprietatea 
  //importat: procesam o valoare per apel initial, deci nu folosim arr, sau alti parametri 
  //strict valoare si root. de restul de ocupam in alta functie sau separat in main/implementare 
  if(root == NULL){
    //daca radacina e goala inseamna ca trebuie sa punem valoarea in arbore, nu sa returnam null direct 
    nod *nou = malloc(sizeof(nod));
    nou->val=x; 
    nou->st=nou->dr=NULL;
    return nou; 
    //astfel avem nodul pe care am vrut sa l adaugam fara sa facem excluderi din prima 
  }
  //daca nu e null putem adauga ceea ce dorim in arbore 
  //veriricam daca noul nod trebuie pus in dreapta sau stanga si l comparam cu valoarea locala 
  //important e ca nu tine de nivelul local, ci de ultimul 
  //daca se construieste asa e garantat sa se mentina proprietatea de arbore de cautare 
  if(root->val > x) root->st=arboreCautare(root->st,x);
  if(root->val < x) root->dr=arboreCautare(root->dr,x);
  return root; 
}
  //facem arborele si trebuie sa returneze ceva ca altfel n avem cum sa l accesam (De fapt merge, dar e mai simplu si curat asa)
//facem o radacina sa fim siguri ca merge inainte
//functia de sus returneaza un pointer la nod, deci trebuie sa stocam asta intr o variabila si sa mergem inainte cu ea 

nod* faArboreCautate(int arr[], int n){
  nod* root=NULL;
  //pornim din root si cum am scris mai sus apelam pentru fiecare iteratie
  for(int i = 0 ; i < n ; i++)
    root=arboreCautare(root,arr[i]);
  //
  return root;
}

