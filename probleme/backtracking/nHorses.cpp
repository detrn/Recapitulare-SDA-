#include <iostream>
using namespace std;

const int n =5;
int tabla[n][n]={0};
int mutari_x[8]={2,2,-1,-1,1,1,-2,-2};
int mutari_y[8]={1,-1,2,-2,2,-2,1,-1};

int eValid(int x, int y){
   if (x>=0 && x < n && y>=0 && y < n) {
       if (tabla[x][y]==0) return 1;
   }
    return 0;
}
int index=0;
void cautaPozitie(int x, int y, int cont) {
    tabla[x][y] = cont;
    if (cont==n*n) {
        index++;
        cout<<"Solutia numarul "<<index<<" gasita!\n";
        for (int i = 0 ; i < n ; i++){
            for (int j = 0 ; j < n ; j++) {
                cout<<tabla[i][j]<<" ";
            }
            cout<<endl;
        }
        tabla[x][y]=0;
        return;
    }
    for (int k = 0 ; k < 8 ; k++) {
        int nx = x + mutari_x[k];
        int ny = y + mutari_y[k];
            if (eValid(nx, ny)) {

                cautaPozitie(nx, ny, cont+1);
            }
        }
    tabla[x][y] = 0;
}

int main(){
    tabla[0][0]=1;
    cautaPozitie(0,0,1);
}