#include "tabla_hash_encadenamiento.h"
#include "lista.h"
#include <string.h>

/* TABLA HASH CON ENCADENAMIENTO */

/******* FUNCIONES HASH *******/
int FuncionHash(TIPOELEMENTO seguidor, unsigned int tipoFH) {
  int suma = 0, posicion = 0,
      digitos = 2; // n�mero de d�gitos por trozo (puedes cambiarlo)
  const unsigned long constante = 2654435761u; /* fraccion dorada en 32 bits */
  unsigned long telf, mezcla;
  char *endptr;
  switch (tipoFH) {
  case 1: // Funci�n hash 1 (CADENA DE CARACTERES)
    for (int i = strlen(seguidor.id) - 1; i >= 0; i--)
      suma += seguidor.id[i];
    posicion = suma % N;
    break;
  case 2: // Funci�n hash 2 (CADENA DE CARACTERES)
    for (int i = strlen(seguidor.id) - 1; i >= 0; i--) {
      suma = (suma * 256 + seguidor.id[i]) % N;
    }
    posicion = suma;
    break;
  case 3: // Funci�n hash 3 (enteros)
          //  Recorremos la clave en partes

    for (int i = 0; i < strlen(seguidor.telefono); i += digitos) {
      char trozo[8] = {0};

      strncpy(trozo, seguidor.telefono + i, digitos);
      suma += atoi(trozo);
    }
    posicion = suma % N;
    break;
  case 4: // Funci�n hash 4 (enteros)
    telf = strtol(seguidor.telefono, &endptr, 10);
    mezcla = (unsigned long)telf * constante;
    posicion = mezcla % N;
    break;
  }
  return posicion;
}

//////////////////////////////////////////////////////////////////////////////////////////////////
//*DONE:Hay que a�adir el detector de colisiones, si hay colisi�n, se devuelve
// 1, y *DONE- se devuelve 0 en caso contrario. Convertir la funci�n de void a
// int (0/1)
/////////////////////////////////////////////////////////////////////////////////////////////////
int InsertarHash(TablaHash *t, TIPOELEMENTO elemento, unsigned int tipoFH) {
  int pos = FuncionHash(elemento, tipoFH);
  // Hay colisión cuando la lista de la posición pos NO está vacía: otro
  // elemento ya tiene ese mismo código hash.
  int hayColision = !esListaVacia((*t)[pos]);
  // Encadenamiento: el elemento se coloca al principio de la lista de pos, sin
  // pasos extra (no hace falta recorrer la lista).
  insertarElementoLista(&(*t)[pos], primeroLista((*t)[pos]), elemento);
  return hayColision;
}

////////////////////////////////////////////////////////////////////
//*DONE: A�adir nPasosExtraB como par�metro por referencia
//////////////////////////////////////////////////////////////////
int BuscarHash(TablaHash t, TIPOELEMENTO buscado, TIPOELEMENTO *e,
               int tipoclave, unsigned int tipoFH, int *nPasosExtraB) {
  TPOSICION p;
  unsigned int encontrado = 0;
  TIPOELEMENTO ele;

  int pos = FuncionHash(buscado, tipoFH);

  p = primeroLista(t[pos]);
  while (p != finLista(t[pos]) && !encontrado) {
    recuperarElementoLista(t[pos], p, &ele);
    if ((tipoclave == 1 && strcmp(ele.id, buscado.id) == 0) ||
        (tipoclave == 2 && strcmp(ele.telefono, buscado.telefono) == 0)) {
      encontrado = 1;
      *e = ele;//donde se almacena el valor del elemento encontrado
    } else {
      p = siguienteLista(t[pos], p);
   /////////////////////////////////////////////////////////////////////
      // *DONE: UN PASO ADICIONAL PARA BUSCAR la clave DENTRO DE LA LISTA t[pos]
      // Incrementar nPasosExtraB
      /////////////////////////////////////////////////////////////////////
      (*nPasosExtraB)++;
    }
  }
  return encontrado;
}

/* DEVUELVE 1 SI EL ELEMENTO e ESTA EN LA TABLA Y 0 SI NO LO ESTA */
//////////////////////////////////////////
//*DONE: A�adir par�metro por referencia nPasosExtraB
///////////////////////////////////////////////
int EsMiembroHash(TablaHash t, TIPOELEMENTO seguidor, int tipoclave,
                  unsigned int tipoFH, int *nPasosExtraB) {
  TPOSICION p;
  int encontrado = 0;
  TIPOELEMENTO ele;
  int pos = FuncionHash(seguidor, tipoFH);
  p = primeroLista(t[pos]);
  while (p != finLista(t[pos]) && !encontrado) {
    recuperarElementoLista(t[pos], p, &ele);
    if ((tipoclave == 1 && strcmp(ele.id, seguidor.id) == 0) ||
        (tipoclave == 2 && strcmp(ele.telefono, seguidor.telefono) == 0)) {
      encontrado = 1;
    } else {
      p = siguienteLista(t[pos], p);
      /////////////////////////////////////////////////////////////////////
      // *DONE: UN PASO ADICIONAL PARA BUSCAR la clave DENTRO DE LA LISTA t[pos]
      //Incrementar nPasosExtraB
      /////////////////////////////////////////////////////////////////////
      (*nPasosExtraB)++;
    }
  }
  return encontrado;
}

/* Elimina de la tabla el elemento con la clave indicada */
//////////////////////////////////////////
//*DONE: A�adir par�metro por referencia nPasosExtraE
///////////////////////////////////////////////
void BorrarHash(TablaHash *t, TIPOELEMENTO seguidor, int tipoclave,
                unsigned int tipoFH, int *nPasosExtraE) {
  TPOSICION p;
  TIPOELEMENTO ele;
  int pos = FuncionHash(seguidor, tipoFH);//posicion donde esta esa lista del hash
  int encontrado = 0;

  p = primeroLista((*t)[pos]);
  while (p != finLista((*t)[pos]) && !encontrado) {//se acaba cuando llegue al final o se encontro
    recuperarElementoLista((*t)[pos], p, &ele);
    if ((tipoclave == 1 && strcmp(ele.id, seguidor.id) == 0) ||
        (tipoclave == 2 && strcmp(ele.telefono, seguidor.telefono) == 0)) {
      encontrado = 1;
    } else {
      p = siguienteLista((*t)[pos], p);
      /////////////////////////////////////////////////////////////////////
      // *DONE: UN PASO ADICIONAL PARA BUSCAR la clave DENTRO DE LA LISTA t[pos]
      // *DONE: Incrementar nPasosExtraE
      /////////////////////////////////////////////////////////////////////
      (*nPasosExtraE)++;
    }
  }
  // Solo se suprime si se encontró el elemento (el codigo base podia borrar elementos equivocados, y no usaba la logica d ela variabl encontrado)
  if (encontrado)
    suprimirElementoLista(&(*t)[pos], p);
}

/* CREAR TABLA VACIA */
void InicializarTablaHash(TablaHash t) {
  for (int i = 0; i < N; i++)
    crearLista(&t[i]);
}

/* DESTRUIR TABLA */
void DestruirTablaHash(TablaHash t) {
  for (int i = 0; i < N; i++)
    destruirLista(&t[i]);
}
