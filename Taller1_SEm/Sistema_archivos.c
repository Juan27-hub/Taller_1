#include "Sistema_archivos.h"
#include <stdio.h> // Librería básica E/S en c
#include <stdlib.h> // complemento
#include <string.h> // manejo de arreglo de caracteres
#include <direct.h> // manipulación de directorios (Para SO Windows)
#include <dirent.h> // directorios como estructuras
#include <compresion.h>


// Estructura para almacenar archivo y contenido

typedef struct {
    char nombre[MAX_NOMBRE];
    char *contenido; // Contenido sin comprimir
} Archivo;

Archivo archivosCreados[MAX_ARCHIVOS];
int numArchivos = 0;

void crear_carpeta(void)
{
    _mkdir(CARPETA);  //Creación del directorio
}

int validar_nombre(const char *nombre) {
    char caracteres_invalidos[10] = "<>:\"/\\|?";
    if(strpbrk(nombre, caracteres_invalidos) != NULL)
    {
        return 0;
    }
    if(strlen(nombre) == 0 || nombre[strlen(nombre) - 1] == ' ' || nombre[strlen(nombre) - 1] == '.')
    {
        return 0;
    }
    return 1;
}

char *leer_archivo_externo(const char *nombre) {
    FILE *archivo = fopen(nombre, "rb");
    if (archivo == NULL) {
        return NULL;
    }

    fseek(archivo, 0, SEEK_END);
    size_t len = ftell(archivo);
    fseek(archivo, 0, SEEK_SET);

    char *contenido = malloc(len + 1);
    if (contenido == NULL) {
        fclose(archivo);
        return NULL;
    }

    size_t read = fread(contenido, 1, len, archivo);
    contenido[read] = '\0';
    fclose(archivo);
    return contenido;
}

void create(char *nombre_archivo) //Crear un nuevo archivo
{
    char ruta[150];
     snprintf(ruta, 150, "%s\\%s.lzw", CARPETA, nombre_archivo);

     // Leer archivo externo
     char *contenido = leer_archivo_externo(nombre_archivo);
     if (contenido == NULL) {
         printf("Error: No se pudo abrir el archivo externo %s.\n", nombre_archivo);
         return;
     }

     // Comprimir contenido
     unsigned char *comprimido;
     size_t comprimidoLen;
     comprimirLZW(contenido, &comprimido, &comprimidoLen);

     // Guardar archivo comprimido (sobrescribe si existe)
     FILE *archivo = fopen(ruta, "wb");
     if (archivo == NULL) {
         printf("Error al crear el archivo %s.lzw.\n", nombre_archivo);
         free(contenido);
         free(comprimido);
         return;
     }
     fwrite(comprimido, 1, comprimidoLen, archivo);
     fclose(archivo);
     free(comprimido);

     printf("Archivo %s comprimido\n", nombre_archivo);

}

void leer(char *nombre_archivo) //Imprime contenido del archivo
{
        char ruta[150];
        snprintf(ruta, 150, "%s\\%s.lzw", CARPETA, nombre_archivo);

        FILE *archivo = fopen(ruta, "rb");
        if (archivo == NULL) {
            printf("Error al abrir el archivo o no existe.\n");
            return;
        }

        fseek(archivo, 0, SEEK_END);
        size_t inputLen = ftell(archivo);
        fseek(archivo, 0, SEEK_SET);
        unsigned char *comprimido = malloc(inputLen);
        fread(comprimido, 1, inputLen, archivo);
        fclose(archivo);

        char *descomprimido;
        size_t descomprimidoLen;
        descomprimirLZW(comprimido, inputLen, &descomprimido, &descomprimidoLen);
        free(comprimido);

        if (descomprimidoLen == 0) {
            printf("Error al descomprimir el archivo %s.lzw.\n", nombre_archivo);
            free(descomprimido);
            return;
        }

        printf("\nContenido del archivo %s.lzw:\n", nombre_archivo);
        printf("%s", descomprimido);
        free(descomprimido);
}

void delete(char *nombre_archivo) //Borra el archivo
{
        char ruta[150];
        snprintf(ruta, 150, "%s\\%s.lzw", CARPETA, nombre_archivo);
        if (remove(ruta) == 0) {
            for (int i = 0; i < numArchivos; i++) {
                if (strcmp(archivosCreados[i].nombre, nombre_archivo) == 0) {
                    free(archivosCreados[i].contenido);
                    for (int j = i; j < numArchivos - 1; j++) {
                        archivosCreados[j] = archivosCreados[j + 1];
                    }
                    numArchivos--;
                    break;
                }
            }
            printf("Archivo %s.lzw eliminado exitosamente.\n", nombre_archivo);
        } else {
            printf("Error al eliminar el archivo o no existe.\n");
        }

        for (int i = 0; i < numArchivos; i++) // Librar memoria
        {
            free(archivosCreados[i].contenido);
        }


}

void init_sys(void)
{
        DIR *dir = opendir(CARPETA);
        if (dir == NULL) {
            printf("No se pudo abrir la carpeta %s. Creandola...\n", CARPETA);
            crear_carpeta();
            return;
        }

        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL)
        {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0 ||
                strstr(entry->d_name, "sistema") == entry->d_name) {
                continue;
            }
            char ruta[150];
            snprintf(ruta, 150, "%s\\%s", CARPETA, entry->d_name);
            if (remove(ruta) != 0) {
                printf("Error al eliminar %s.\n", ruta);
            }
        }
        closedir(dir);

        for (int i = 0; i < numArchivos; i++) {
            free(archivosCreados[i].contenido);
        }
        numArchivos = 0;

        printf("Nuevo sistema de archivos iniciado.\n");
}

void save_sys()
{
    int sistemaNum = 1;
    char nombreSistema[150];
    do {
        snprintf(nombreSistema, 150, "%s\\sistema%d.bin", CARPETA, sistemaNum);
        FILE *test = fopen(nombreSistema, "r");
        if (test == NULL) {
            break;
        }
        fclose(test);
        sistemaNum++;
    } while (1);

    FILE *archivo = fopen(nombreSistema, "wb");
    if (archivo == NULL) {
        printf("Error al guardar el sistema.\n");
        return;
    }

    fwrite(&numArchivos, sizeof(int), 1, archivo);

    for (int i = 0; i < numArchivos; i++) {
        char nombre[MAX_NOMBRE];
        strncpy(nombre, archivosCreados[i].nombre, MAX_NOMBRE);
        nombre[MAX_NOMBRE - 1] = '\0';
        fwrite(nombre, sizeof(char), MAX_NOMBRE, archivo);

        size_t len = archivosCreados[i].contenido ? strlen(archivosCreados[i].contenido) : 0;
        fwrite(&len, sizeof(size_t), 1, archivo);

        if (len > 0) {
            fwrite(archivosCreados[i].contenido, sizeof(char), len, archivo);
        }
    }

    fclose(archivo);
    printf("Sistema guardado en %s exitosamente.\n", nombreSistema);

}

void load_sys() {
    listar_sistemas();
    printf("Ingrese el nombre del archivo del sistema a cargar (ej. sistema1.bin): ");
    char nombreSistema[100];
    if (fgets(nombreSistema, 100, stdin) == NULL) {
        printf("Error al leer el nombre del sistema.\n");
        return;
    }
    nombreSistema[strcspn(nombreSistema, "\r\n")] = 0;

    if (!validar_nombre(nombreSistema)) {
        printf("Error: Nombre de sistema no valido. Evite <, >, :, \", /, \\, |, ?, *.\n");
        return;
    }

    char ruta[150];
    snprintf(ruta, 150, "%s\\%s", CARPETA, nombreSistema);
    FILE *archivo = fopen(ruta, "rb");
    if (archivo == NULL) {
        printf("Error: No se encontro el archivo %s.\n", ruta);
        return;
    }

    init_sys();

    fread(&numArchivos, sizeof(int), 1, archivo);
    if (numArchivos > MAX_ARCHIVOS) {
        printf("Error: Demasiados archivos en el sistema guardado (%d maximo).\n", MAX_ARCHIVOS);
        numArchivos = 0;
        fclose(archivo);
        return;
    }

    for (int i = 0; i < numArchivos; i++) {
        char nombre[MAX_NOMBRE];
        fread(nombre, sizeof(char), MAX_NOMBRE, archivo);
        if (!validar_nombre(nombre)) {
            printf("Error: Nombre de archivo no valido en el sistema: %s.\n", nombre);
            continue;
        }
        strncpy(archivosCreados[i].nombre, nombre, MAX_NOMBRE);
        archivosCreados[i].nombre[MAX_NOMBRE - 1] = '\0';

        size_t len;
        fread(&len, sizeof(size_t), 1, archivo);

        archivosCreados[i].contenido = malloc(len + 1);
        if (len > 0) {
            fread(archivosCreados[i].contenido, sizeof(char), len, archivo);
        }
        archivosCreados[i].contenido[len] = '\0';

        char rutaArchivo[150];
        snprintf(rutaArchivo, 150, "%s\\%s.lzw", CARPETA, nombre);
        unsigned char *comprimido;
        size_t comprimidoLen;
        comprimirLZW(archivosCreados[i].contenido, &comprimido, &comprimidoLen);
        FILE *f = fopen(rutaArchivo, "wb");
        if (f == NULL) {
            printf("Error al recrear el archivo %s.lzw.\n", nombre);
            free(archivosCreados[i].contenido);
            free(comprimido);
            continue;
        }
        fwrite(comprimido, 1, comprimidoLen, f);
        fclose(f);
        free(comprimido);
    }

    fclose(archivo);
    printf("Sistema cargado desde %s exitosamente. %d archivos registrados.\n", ruta, numArchivos);

}

void listar_sistemas()
{
    DIR *dir = opendir(CARPETA);
    if (dir == NULL) {
        printf("No se pudo abrir la carpeta %s.\n", CARPETA);
        return;
    }

    printf("\nSistemas disponibles:\n");
    struct dirent *entry;
    int found = 0;
    while ((entry = readdir(dir)) != NULL)
    {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
             continue;
         }
         if (strstr(entry->d_name, "sistema") == entry->d_name && strstr(entry->d_name, ".bin") != NULL) {
             found = 1;
             printf("  %s:\n", entry->d_name);

             // Abrir el archivo de sistema para leer los nombres de los archivos registrados
             char ruta[150];
             snprintf(ruta, 150, "%s\\%s", CARPETA, entry->d_name);
             FILE *archivo = fopen(ruta, "rb");
             if (archivo == NULL) {
                 printf("    Error: No se pudo abrir %s.\n", entry->d_name);
                 continue;
             }

             // Leer el número de archivos registrados
             int numArchivosSistema;
             if (fread(&numArchivosSistema, sizeof(int), 1, archivo) != 1) {
                 printf("    Error: No se pudo leer el numero de archivos en %s.\n", entry->d_name);
                 fclose(archivo);
                 continue;
             }

             if (numArchivosSistema == 0) {
                 printf("    Ningun archivo registrado.\n");
             } else {
                 // Leer y mostrar los nombres de los archivos registrados
                 for (int i = 0; i < numArchivosSistema && i < MAX_ARCHIVOS; i++) {
                     char nombre[MAX_NOMBRE];
                     if (fread(nombre, sizeof(char), MAX_NOMBRE, archivo) != MAX_NOMBRE) {
                         printf("    Error: No se pudo leer el nombre del archivo %d en %s.\n", i + 1, entry->d_name);
                         break;
                     }
                     printf("    %s\n", nombre);
                     // Saltar el contenido (size_t + datos) para el siguiente nombre
                     size_t len;
                     if (fread(&len, sizeof(size_t), 1, archivo) != 1) {
                         printf("    Error: No se pudo leer la longitud del contenido en %s.\n", entry->d_name);
                         break;
                     }
                     fseek(archivo, len, SEEK_CUR);
                 }
             }
             fclose(archivo);
         }
    }
    if (!found) {
        printf("  Ningun sistema encontrado.\n");
    }
    closedir(dir);
}


