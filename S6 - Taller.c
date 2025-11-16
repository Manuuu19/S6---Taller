#include <stdio.h>

#define MAX_PRODUCTOS 10
#define MAX_LARGO_NOMBRE 50

void ingresarProductos(char nombres[][MAX_LARGO_NOMBRE], float precios[], int numProductos) {
    printf("\n--- Ingreso de Productos ---\n");
    for (int i = 0; i < numProductos; i++) {
        printf("Nombre del producto %d: ", i + 1);
        scanf("%s", nombres[i]);
        
        printf("Precio del producto %d: ", i + 1);
        scanf("%f", &precios[i]);
    }
}

float calcularTotal(float precios[], int numProductos) {
    float total = 0.0;
    for (int i = 0; i < numProductos; i++) {
        total = total + precios[i];
    }
    return total;
}

float calcularPromedio(float precios[], int numProductos) {
    if (numProductos == 0) {
        return 0.0;
    }
    float total = calcularTotal(precios, numProductos);
    return total / numProductos;
}

void encontrarExtremos(char nombres[][MAX_LARGO_NOMBRE], float precios[], int numProductos) {
    if (numProductos == 0) {
        printf("No hay productos.\n");
        return;
    }

    float precioMax = precios[0];
    float precioMin = precios[0];
    int indiceMax = 0;
    int indiceMin = 0;

    for (int i = 1; i < numProductos; i++) {
        if (precios[i] > precioMax) {
            precioMax = precios[i];
            indiceMax = i;
        }
        if (precios[i] < precioMin) {
            precioMin = precios[i];
            indiceMin = i;
        }
    }

    printf("\n--- Productos Extremos ---\n");
    printf("Producto Mas Caro: %s (Precio: %.2f)\n", nombres[indiceMax], precioMax);
    printf("Producto Mas Barato: %s (Precio: %.2f)\n", nombres[indiceMin], precioMin);
}

int sonIguales(char texto1[], char texto2[]) {
    int i = 0;

    while (texto1[i] == texto2[i]) {
        if (texto1[i] == '\0') {
            return 0;
        }
        i++;
    }
    return 1;
}

void buscarProducto(char nombres[][MAX_LARGO_NOMBRE], float precios[], int numProductos) {
    char nombreBuscado[MAX_LARGO_NOMBRE];
    int encontrado = 0;

    printf("\n--- Buscar Producto ---\n");
    printf("Ingrese el nombre del producto a buscar: ");
    scanf("%s", nombreBuscado);

    for (int i = 0; i < numProductos; i++) {
        if (sonIguales(nombreBuscado, nombres[i]) == 0) {
            printf("Producto encontrado: %s\n", nombres[i]);
            printf("Precio: %.2f\n", precios[i]);
            encontrado = 1;
            break;
        }
    }

    if (encontrado == 0) {
        printf("Producto '%s' no encontrado.\n", nombreBuscado);
    }
}

int main() {
    
    char nombres[MAX_PRODUCTOS][MAX_LARGO_NOMBRE];
    float precios[MAX_PRODUCTOS];
    int numProductos = 0;
    int opcion = 0;

    printf("Bienvenido al Sistema de Gestion de Inventario\n");
    
    do {
        printf("Cuantos productos desea ingresar (1 a %d)? ", MAX_PRODUCTOS);
        scanf("%d", &numProductos);
        if (numProductos <= 0 || numProductos > MAX_PRODUCTOS) {
            printf("Error: Numero no valido.\n");
        }
    } while (numProductos <= 0 || numProductos > MAX_PRODUCTOS);

    ingresarProductos(nombres, precios, numProductos);

    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Calcular Precio Total\n");
        printf("2. Mostrar Producto Mas Caro y Mas Barato\n");
        printf("3. Calcular Precio Promedio\n");
        printf("4. Buscar Producto por Nombre\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            
            case 1: {
                float total = calcularTotal(precios, numProductos);
                printf("\nEl precio TOTAL del inventario es: %.2f\n", total);
                break;
            }

            case 2:
                encontrarExtremos(nombres, precios, numProductos);
                break;

            case 3: {
                float promedio = calcularPromedio(precios, numProductos);
                printf("\nEl precio PROMEDIO de los productos es: %.2f\n", promedio);
                break;
            }

            case 4:
                buscarProducto(nombres, precios, numProductos);
                break;
            case 5:
                printf("Gracias por usar el programa. Adios.\n");
                break;
            default:
                printf("Opcion no valida. Intente de nuevo.\n");
        }

    } while (opcion != 5);

    return 0;
}