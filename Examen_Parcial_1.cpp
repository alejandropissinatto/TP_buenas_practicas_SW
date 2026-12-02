/ INFORMATICA II
// Examen Parcial Nro.1 - 27-05-26  
// PISSINATTO, ALEJANDRO  
// Leg. 54178
// C++
//
// main.cpp: menu principal de la red semaforica de la ciudad de Mendoza

#include <iostream>   // cout
#include <limits>     // numeric_limits
#include "semaforos.h"

using namespace std;

// ======================================================
// OPCIONES DEL MENU
// ======================================================

enum OpcionMenu
{
	AGREGAR = 1,
	MOSTRAR,
	BUSCAR,
	TOTAL_PONDERADO,
	ELIMINAR,
	ORDENAR_DESCRIPCION,
	ORDENAR_TRAFICO,
	SALIR
};

/**
 * Muestra el menu principal por pantalla.
 */
void mostrarMenu()
{
	cout << "\n\n====== RED SEMAFORICA DE LA CIUDAD DE MENDOZA ======";
	cout << "\n1. Agregar semaforo";
	cout << "\n2. Mostrar detalle de todos los semaforos cargados";
	cout << "\n3. Buscar semaforo por codigo";
	cout << "\n4. Total de trafico ponderado de todos los semaforos";
	cout << "\n5. Eliminar semaforo";
	cout << "\n6. Ordenar semaforos por descripcion";
	cout << "\n7. Ordenar semaforos por trafico";
	cout << "\n8. Salir";
}

/**
 * Pide un codigo y muestra el semaforo correspondiente, si existe.
 * @param semaforos Vector de semaforos
 * @param cantidad  Tamanio logico
 */
void buscarYMostrar(Semaforo* semaforos, int cantidad)
{
	int codigo = leerEntero("\nCodigo del semaforo a buscar: ",
		numeric_limits<int>::min(), numeric_limits<int>::max());
	
	Semaforo* encontrado = buscarSemaforo(semaforos, cantidad, codigo);
	
	if(encontrado != nullptr)
	{
		cout << "\nENCONTRADO";
		mostrarSemaforo(*encontrado);
	}
	else
	{
		cout << "\nNo encontrado.";
	} // if
}

/**
 * Pide un codigo y elimina el semaforo correspondiente, si existe.
 * @param semaforos Vector dinamico (se reasigna)
 * @param cantidad  Tamanio logico (se decrementa)
 */
void pedirYEliminar(Semaforo*& semaforos, int& cantidad)
{
	int codigo = leerEntero("\nCodigo del semaforo a eliminar: ",
		numeric_limits<int>::min(), numeric_limits<int>::max());
	
	if(eliminarSemaforo(semaforos, cantidad, codigo))
	{
		cout << "\nSemaforo eliminado.";
	}
	else
	{
		cout << "\nNo se pudo eliminar (codigo no encontrado).";
	} // if
}

// ======================================================
// MAIN
// ======================================================

int main()
{
	Semaforo* semaforos = nullptr;   // vector dinamico (nullptr: no apunta a nada)
	int cantidad = 0;                // tamanio logico
	int opcion = 0;
	
	do
	{
		mostrarMenu();
		opcion = leerEntero("\nOpcion: ", AGREGAR, SALIR);
		
		switch(opcion)
		{
		case AGREGAR:
		{
			Semaforo nuevo = pedirDatosSemaforo();
			
			if(agregarSemaforo(semaforos, cantidad, nuevo))
			{
				cout << "\nSemaforo agregado.";
			} // if
			
			break;
		}
		
		case MOSTRAR:
			mostrarSemaforos(semaforos, cantidad);
			break;
			
		case BUSCAR:
			buscarYMostrar(semaforos, cantidad);
			break;
			
		case TOTAL_PONDERADO:
			cout << "\nSumatoria total de trafico ponderado: "
				<< calcularTraficoPonderado(semaforos, cantidad);
			break;
			
		case ELIMINAR:
			pedirYEliminar(semaforos, cantidad);
			break;
			
		case ORDENAR_DESCRIPCION:
			ordenarPorDescripcion(semaforos, cantidad);
			cout << "\nOrdenado alfabeticamente.";
			break;
			
		case ORDENAR_TRAFICO:
			ordenarPorTrafico(semaforos, cantidad);
			cout << "\nOrdenado por trafico (mayor a menor).";
			break;
			
		case SALIR:
			cout << "\nHasta luego.";
			break;
		} // switch
		
	} while(opcion != SALIR);
	
	delete[] semaforos;
	
	return 0;
}
