#include <stdlib.h>
#include <stdio.h>
#define NR_MAX 15 
#define INF 99999
int parinte[NR_MAX];
int vizitat[NR_MAX];

int graf[NR_MAX][NR_MAX] = {
    {0,   3,  INF,  1,  INF, INF}, 
    {3,   0,   1,   3,  INF, INF}, 
   {INF,  1,   0,   1,   5,   4 }, 
    {1,   3,   1,   0,   6,  INF}, 
   {INF, INF,  5,   6,   0,   2 }, 
   {INF, INF,  4,  INF,  2,   0 }  
};
void init(int n,int sursa ){
  for(int i = 0 ; i < n ; i++){
    parinte[i]=sursa;
    vizitat[i]=0;
  }
}

void prim(int sursa, int n){
  init(n,sursa);
  parinte[sursa]=-1;
  vizitat[sursa]=1;
  for(int k = 0 ; k  < n - 1 ; k++){ //pentru ca plasam cate o muchie per iteratie
    //un arbore are maxim n-1 muchii (ca sa evite ciclurile)
    int min=INF, p=-1;
    for(int i = 0 ; i < n ; i++){ //in forul asta cautam nodul nevizitat care se poate lega de 
      //arbore avand costul minim 
      if(!vizitat[i] && graf[i][parinte[i]] < min){ //parinte[i] reprezinta tatal prin care 
        //se face cel mai ieftin acces la nodul respectiv
        //initial tatal tuturor nodurilor este sursa (evident valoarea e infinit pentru cele 
        //ce nu au legatura direct cu sursa)
        min=graf[i][parinte[i]];
        p=i;
      }
    }
    vizitat[p]=1; //adaugam nodul respecitv in arbore 
    for(int i = 0 ; i < n ; i++){
      if(!vizitat[i] && graf[i][parinte[i]] > graf[i][p]){
        parinte[i]=p;
        //dupa ce am adaugat nodul p in arbore, putem sa accesam si alte noduri 
        //adica acum putem privi si nodurile vecine cu p, nu doar cu sursa 
        //parinte[i] tine minte cel mai convenabil nod pentru acces (deci cel cu care 
        //formeaza muchia minima)
        //astfel, cautam si verificam daca nodul recent adaugat duce spre alegeri mai bune
        //acum in loc de infinit, vom putea avea valori mai mici, deci corecte 
        //forul asta nu adauga nimic in graf, doar actualizeaza valorile astfel incat sa putem selcecta 
        //la al doilea for valoarea corecta (cea mai mica)
      }
    }
  }
  for(int i = 0 ; i < n ; i++){
    if(parinte[i]!=-1 && i!=sursa) printf("%d - %d \n",parinte[i],i);
  }
}
int main(){
  prim(0,6);
  return 0;
}
//respect kendama 
