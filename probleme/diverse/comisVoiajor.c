#include <stdlib.h>
#include <stdio.h>
#define NR_NODURI 5
#define INF 10000
int graf[NR_NODURI][NR_NODURI] = {
    {0, 10, 15, 20, 8},
    {10, 0, 35, 25, 12},
    {15, 35, 0, 30, 18},
    {20, 25, 30, 0, 22},
    {8, 12, 18, 22, 0}
};
int vizitat[NR_NODURI]={0};
int cost_actual=0,cost_max=INF, sol_act[NR_NODURI]={0},sol[NR_NODURI]={0}; 
void dfs(int nod, int nivel){
  if(nivel == NR_NODURI -1 && graf[nod][0]){
    if(cost_actual + graf[nod][0] < cost_max){
      cost_max=cost_actual;
      for(int i  = 0 ; i < NR_NODURI; i++){
        sol[i]=sol_act[i];
      }
    }
    return; 
  }
  for(int i = 0 ; i < NR_NODURI; i++){
    if(graf[nod][i] && !vizitat[i] ){
      vizitat[i]=1;
      sol_act[nivel]=i;
      cost_actual+=graf[nod][i];
      dfs(i, nivel+1);
      vizitat[i]=0;
      cost_actual-=graf[nod][i];
    }
  }
}


int main(){
  sol[0]=0; vizitat[0]=1;
  dfs(0,1);
  for(int i = 0 ; i < NR_NODURI; i++){
    printf("%i ", sol[i]);
  }
  printf("\n%i",cost_max);
  return 0; 
}
