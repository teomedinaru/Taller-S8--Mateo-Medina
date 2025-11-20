#include <stdio.h>

#define ESTUDIANTES 5
#define ASIGNATURAS 3

int main() {
    float calificaciones[ESTUDIANTES][ASIGNATURAS];
    float suma;
    int i, j;

    printf("Registro de Calificaciones\n");
    for (i = 0; i < ESTUDIANTES; i++) {
        for (j = 0; j < ASIGNATURAS; j++) {
            do {
                printf("Ingrese calificacion del Estudiante %d en la Asignatura %d: ", i + 1, j + 1);
                scanf("%f", &calificaciones[i][j]);

                if (calificaciones[i][j] < 0 || calificaciones[i][j] > 10) {
                    printf("Error. La calificacion debe estar entre 0 y 10.\n");
                }
            } while (calificaciones[i][j] < 0 || calificaciones[i][j] > 10);
        }
    }

    printf("\n--- Reporte de Calificaciones ---\n");

    printf("\nResultados por Estudiante:\n");
    for (i = 0; i < ESTUDIANTES; i++) {
        suma = 0;
        float cal_max_est = calificaciones[i][0];
        float cal_min_est = calificaciones[i][0];

        for (j = 0; j < ASIGNATURAS; j++) {
            suma += calificaciones[i][j];
            if (calificaciones[i][j] > cal_max_est) {
                cal_max_est = calificaciones[i][j];
            }
            if (calificaciones[i][j] < cal_min_est) {
                cal_min_est = calificaciones[i][j];
            }
        }
        
        printf("Estudiante %d -> Promedio: %.2f | Calificacion mas alta: %.2f | Calificacion mas baja: %.2f\n",
               i + 1, suma / ASIGNATURAS, cal_max_est, cal_min_est);
    }

    printf("\nResultados por Asignatura:\n");
    for (j = 0; j < ASIGNATURAS; j++) {
        suma = 0;
        float cal_max_asig = calificaciones[0][j];
        float cal_min_asig = calificaciones[0][j];
        int aprobados = 0;
        int reprobados = 0;

        for (i = 0; i < ESTUDIANTES; i++) {
            suma += calificaciones[i][j];
            if (calificaciones[i][j] > cal_max_asig) {
                cal_max_asig = calificaciones[i][j];
            }
            if (calificaciones[i][j] < cal_min_asig) {
                cal_min_asig = calificaciones[i][j];
            }
            if (calificaciones[i][j] >= 6) {
                aprobados++;
            } else {
                reprobados++;
            }
        }

        printf("Asignatura %d -> Promedio: %.2f | Calificacion mas alta: %.2f | Calificacion mas baja: %.2f | Aprobados: %d | Reprobados: %d\n",
               j + 1, suma / ESTUDIANTES, cal_max_asig, cal_min_asig, aprobados, reprobados);
    }

    return 0;

}
