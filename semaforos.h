// INFORMATICA II
// Examen Parcial Nro.1 - 27-05-26
// PISSINATTO, ALEJANDRO
// Leg. 54178
// C++
//
// semaforos.h: estructura, constantes y prototipos de la red semaforica

#ifndef SEMAFOROS_H
#define SEMAFOROS_H

#include <string>

// ======================================================
// CONSTANTES
// ======================================================

const int NIVEL_TRAFICO_MINIMO = 1;
const int NIVEL_TRAFICO_MAXIMO = 100;
const int CANTIDAD_SEMAFOROS_MINIMA = 1;

// ======================================================
// ESTRUCTURA
// ======================================================

struct Semaforo
{
	int codigo = 0;                 // ID unico del lugar de ubicacion
	std::string descripcion = "";   // calle de ubicacion
	double nivelTrafico = 0;        // intensidad estimada (1 a 100)
	int cantidadSemaforos = 0;      // semaforos presentes en el lugar
};

// ======================================================
// ENTRADA DE DATOS
// ======================================================

/**
 * Lee un entero por teclado, repitiendo hasta que sea valido.
 * @param mensaje Texto a mostrar al pedir el dato
 * @param minimo  Valor minimo aceptado (inclusive)
 * @param maximo  Valor maximo aceptado (inclusive)
 * @return Entero validado dentro de [minimo..maximo]
 */
int leerEntero(const std::string& mensaje, int minimo, int maximo);

/**
 * Pide por teclado todos los datos de un semaforo, validando cada uno.
 * @return Semaforo con los datos ingresados
 */
Semaforo pedirDatosSemaforo();

// ======================================================
// OPERACIONES SOBRE EL VECTOR DINAMICO
// ======================================================

/**
 * Agrega un semaforo al final del vector dinamico.
 * @param semaforos Vector dinamico (se reasigna)
 * @param cantidad  Tamanio logico (se incrementa)
 * @param nuevo     Semaforo a agregar
 * Pre-condicion: cantidad >= 0
 * @return true si se agrego; false si el codigo ya existe o no hay memoria
 */
bool agregarSemaforo(Semaforo*& semaforos, int& cantidad, const Semaforo& nuevo);

/**
 * Busca un semaforo por su codigo.
 * @param semaforos Vector de semaforos
 * @param cantidad  Tamanio logico
 * @param codigo    Codigo a buscar
 * @return Puntero al semaforo encontrado, o nullptr si no existe
 */
Semaforo* buscarSemaforo(Semaforo* semaforos, int cantidad, int codigo);

/**
 * Elimina un semaforo por su codigo.
 * @param semaforos Vector dinamico (se reasigna)
 * @param cantidad  Tamanio logico (se decrementa)
 * @param codigo    Codigo del semaforo a eliminar
 * Pre-condicion: cantidad >= 0
 * @return true si se elimino; false si no existe o no hay memoria
 */
bool eliminarSemaforo(Semaforo*& semaforos, int& cantidad, int codigo);

// ======================================================
// CALCULOS
// ======================================================

/**
 * Calcula la sumatoria de (nivelTrafico * cantidadSemaforos) de todos
 * los semaforos.
 * @param semaforos Vector de semaforos
 * @param cantidad  Tamanio logico
 * @return Trafico total ponderado (0 si no hay semaforos)
 */
double calcularTraficoPonderado(const Semaforo* semaforos, int cantidad);

// ======================================================
// ORDENAMIENTO
// ======================================================

/**
 * Ordena el vector alfabeticamente por descripcion (A-Z).
 * @param semaforos Vector de semaforos
 * @param cantidad  Tamanio logico
 */
void ordenarPorDescripcion(Semaforo* semaforos, int cantidad);

/**
 * Ordena el vector por nivel de trafico, de mayor a menor.
 * @param semaforos Vector de semaforos
 * @param cantidad  Tamanio logico
 */
void ordenarPorTrafico(Semaforo* semaforos, int cantidad);

// ======================================================
// SALIDA POR PANTALLA
// ======================================================

/**
 * Muestra por pantalla los datos de un semaforo.
 * @param semaforo Semaforo a mostrar
 */
void mostrarSemaforo(const Semaforo& semaforo);

/**
 * Muestra por pantalla todos los semaforos cargados.
 * @param semaforos Vector de semaforos
 * @param cantidad  Tamanio logico
 */
void mostrarSemaforos(const Semaforo* semaforos, int cantidad);

#endif // SEMAFOROS_H
