#ifndef TABLA_HASH_ENCADENAMIENTO_H
#define TABLA_HASH_ENCADENAMIENTO_H
//////////////////////////////////////////////////////////////////////////////////////////
//////MODIFICACIONES/////////////////////////////////////////////////////////////////////
// 1. TAMA�O DE LA TABLA (CONSTANTE N): probar con distintos tama�os
// 2. FUNCI�N InsertarHash(): convertirla en una funci�n que devuelva 0 (no
// colisi�n) o 1 (colisi�n)
// 3. FUNCI�N BuscarHash(): a�adir el par�metro nPasosExtraB
// 4. FUNCI�N FuncionHash(): distintas funciones, para cadenas y para enteros
//////////////////////////////////////////////////////////////////////////////////////////

/*
 * Tabla hash con encadenamiento
 */
#include "lista.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// N se puede fijar al compilar (-DN=...) para probar distintos tamaños
#ifndef N
#define N 10000 /*DEFINIR NUMERO de entradas en la tabla.*/
#endif
// El factor de carga es L=n/N, donde n=datos (9000)
// Se recomienda L<=0,5 para recolocaci�n, es decir, N>=2n
// Se recomienda L<=0,75 para encadenamiento, es decir, N>=4n/3
// Debemos probar con N y el primo siguiente mayor que N

typedef TLISTA TablaHash[N];

/**
 * Inicializa cada elemento de la tabla a una lista vacía
 * @param t tabla hash.
 */
void InicializarTablaHash(TablaHash t);

/**
 * Destruye la lista que corresponde a cada elemento de la tabla
 * @param t tabla hash.
 */
void DestruirTablaHash(TablaHash t);

/**
 * Funciones hash: 3 tipos
 * @param elemento para calcular la posici�n en la tabla hash
 * @tipoFH=1-2-3, las tres funciones hash implementadas
 * @return la posici�n del elemento en la tabla hash
 */
int FuncionHash(TIPOELEMENTO e, unsigned int tipoFH);

/**
 * Buscar una clave en la tabla hash
 * @param t es la tabla hash en la que buscamos la clave
 * @param buscado: es el elemento que buscamos
 * @param e es donde almacenamos el elemento encontrado
 * @param tipoclave indica si queremos usar el id (1) o el tel�fono (2) como
 * clave
 * @param tipoFH es la funci�n hash utilizada (1,2,3)
 * @param nPasosExtraB son los pasos que tengo que realizar en cada lista hasta
 * encontrar e
 * @return si la b�squeda tuvo �xito
 */
/////////////////////
// *DONE: Hay que a�adir nPasosExtraB
////////////////////////////
int BuscarHash(TablaHash t, TIPOELEMENTO buscado, TIPOELEMENTO *e,
               int tipoclave, unsigned int tipoFH, int *nPasosExtraB);

/**
 * Mira si e est� en la tabla hash
 * @param t es la tabla hash en la que buscamos la clave
 * @param e: es el elemento que buscamos
 * @param tipoclave indica si queremos usar el id (1) o el tel�fono (2) como
 * clave
 * @param tipoFH es la funci�n hash utilizada (1,2,3)
 * @param nPasosExtraB son los pasos que tengo que realizar en cada lista hasta
 * encontrar e
 * @return si la clave está en la tabla
 */
int EsMiembroHash(TablaHash t, TIPOELEMENTO e, int tipoclave,
                  unsigned int tipoFH, int *nPasosExtraB);

/**
 * Inserta un elemento en una tabla hash al principio de la lista
 * @param t es la tabla hash
 * @param elemento es el elemento que queremos guardar en la tabla
 * @param tipoFH es la funci�n hash utilizada (1,2,3)
 * @param tipoclave indica si queremos usar el id (1) o el tel�fono (2) como
 * clave

 * @return devuelve 1 si se produce colisi�n y 0 en caso contrario
 */
///*DONE: HACER QUE ESTA FUNCI�N DEVUELVA UN ENTERO QUE INDIQUE SI HUBO O NO
///COLISI�N *DONE: POR TANTO NO SER� UNA FUNCI�N void
int InsertarHash(TablaHash *t, TIPOELEMENTO elemento, unsigned int tipoFH);

/**
 * Borra un elemento en una tabla hash
 * @param t es la tabla hash
 * @param e es el elemento que queremos borrar en la tabla
 * @param tipoclave indica si queremos usar el id (1) o el tel�fono (2) como
 * clave
 * @param tipoFH es la funci�n hash utilizada (1,2)
 * @param nPasosExtraE son los pasos que tengo que realizar en cada lista hasta
 * encontrar e
 */
void BorrarHash(TablaHash *t, TIPOELEMENTO e, int tipoclave,
                unsigned int tipoFH, int *nPasosExtraE);
#endif // TABLA_HASH_ENCADENAMIENTO_H
