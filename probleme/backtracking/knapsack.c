#include <stdlib.h>
#include <stdio.h>
#define NR_MAX 15
int obiecte[NR_MAX][2]={
  {15,4},{25,3},{12,5},{23,6}
};
int G_MAX =12;
int solutie[NR_MAX]={0};
int solutie_actuala[NR_MAX]={0};
int val_max=-1;
int luat[NR_MAX]={0};
void bk(int index,int greutateCurenta, int val_curenta,int nr_obiecte ){
  if(index ==nr_obiecte){
    if(greutateCurenta <=G_MAX && val_curenta >val_max){
      val_max = val_curenta;
      for(int i = 0 ; i < nr_obiecte ; i++)
        solutie[i]=solutie_actuala[i];
    }
    return;
  }
  solutie_actuala[index]=0;
  bk(index + 1, greutateCurenta,val_curenta,nr_obiecte);
  if(greutateCurenta + obiecte[index][1] <= G_MAX){
    solutie_actuala[index]=1;
    bk(index+1,greutateCurenta + obiecte[index][1],val_curenta +obiecte[index][0], nr_obiecte);
  }
}
int main(){
  bk(0,0,0,4);
  printf("%d\n ",val_max);
  for(int i = 0 ; i < 4; i++){
    printf("%d ",solutie[i]);
  }
  return 0;

}
