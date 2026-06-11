//constructia unui arbore binar din noduri 
//arbore binar oarecare, de cautare si arbore heap (min heap)
#include <stdio.h>
#include <stdlib.h>

typedef struct nod{
  int valoare;
  struct nod *st, *dr;
}nod;
//arbore oarecare, fara reguli (practic o linie intr o directie)
//nu se foloseste in practica mai niciodata, strict educativ
nod* creazaArboreOarecare(int arr[], int *i, int capacitate){
  if(*i >= capacitate){
    return NULL;
  }
  nod* root=malloc(sizeof(nod));
  root->valoare=arr[*i];
  (*i)++;
  root->st=creazaArboreOarecare(arr,i,capacitate);
  root->dr=creazaArboreOarecare(arr,i,capacitate);
  return root;
}
//functia pe care trebuie sa o stii pentru crearea unui arbore 
//e arbore binar complet, deci poate fi folosit la heap,
//dar nu si la arbore binar de cautare (acolo se decide in functie de valoare)

nod* creeazaArboreBinarComplet(int arr[],int i, int capacitate){
  if(i>=capacitate) return NULL;
  nod* root=malloc(sizeof(nod));
  root->valoare=arr[i];
  root->st=creeazaArboreBinarComplet(arr,2*i+1,capacitate);
  root->dr=creeazaArboreBinarComplet(arr,2*i+2,capacitate);
  return root;
}
//bst : stanga < radacina ; dreapta > radacina
nod* creeazaArboredeCautate(nod* root,int val){
   if(root == NULL){
    nod* nou=malloc(sizeof(nod));
    nou->valoare=val;
    nou->st=NULL;
    nou->dr=NULL;
    return nou;
  }
  if(val>root->valoare)
    root->dr=creeazaArboredeCautate(root->dr,val);
  else root->st=creeazaArboredeCautate(root->st,val);
  return root;
}
//st - root - dreapta
void inordine(nod* root){
  if(root==NULL)
    return;
  inordine(root->st);
  printf("%d ",root->valoare);
  inordine(root->dr);
}
//preordine root - st - dr 
void preordine(nod* root){
  if(root== NULL) return;
  printf("%d ",root->valoare);
  preordine(root->st);
  preordine(root->dr);
}
//postordine st- dr - root 
void postordine(nod* root){
  if(root==NULL) return;
  postordine(root->st);
  postordine(root->dr);
  printf("%d ", root->valoare);
}
void bfs(nod* root){
  if(root==NULL) return;
  nod* coada[1000]; int prim=0, ultim=0;
  coada[ultim++]=root;
  nod* curent= root;
  while(prim < ultim){
    printf("%d ",coada[prim]->valoare);
    prim++;
    if(curent->st!=NULL) coada[ultim++]=curent->st;
    if(curent->dr!=NULL) coada[ultim++]=curent->dr;
    curent=coada[prim];
  }
}
void swap(int* a, int* b){
  int aux=*a;
  *a=*b;
  *b=aux;
}
//recursiv de sus in jos 
void heapify(nod* node){
  if(node==NULL) return; 
  nod* mini= node; 
  if(node->st!=NULL && mini->valoare > node->st->valoare) mini=node->st;
  if(node->dr!=NULL && node->dr->valoare < mini->valoare) mini=node->dr;
  if(mini!=node){
    swap(&mini->valoare,&node->valoare);
    heapify(mini);
  }
}
//aici se apeleaza heapify de jos in sus ca sa aiba heapul sturcutra corecta 
//e functie min heap !
//se face arborele binar complet, apoi se apeleaza faHeap pe radacina acestuia
//la final o sa fie arbore de minheap 
void faHeap(nod* nod){
  if(nod==NULL) return;
  faHeap(nod->st);
  faHeap(nod->dr);
  heapify(nod);
}
int main(){
  int arr[10]={10,11,2,3,5,13,59,14,21,30};
  int size=10;
  nod* arboreComplet=creeazaArboreBinarComplet(arr,0, size);
  nod*arboreCautare=NULL;
  for(int i = 0 ; i < size; i++){
    arboreCautare=creeazaArboredeCautate(arboreCautare,arr[i]);
  }
  inordine(arboreCautare); 
  return 0;
}
