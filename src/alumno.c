/*********************************************************************************************************************
Copyright (c) 2026, Saab Araoz Melina <melinasaabaraoz@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*********************************************************************************************************************/

/** @file alumno.c
 ** @brief Codigo para creacion del obejto Alumno
 **/

/* === Headers files inclusions ==================================================================================== */

#include "alumno.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

/* === Macros definitions ========================================================================================== */

/* === Private data type declarations ============================================================================== */
struct alumno_s {
    char nombre[100];          /*Nombre del alumno*/
    char apellido[100];        /*Apellido del alumno*/
    uint32_t documento;       /*Número de documento del alumno*/
    bool ocupado;    /*Número de documento del alumno*/
};
/* === Private function declarations =============================================================================== */

static int SerializarCadena(const char campo[], const char valor[], char buffer[], uint32_t disponibles);
static int SerializarEntero(const char campo[], uint32_t valor, char buffer[], uint32_t disponibles);
static bool EscribirEnBuffer(int resultado, uint32_t *escritos, uint32_t disponible);

/* === Private variable definitions ================================================================================ */

/* === Public variable definitions ================================================================================= */
  
/* === Private function definitions ================================================================================ */
/**
 * @brief Funcion para serializar una cadena de caracteres
 *
 * @param campo         Campo a serializar
 * @param valor         Valor a serializar
 * @param buffer        Cadena de caracteres donde se guardarán los datos serializados
 * @param disponibles   Espacio disponible en la cadena de caracteres
 * @return int          Cantidad de caracteres escritos en la cadena de caracteres o -1 si hubo un error
 */
static int SerializarCadena(const char campo[], const char valor[], char buffer[], uint32_t disponibles) {
  return snprintf(buffer, disponibles, "\"%s\":\"%s\"", campo, valor);
}

/**
 * @brief Funcion para serializar un entero
 *
 * @param campo         Campo a serializar
 * @param valor         Valor a serializar
 * @param buffer        Cadena de caracteres donde se guardarán los datos serializados
 * @param disponibles   Espacio disponible en la cadena de caracteres
 * @return int          Cantidad de caracteres escritos en la cadena de caracteres o -1 si hubo un error
 */
static int SerializarEntero(const char campo[], uint32_t valor, char buffer[], uint32_t disponibles) {
  return snprintf(buffer, disponibles, "\"%s\":%d", campo, valor);
}

/**
 * @brief Ayuda a gestionar el avance del buffer y el control de errores.
 * Retorna true si la operación fue exitosa, false si hubo desbordamiento.
 */
static bool EscribirEnBuffer(int resultado, uint32_t *escritos, uint32_t disponible) {
    if (resultado < 0 || (uint32_t)resultado >= disponible) {
        return false; // Error o truncamiento 
    }
    *escritos += resultado;
    return true;
}

/* === Public function implementation ============================================================================== */

#ifndef ALUMNO_ESTATICO
/**
 * @brief Funcion para crear un alumno de forma dinámica
 */
alumno_t AlumnoCrear(char * apellido, char * nombre, int documento) {
    alumno_t self = malloc(sizeof(struct alumno_s));
    if (self) {
      strcpy(self->apellido, apellido);
      strcpy(self->nombre, nombre);
      self->documento = documento;
    }
    return self;
}
#else
/**
 * @brief Funcion para crear un alumno de forma estática
 */
static struct alumno_s instancias[10] = 0;
alumno_t result = NULL;
for(int indice = 0; indice <10; indice++){
  if(!instancias[indice].ocupado){
    instancias[indice].ocupado = true;
    result =  &instancia[indice];
    break;
  }
}
#endif

int AlumnoSerializar(alumno_t alumno, char *buffer, uint32_t size) {
    uint32_t escritos = 0;
    int res;

    if (!alumno || !buffer || size == 0) return -1;

    // 1. Abrir llave inicial
    res = snprintf(buffer + escritos, size - escritos, "{");
    if (!EscribirEnBuffer(res, &escritos, size - escritos)) return -1;

    // 2. Serializar Nombre
    res = SerializarCadena("Nombre", alumno->nombre, buffer + escritos, size - escritos);
    if (!EscribirEnBuffer(res, &escritos, size - escritos)) return -1;

    // 3. AGREGAR COMA (Separador)
    res = snprintf(buffer + escritos, size - escritos, ",");
    if (!EscribirEnBuffer(res, &escritos, size - escritos)) return -1;

    // 4. Serializar Apellido
    res = SerializarCadena("Apellido", alumno->apellido, buffer + escritos, size - escritos);
    if (!EscribirEnBuffer(res, &escritos, size - escritos)) return -1;

    // 5. AGREGAR COMA (Separador)
    res = snprintf(buffer + escritos, size - escritos, ",");
    if (!EscribirEnBuffer(res, &escritos, size - escritos)) return -1;

    // 6. Serializar Documento
    res = SerializarEntero("Documento", alumno->documento, buffer + escritos, size - escritos);
    if (!EscribirEnBuffer(res, &escritos, size - escritos)) return -1;

    // 7. Cerrar llave final
    res = snprintf(buffer + escritos, size - escritos, "}");
    if (!EscribirEnBuffer(res, &escritos, size - escritos)) return -1;

    return escritos;
}

/* === End of documentation ======================================================================================== */
