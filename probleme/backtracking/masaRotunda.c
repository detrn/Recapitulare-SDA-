//4.La o masa rotunda sunt n persoane de diverse nationalitati, pentru fiecare persoana precizandu-se doui
//limbi straine cunoscute de ea. Se cere sa ajutati organizatorii mesei rotunde Sa se aranjeze persoanele 
//astfel incat fiecare sa poata conversa atat cu cea din stanga cat si cu cea din dreapta
#include <stdio.h>
#define PERS_MAX 100

int persoane[PERS_MAX][2]={0};
int solutie[PERS_MAX]={0};
int sol_act[PERS_MAX]={0};
int vizitat[PERS_MAX]={0};
int compatibil(int a,int b){
   return persoane[a][0] == persoane[b][0] ||
           persoane[a][0] == persoane[b][1] ||
           persoane[a][1] == persoane[b][0] ||
           persoane[a][1] == persoane[b][1];
}
void bk(int pers, int plecare,int nr_pers){
  if(pers == nr_pers && compatibil(sol_act[nr_pers-1],sol_act[0])){
    for(int i = 0  ; i < nr_pers; i++)
      solutie[i]=sol_act[i];
    for(int i = 0; i < nr_pers; i++)
      printf("%d ",solutie[i]);
    printf("\n");
    return;
  }
  for(int i = 0 ; i < nr_pers; i++){ 
    if(!vizitat[i] && compatibil(plecare,i)){
        sol_act[pers]=i;
        vizitat[i]=1;
        bk(pers+1,i,nr_pers);
        sol_act[pers]=0;
        vizitat[i]=0;
      }
    }
}


int main(){
  int nr_persoane;
  scanf("%d",&nr_persoane);
  for(int i = 0 ; i < nr_persoane; i++)
    scanf("%d %d",&persoane[i][0],&persoane[i][1]);
  bk(0,0,nr_persoane);


  return 0;

}
