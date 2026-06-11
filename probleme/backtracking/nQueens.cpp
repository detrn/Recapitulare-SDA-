/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
#include <stdlib.h>
bool eValid(int x,int y, int n,char arr[][n]){
    for(int i = 0 ; i < x ;i ++){
        if(arr[i][y]=='Q') return false;
    }
    for(int i=x-1, j=y+1; i>=0 && j <n;i--,j++){
        if(arr[i][j]=='Q') return false;
    }
    for(int i=x-1, j=y-1;i>=0 && j>=0; i--,j-- ){
        if(arr[i][j]=='Q') return false;
    }
    return true;
}


 void backtrack(char*** tablou,int n, char** sol,int nivel,int* index ){
    if(nivel==n){
        tablou=(char***)realloc(tablou,sizeof(char**) * (*index + 1));
        for(int i = 0; i < *index + 1;i++){
            tablou[i]=realloc(tablou,sizeof(char*)*(*index+ 1));
            for(int j = 0 ; j < n ; j++)
                tablou[i][j]=malloc(sizeof(char)*n);
        }
        for(int i = 0 ; i < n ; i++){
            for(int j = 0 ; j < n ; j++){
                tablou[*index][i][j]=sol[i][j];
            }
        }
        (*index)++;
        return;

    }
    for(int i  =0 ; i < n; i ++){
        if(eValid(nivel,i,n,*sol)){
            sol[nivel][i]='Q';
            backtrack(tablou,n,sol,nivel+1,index);
            sol[nivel][i]='.';
        }
    }
 }
char*** solveNQueens(int n, int* returnSize, int** returnColumnSizes) {
    char*** tablou;

        *returnSize=n;
        char** sol=malloc(sizeof(char*)*n);
        for(int i = 0 ; i < n ; i++){
            sol[i]=malloc(sizeof(char)*n);
        }
        int index=0;
        backtrack(tablou,n,sol,0,&index);
        for(int i = 0  ; i < index ; i++)
            (*returnColumnSizes)[i]=n;
        return tablou;
}