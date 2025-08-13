#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <direct.h>
#include <dirent.h>

#include "Sistema_archivos.h"
#include <windows.h>

void listar_comandos(void);

char entrada[1000];             //Entrada del usuario. Relativo al CLI
char comando[100];              //Almacén o buffer del comando. Relativo al CLI
char *palabra;                  //La posición al recorrer la frase ingresada. Palabra por palabra (token)

char nombre[100];
char contenido[1000];


int main(void)
{
    crear_carpeta();
    printf("*************Sistema de archivos*************\n");

    while(1)
    {
        printf(">>> ");   // cursor
        fgets(entrada, 1000, stdin);
        entrada[strcspn(entrada, "\n")] = 0;

        //Validación de comando

        palabra = strtok(entrada, " "); //Se toma la primera palabra digitada por el user
        if(palabra == NULL)
        {
            printf("Comando no valido\n");
        }
        strncpy(comando, palabra, 100); //captura del comando
        comando[99] = '\0'; // Termina en espacio en blanco

        // Acción de comandos

        /////////////////////////////// Procesamiento ////////////////////////
        if(strcmp(comando, "exit") == 0)
        {
            printf("Goodbye...\n");
            break;
        }else if(strcmp(comando, "comands") == 0)
        {
            listar_comandos();
        }else if(strcmp(comando, "init") == 0)
        {
            init_sys();
        }else if(strcmp(comando, "create") == 0)
        {
            palabra = strtok(NULL, " ");
            if (palabra == NULL)
            {
                printf("Error: Especifique el nombre del archivo.\n");
                continue;
            }
            strncpy(nombre, palabra, 100);
            nombre[99] = '\0';
            if (!validar_nombre(nombre))
            {
                printf("Error: Nombre de archivo no valido. Evite <, >, :, \", /, \\, |, ?, *.\n");
            }
            create(nombre);
        }else if(strcmp(comando, "read") == 0)
        {
             palabra = strtok(NULL, " ");
             if (palabra == NULL)
             {
                 printf("Error: Especifique el nombre del archivo.\n");
                 continue;
             }
             strncpy(nombre, palabra, 100);
             nombre[99] = '\0';
             if (!validar_nombre(nombre)) {
                 printf("Error: Nombre de archivo no valido. Evite <, >, :, \", /, \\, |, ?, *.\n");
             }
             leer(nombre);
        }else if(strcmp(comando, "delete") == 0)
        {
            palabra = strtok(NULL, " ");
            if (palabra == NULL) {
                printf("Error: Especifique el nombre del archivo.\n");
                continue;
            }
            strncpy(nombre, palabra, 100);
            nombre[99] = '\0';
            if (!validar_nombre(nombre)) {
                printf("Error: Nombre de archivo no valido. Evite <, >, :, \", /, \\, |, ?, *.\n");
                continue;
            }
            delete(nombre);
        }else if(strcmp(comando, "save") == 0)
        {
            save_sys();
            Sleep(500);
        }else if(strcmp(comando, "load") == 0)
        {
            load_sys();
        } else if (strcmp(comando, "list") == 0) {
            listar_sistemas();
        } else if(strcmp(comando, "create1000") == 0)
        {

            for (int i = 1; i <= 1000; i++)
            {
                snprintf(nombre, 100, "file%d.txt", i);
                create(nombre);
            }

        }else printf("Comando desconocido: %s. Use 'ayuda' para ver los comandos.\n", comando);

    }

    return 0;

}



void listar_comandos(void)
{
    printf("Comandos del sistema\n");
}
