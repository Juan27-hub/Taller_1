#ifndef SISTEMA_ARCHIVOS_H
#define SISTEMA_ARCHIVOS_H

#endif // SISTEMA_ARCHIVOS_H

#define CARPETA "archivos" // Carpeta donde se almacenarán los archivos creados
#define MAX_ARCHIVOS 1010
#define MAX_NOMBRE 100



void crear_carpeta();

int validar_nombre(const char *nombre);

char *leer_archivo_externo(const char *nombre);

void create(char *nombre_archivo); //Crear un nuevo archivo

void leer(char *nombre_archivo); //Modifica un archivo ya existente

void delete(char *nombre_archivo); //Borra el archivo

void init_sys(void);

void save_sys(void);

void load_sys(void);

void listar_sistemas(void);
