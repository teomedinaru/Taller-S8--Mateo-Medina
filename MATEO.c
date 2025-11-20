//Mateo Medina
#include <stdio.h>
#include <string.h>

#define MAX 5
#define MAX_NOMBRE 50

// PROTOTIPOS 
int buscarProducto(char nombres[][MAX_NOMBRE], int cantidad, char buscado[]);
void ingresarProducto(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int *cantidad);
void editarProducto(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int cantidad);
void eliminarProducto(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int *cantidad);
float calcularTiempoTotal(int demanda[], float tiempoUnit[], int cantidad);
float calcularRecursosTotales(int demanda[], float recursoUnit[], int cantidad);
void verificarDemanda(int demanda[], float tiempoUnit[], float recursoUnit[], int cantidad);
void mostrarProductos(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int cantidad);

// FUNCION DE BUSQUEDA
int buscarProducto(char nombres[][MAX_NOMBRE], int cantidad, char buscado[]) {
    for (int i = 0; i < cantidad; i++) {
        if (strcmp(nombres[i], buscado) == 0) {
            return i;
        }
    }
    return -1;
}

// INGRESAR PRODUCTO
void ingresarProducto(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int *cantidad) {
    if (*cantidad >= MAX) {
        printf("\nNo se pueden ingresar más productos.\n");
        return;
    }

    printf("\nIngrese nombre: ");
    fgets(nombres[*cantidad], MAX_NOMBRE, stdin);
    nombres[*cantidad][strcspn(nombres[*cantidad], "\n")] = 0;

    printf("Ingrese demanda: ");
    scanf("%d", &demanda[*cantidad]);

    printf("Ingrese tiempo unitario: ");
    scanf("%f", &tiempoUnit[*cantidad]);

    printf("Ingrese recursos unitarios: ");
    scanf("%f", &recursoUnit[*cantidad]);
    getchar();

    (*cantidad)++;
    printf("\nProducto ingresado correctamente.\n");
}

// EDITAR PRODUCTO
void editarProducto(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int cantidad) {
    char buscado[MAX_NOMBRE];
    printf("\nIngrese el nombre del producto a editar: ");
    fgets(buscado, MAX_NOMBRE, stdin);
    buscado[strcspn(buscado, "\n")] = 0;

    int pos = buscarProducto(nombres, cantidad, buscado);
    if (pos == -1) {
        printf("\nProducto no encontrado.\n");
        return;
    }

    printf("Nuevo nombre: ");
    fgets(nombres[pos], MAX_NOMBRE, stdin);
    nombres[pos][strcspn(nombres[pos], "\n")] = 0;

    printf("Nueva demanda: ");
    scanf("%d", &demanda[pos]);

    printf("Nuevo tiempo unitario: ");
    scanf("%f", &tiempoUnit[pos]);

    printf("Nuevos recursos unitarios: ");
    scanf("%f", &recursoUnit[pos]);
    getchar();

    printf("\nProducto editado correctamente.\n");
}

// ELIMINAR PRODUCTO
void eliminarProducto(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int *cantidad) {
    char buscado[MAX_NOMBRE];
    printf("\nIngrese el nombre del producto a eliminar: ");
    fgets(buscado, MAX_NOMBRE, stdin);
    buscado[strcspn(buscado, "\n")] = 0;

    int pos = buscarProducto(nombres, *cantidad, buscado);
    if (pos == -1) {
        printf("\nProducto no encontrado.\n");
        return;
    }

    for (int i = pos; i < (*cantidad) - 1; i++) {
        strcpy(nombres[i], nombres[i + 1]);
        demanda[i] = demanda[i + 1];
        tiempoUnit[i] = tiempoUnit[i + 1];
        recursoUnit[i] = recursoUnit[i + 1];
    }

    (*cantidad)--;
    printf("\nProducto eliminado correctamente.\n");
}

// CALCULAR TIEMPO TOTAL
float calcularTiempoTotal(int demanda[], float tiempoUnit[], int cantidad) {
    float total = 0;
    for (int i = 0; i < cantidad; i++) {
        total += demanda[i] * tiempoUnit[i];
    }
    return total;
}

// CALCULAR RECURSOS TOTALES
float calcularRecursosTotales(int demanda[], float recursoUnit[], int cantidad) {
    float total = 0;
    for (int i = 0; i < cantidad; i++) {
        total += demanda[i] * recursoUnit[i];
    }
    return total;
}

// VERIFICAR DEMANDA
void verificarDemanda(int demanda[], float tiempoUnit[], float recursoUnit[], int cantidad) {
    float tiempoDisponible, recursosDisponibles;

    printf("\nIngrese tiempo disponible: ");
    scanf("%f", &tiempoDisponible);

    printf("Ingrese recursos disponibles: ");
    scanf("%f", &recursosDisponibles);

    float tiempoTotal = calcularTiempoTotal(demanda, tiempoUnit, cantidad);
    float recursosTotal = calcularRecursosTotales(demanda, recursoUnit, cantidad);

    if (tiempoTotal <= tiempoDisponible && recursosTotal <= recursosDisponibles) {
        printf("\nLa fabrica SI puede cumplir con la demanda.\n");
    } else {
        printf("\nLa fabrica NO puede cumplir con la demanda.\n");
    }
}

// MOSTRAR PRODUCTOS
void mostrarProductos(char nombres[][MAX_NOMBRE], int demanda[], float tiempoUnit[], float recursoUnit[], int cantidad) {
    printf("\n--- LISTA DE PRODUCTOS ---\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d) %s - Demanda: %d - TiempoU: %.2f - RecursosU: %.2f\n",
               i + 1, nombres[i], demanda[i], tiempoUnit[i], recursoUnit[i]);
    }
}

int main() {

    char nombres[MAX][MAX_NOMBRE];
    int demanda[MAX];
    float tiempoUnitario[MAX];
    float recursosUnitarios[MAX];

    int cantidadProductos = 0;
    int opcion;

    do {
        printf("\nMenu\n");
        printf("1. Ingresar producto\n");
        printf("2. Editar producto\n");
        printf("3. Eliminar producto\n");
        printf("4. Calcular tiempo total\n");
        printf("5. Calcular recursos totales\n");
        printf("6. Verificar demanda\n");
        printf("7. Mostrar productos\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        getchar();

        switch(opcion) {
            case 1: ingresarProducto(nombres, demanda, tiempoUnitario, recursosUnitarios, &cantidadProductos); break;
            case 2: editarProducto(nombres, demanda, tiempoUnitario, recursosUnitarios, cantidadProductos); break;
            case 3: eliminarProducto(nombres, demanda, tiempoUnitario, recursosUnitarios, &cantidadProductos); break;
            case 4: printf("\nTiempo total: %.2f\n", calcularTiempoTotal(demanda, tiempoUnitario, cantidadProductos)); break;
            case 5: printf("\nRecursos totales: %.2f\n", calcularRecursosTotales(demanda, recursosUnitarios, cantidadProductos)); break;
            case 6: verificarDemanda(demanda, tiempoUnitario, recursosUnitarios, cantidadProductos); break;
            case 7: mostrarProductos(nombres, demanda, tiempoUnitario, recursosUnitarios, cantidadProductos); break;
            case 0: printf("\nSaliendo del sistema...\n"); break;
            default: printf("\nOpción no válida.\n");
        }

    } while (opcion != 0);

    return 0;
}
