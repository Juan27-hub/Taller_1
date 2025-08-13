#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include <dirent.h>
#include "Sistema_archivos.h"
#include "compresion.h"

void comprimirLZW(const char *entrada, unsigned char **entrada_comprimida, size_t *size_comp)
{
    char *dict[LZW_DICT_SIZE];
    int dictSize = 256;
    for (int i = 0; i < 256; i++) {
        dict[i] = malloc(2); // Asignando espacio para las entradas de ASCII 1 byte, y otro para \0
        dict[i][0] = (char)i; //Acá está el ASCII
        dict[i][1] = '\0';    // Y aquí el espacio en blanco
    }


    size_t capacidad = 65536; //cap inicial
    *entrada_comprimida = malloc(capacidad * sizeof(unsigned int));
    *size_comp = 0;

    char current[65536] = {0};
    current[0] = entrada[0];
    size_t inputLen = strlen(entrada);
    size_t currentLen = 1;

    for (size_t i = 1; i < inputLen; i++) {
        char next[65536];
        strcpy(next, current);
        next[currentLen] = entrada[i];
        next[currentLen + 1] = '\0';

        int code = -1;
        for (int j = 0; j < dictSize; j++) {
            if (dict[j] && strcmp(dict[j], next) == 0) {
                code = j;
                break;
            }
        }

        if (code >= 0) {
            strcpy(current, next);
            currentLen++;
        } else {
            for (int j = 0; j < dictSize; j++) {
                if (dict[j] && strcmp(dict[j], current) == 0)
                {
                    if (*size_comp * sizeof(unsigned int) >= capacidad - 4)
                    {
                        capacidad *= 2;
                        *entrada_comprimida = realloc(*entrada_comprimida, capacidad * sizeof(unsigned int));
                    }
                    ((unsigned int*)*entrada_comprimida)[*size_comp] = j;
                    (*size_comp)++;
                    break;
                }
            }

            if (dictSize < LZW_DICT_SIZE) {
                dict[dictSize] = strdup(next);
                dictSize++;
            }

            current[0] = entrada[i];
            current[1] = '\0';
            currentLen = 1;
        }
    }

    for (int j = 0; j < dictSize; j++) {
        if (dict[j] && strcmp(dict[j], current) == 0) {
            if (*size_comp * sizeof(unsigned int) >= capacidad - 4) {
                capacidad *= 2;
                *entrada_comprimida = realloc(*entrada_comprimida, capacidad * sizeof(unsigned int));
            }
            ((unsigned int*)*entrada_comprimida)[*size_comp] = j;
            (*size_comp)++;
            break;
        }
    }

    *size_comp *= sizeof(unsigned int);
    for (int i = 0; i < dictSize; i++) {
        free(dict[i]);
    }
}

void descomprimirLZW(const unsigned char *input, size_t inputLen, char **output, size_t *outputLen)
{
    char *dict[LZW_DICT_SIZE];
    unsigned int dictSize = 256;
    for (int i = 0; i < 256; i++) {
        dict[i] = malloc(2);
        dict[i][0] = (char)i;
        dict[i][1] = '\0';
    }

    size_t capacity = 1024;
    *output = malloc(capacity);
    *outputLen = 0;

    unsigned int *codes = (unsigned int *)input;
    size_t numCodes = inputLen / sizeof(unsigned int);
    if (numCodes == 0) {
        *output[0] = '\0';
        return;
    }

    unsigned int oldCode = codes[0];
    if (oldCode >= dictSize) {
        printf("Error: Código inválido en descompresión.\n");
        *output[0] = '\0';
        return;
    }
    strcpy(*output, dict[oldCode]);
    *outputLen = strlen(dict[oldCode]);

    for (size_t i = 1; i < numCodes; i++) {
        unsigned int newCode = codes[i];
        if (newCode >= dictSize) {
            printf("Error: Código inválido en descompresión.\n");
            break;
        }

        char *entry;
        if (newCode < dictSize && dict[newCode]) {
            entry = dict[newCode];
        } else {
            entry = malloc(strlen(dict[oldCode]) + 2);
            strcpy(entry, dict[oldCode]);
            entry[strlen(entry)] = dict[oldCode][0];
            entry[strlen(entry) + 1] = '\0';
        }

        size_t entryLen = strlen(entry);
        if (*outputLen + entryLen >= capacity) {
            capacity *= 2;
            *output = realloc(*output, capacity);
        }
        strcpy(*output + *outputLen, entry);
        *outputLen += entryLen;

        if (dictSize < LZW_DICT_SIZE) {
            char *newEntry = malloc(strlen(dict[oldCode]) + 2);
            strcpy(newEntry, dict[oldCode]);
            newEntry[strlen(newEntry)] = entry[0];
            newEntry[strlen(newEntry) + 1] = '\0';
            dict[dictSize] = newEntry;
            dictSize++;
        }

        oldCode = newCode;
        if (newCode >= dictSize) {
            free(entry);
        }
    }

    for (unsigned int i = 0; i < dictSize; i++) {
        free(dict[i]);
    }
}
