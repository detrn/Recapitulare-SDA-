#include <stdlib.h>
#include <stdio.h>
#define NR_OBIECTE 5
#define G_MAX 80

typedef struct{
  int valoare,greutate,raport;
}obiect;
obiect faObiect(int val, int gr){
  obiect ob;
  ob.valoare=val;ob.greutate=gr; 
  ob.raport=(float)val/gr;
  return ob;
}
void swap(int* a, int* b){
  int aux=*a;
  *a=*b;
  *b=aux;
}
void sorteaza(obiect* arr, int nr_obiecte,obiect* copie){
  for(int i = 0 ; i < nr_obiecte; i++){
    copie[i]=arr[i];
  }
  int i = 0; 
  while (i < nr_obiecte){
    j=i;
    while(j>0 && arr[j-1].raport > arr[j].raport){
      swap(&copie[j],&copie[j-1]);
      j--;
    }
    i++;
  }
}
//alegem solutia compusa din cele mai multe pietre
void knapsack(){
  int obiecte_selectate=0,int tablou_indexi[NR_OBIECTE];
   for(int i = 0 ; i < NR_OBIECTE; i++){
    if(copie[i].greutate + greutate_actuala < G_MAX){
      val_max+=copie[i].valoare;
    }
  }
}


int main(){
  obiect ob1=faObiect(20,30),ob2=faObiect(13,12),ob3=faObiect(20,5),ob4=faObiect(5,25),ob5=faObiect(50,40);
  obiect pietre[NR_OBIECTE]={ob1,ob2,ob3,ob4,ob5};
  obiect copie[NR_OBIECTE]={0};
  sorteaza(arr,NR_OBIECTE,copie);
  int val_max=0, greutate_actuala=0;
  return 0;
}
