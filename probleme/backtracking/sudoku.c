#include <stdio.h>
#include <stdlib.h>
typedef struct {
    int x, y; 
}Goluri;
Goluri goluri[82];
int nrGoluri=0;
int gasit=0;
int eValidInPerimetru(int x,int y, int numar,char** tablou){
    for(int i = (x/3)*3; i <(x/3)*3 + 3  ; i++){
        for(int j = (y/3)*3; j <(y/3)*3+3; j++){
            if(tablou[i][j] == numar + '0') return 0;
        }
    }
    for(int i = 0 ; i <9; i++)
        if(tablou[i][y]==numar +'0' || tablou[x][i]==numar + '0') return 0;
        
    return 1;
}
void cautGoluri(char** tablou){
     nrGoluri=0;
     gasit=0;
    for(int i = 0 ; i < 9 ; i++)
        for(int j = 0 ; j < 9 ; j++)
            if(tablou[i][j]=='.')  goluri[nrGoluri++]=(Goluri){i,j};
               
}

void bk(char** tablou, int pos ){
    if(gasit) return;
    if(pos == nrGoluri){
        gasit = 1; 
        return;
    }
    int x=goluri[pos].x;
    int y=goluri[pos].y;
    for(int i = 1 ; i <=9;i++ ){
        if(tablou[x][y]=='.' && eValidInPerimetru(x,y,i,tablou)){
           tablou[x][y]=i+'0';
           bk(tablou,pos+1);
           if(gasit) return; 
           tablou[x][y]='.';
        }
    }
}


void solveSudoku(char** board, int boardSize, int boardColSize) {
    boardSize=9;
    cautGoluri(board);
     bk(board,0);
}

int main(){
char valori[9][9] = {
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'},
    {'.','.','.','.','.','.','.','.','.'}
};
  char **tablou=malloc(sizeof(char*)*9);
  for(int i = 0 ; i < 9;i++){
    tablou[i]=malloc(sizeof(char)*9);
  }
  for(int i = 0 ; i < 9 ; i++){
    for(int j = 0 ; j < 9 ; j++)
      tablou[i][j]=valori[i][j];
  }
  int colSize=9;
  solveSudoku(tablou,9,colSize);
  for(int i =0  ;i < 9; i++){
    for(int j =  0; j < 9 ;j++){
      printf("%c ", tablou[i][j]);
    }
    printf("\n");
  }
  for(int i = 0 ; i < 9 ; i++)
    free(tablou[i]);
  free(tablou);
}
