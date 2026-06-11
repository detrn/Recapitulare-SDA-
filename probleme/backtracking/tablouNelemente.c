//1.Sa se genereze toti vectorii cu n elemente 
//in care sa fie 0 de m ori, 1 de p ori si 2 de q ori.

#include <stdlib.h>
#include <stdio.h>
#define N_MAX 100

int solutie[N_MAX]={0};
int solutie_locala[N_MAX]={0};
void backtrack(int app_m,int app_p, int app_q, int pos, int n, int m,int p, int q){
  if(pos == n ){
    if(app_m == m && app_p == p && app_q == q){
      for(int i = 0 ; i < n; i++){
        solutie[i]=solutie_locala[i];
      }
      for(int i = 0 ; i < n; i++){
        printf("%d ",solutie[i]);
      }
      printf("\n");
    }
    return;
  }
  for(int i = 0 ; i <=2 ; i++){
    solutie_locala[pos]=i;
    int nm=app_m+(i==0);
    int np=app_p+(i==1);
    int nq=app_q+(i==2);
    backtrack(nm,np,nq,pos+1,n,m,p,q);
  }
}

int main(){
  int n,m,p,q;
  scanf("%d %d %d %d", &n,&m,&p,&q);
  backtrack(0,0,0,0,n,m,p,q);
  return 0;

}
