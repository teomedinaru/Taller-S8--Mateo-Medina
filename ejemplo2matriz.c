#include "stdio.h" 

#define MAX_FILA 100
#define MAX_COL 100 

int main (){
    float matriz[MAX_FILA][MAX_COL];
    int fila,col;

    do {
        printf ("Ingrese el numero de filas");
        scanf("%d", &fila);
        /* code here */ 
    } while(fila<1 || fila>100);

        do {
        printf ("Ingrese el numero de columnas");
        scanf("%d", &col);
        /* code here */ 
    } while(col<1 || col>100);

    printf("Ingreso de datos:\n");
    for(int i=0; i<fila; i++){
        for(int j=0; j<col; i++){
            printf("matriz[%2d][%2d]: ",i,j);
            scanf("%f",&matriz[i][j]);
        }
    }
    printf("Imprimir matriz \n");
    for(int i=0; i<fila; i++){
        for(int j=0; j<col; j++);
    }
    printf("\n");
}