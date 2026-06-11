#include <stdlib.h>
#include <stdio.h>
#define NR_MAX 10
#define min(a,b) ((a)>(b)?((b):(a)))
int graf[NR_MAX][NR_MAX] = {
    {0,16,13,0,0,0,0,0,0,0},
    {0,0,10,12,0,0,0,0,0,0},
    {0,4,0,0,14,0,0,0,0,0},
    {0,0,9,0,0,20,0,0,0,0},
    {0,0,0,7,0,4,0,0,0,0},
    {0,0,0,0,0,0,25,0,0,0},
    {0,0,0,0,0,0,0,0,0,24},
    {0,0,0,0,0,0,0,0,18,0},
    {0,0,0,0,0,0,0,0,0,11},
    {0,0,0,0,0,0,0,0,0,0}
};
int vizitat[NR_MAX]={0};
int mini=999;
int parinte[NR_MAX]={0};
//initializare pentru tablouri
void init(int n){
  for(int i = 0 ; i < n ; i++){
    vizitat[i]=0;
    parinte[i]=-1;
  }
 }
//parcurgere graf -> se face doar drumul 
//se populeaza tabloul de parinti in mod standard pentru a l folosi sa facem drumul 
int dfs(int sursa, int drain,int n){
   vizitat[sursa]=1;
  if(sursa == drain) return 1;
   for(int i = 0 ; i < n ; i++){
    if(graf[sursa][i] && !vizitat[i]){
      parinte[i]=sursa;
      if(dfs(i,drain,n)) return 1;
    }
  }
  return 0;
}
//calculam minimul din parinti
//pornim de la ultimul nod din parinte: facem un auxiliar (j) si apoi calculam sa vedem daca de la 
//nodul j la i avem flux mai mic decat minimul (calculam bottleneckul)
//se foloseste tabloul de parinti pentru a reconstui drumul si a calcula minimul (flux)
int flux(int sursa,int drain){
  int flux = 999;
  for(int i = drain; i!=sursa;i=parinte[i]){
    int j = parinte[i];
    if(graf[j][i] < flux) flux = graf[j][i];
  }
  return flux;
}
//modificam valorile din graf astfel incat sa mearga dfsul cum trebuie 
//flux e calculat la pasul anterior cum s ar zice 
//modificam graficul cu fluxul minim (pentru a face capacitatile reziduale)
void modifGf(int sursa, int drain, int n, int flux){
  for(int i = drain; i!=sursa; i=parinte[i]){
    int j = parinte[i];
    graf[j][i]-=flux;
    graf[i][j]+=flux;
  }
}
//se combina toate functiile:
//verficam daca mai exista drum posibil de la sursa la drain (in acelasi timp se populeaza
//tabloul de parinti)
//calculam bottleneckul (adica fluxul maxim pe care l putem transporta pe drumul construit din parinti)
//modificam graficul pentru a mentine continuitatea 
int fordaFulk(int sursa, int drain,int n){
  int fluxTot=0;
  init(n);
  while(1){
    init(n);
    if(!dfs(sursa,drain,n)) break; // aici se populeaza parintii
    int fluxCalc=flux(sursa,drain); // calculam fluxul minim de aici 
    modifGf(sursa,drain,n,fluxCalc);
    fluxTot+=fluxCalc;
  }
  return fluxTot;
}

int main(){
  printf("%d ", fordaFulk(0,9,10));

  return 0;
}
