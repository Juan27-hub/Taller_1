#ifndef COMPRESION_H
#define COMPRESION_H

#endif // COMPRESION_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include <dirent.h>
#include "Sistema_archivos.h"

#define LZW_DICT_SIZE 4096 // Máximo 12 bits . dict = diccionario del lzw

void comprimirLZW(const char *input, unsigned char **output, size_t *outputLen);

void descomprimirLZW(const unsigned char *input, size_t inputLen, char **output, size_t *outputLen);
