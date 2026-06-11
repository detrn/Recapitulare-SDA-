//5.Se cer toate solutiile de asezare in linie a m caini si n pisici astfel incat 
//sa nu existe o pisica intre doi cainii

#include <stdio.h>
#define MARIME_MAX 100

int solutie[MARIME_MAX]={0};
int solutie_actuala[MARIME_MAX]={0};
int valid(int curent){
  if(curent>=2){
    if(solutie_actuala[curent-2] == 2 && solutie_actuala[curent-1] == 1 && solutie_actuala[curent] == 2 ) return 0;
  }
  return 1; 
}
void bk(int curent, int pisici, int caini, int n){
  if(curent == n){
    for(int i = 0 ; i < n ; i++)
      printf("%d ", solutie_actuala[i]);
    printf("\n");
    return;
  }
  if(pisici > 0){
    solutie_actuala[curent]=1;
    if(valid(curent)){
      bk(curent+1, pisici - 1 , caini,n);
    }
  }
  if(caini>0){
    solutie_actuala[curent]=2;
    if(valid(curent)){
      bk(curent + 1 , pisici, caini - 1,n);
    }
  }
}  

int main(){

  int caini,pisici;
  printf("Introdu numarul de catei si de mate:\n");
  scanf("%d %d",&caini,&pisici);
  int marime_tablou=caini+pisici;
  bk(0, pisici, caini, marime_tablou);
  return 0;
}
