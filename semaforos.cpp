// INFORMATICA II
// Examen Parcial Nro.1 - 27-05-26
// PISSINATTO, ALEJANDRO
// Leg. 54178
// C++
//
// semaforos.cpp: implementacion de las funciones de semaforos.h

#include <iostream>   // cout y cin
#include <limits>     // numeric_limits
#include <new>        // nothrow
#include <utility>    // swap
#include "semaforos.h"

using namespace std;

// ======================================================
// ENTRADA DE DATOS
// ======================================================

/**
 * Lee un numero (int o double) validando tipo y rango. Descarta el
 * resto de la linea para no dejar basura en el buffer.
 * @param mensaje Texto a mostrar al pedir el dato
 * @param minimo  Valor minimo aceptado (inclusive)
 * @param maximo  Valor maximo aceptado (inclusive)
 * @return Numero validado dentro de [minimo..maximo]
 */
template <typename Numero>
static Numero leerNumero(const string& mensaje, Numero minimo, Numero maximo)
{
	Numero valor = 0;
	bool esValido = false;
	
	do
	{
		cout << mensaje;
		cin >> valor;
		
		bool lecturaCorrecta = !cin.fail();
		
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		
		if(!lecturaCorrecta)
		{
			cout << "Error: debe ingresar un numero valido.\n";
		}
		else if(valor < minimo || valor > maximo)
		{
			cout << "Error: el valor debe estar entre "
				<< minimo << " y " << maximo << ".\n";
		}
		else
		{
			esValido = true;
		} // if
	} while(!esValido);
	
	return valor;
}

int leerEntero(const string& mensaje, int minimo, int maximo)
{
	return leerNumero<int>(mensaje, minimo, maximo);
}

/**
 * Lee una palabra (sin espacios) por teclado, repitiendo hasta que
 * no este vacia.
 * @param mensaje Texto a mostrar al pedir el dato
 * @return Texto ingresado
 */
static string leerTexto(const string& mensaje)
{
	string texto = "";
	
	do
	{
		cout << mensaje;
		cin >> texto;
		
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		
		if(texto.empty())
		{
			cout << "Error: el texto no puede estar vacio.\n";
		} // if
	} while(texto.empty());
	
	return texto;
}

Semaforo pedirDatosSemaforo()
{
	Semaforo nuevo;
	
	nuevo.codigo = leerEntero(
		"\nCodigo interno del lugar de ubicacion del semaforo: ",
		numeric_limits<int>::min(),
		numeric_limits<int>::max());
	
	nuevo.descripcion = leerTexto(
		"Calle de ubicacion del semaforo "
		"(nombre compuesto seguido, ej: SanMartin): ");
	
	nuevo.nivelTrafico = leerNumero<double>(
		"Nivel de trafico estimado (1 a 100): ",
		NIVEL_TRAFICO_MINIMO,
		NIVEL_TRAFICO_MAXIMO);
	
	nuevo.cantidadSemaforos = leerEntero(
		"Cantidad de semaforos en el lugar: ",
		CANTIDAD_SEMAFOROS_MINIMA,
		numeric_limits<int>::max());
	
	return nuevo;
}

// ======================================================
// OPERACIONES SOBRE EL VECTOR DINAMICO
// ======================================================

bool agregarSemaforo(Semaforo*& semaforos, int& cantidad, const Semaforo& nuevo)
{
	if(cantidad < 0)
	{
		cout << "\nError: tamanio logico invalido.";
		return false;
	} // if
	
	if(buscarSemaforo(semaforos, cantidad, nuevo.codigo) != nullptr)
	{
		cout << "\nError: ya existe un semaforo con ese codigo.";
		return false;
	} // if
	
	Semaforo* ampliado = new(nothrow) Semaforo[cantidad + 1];
	
	if(ampliado == nullptr)
	{
		cout << "\nError: no hay memoria suficiente.";
		return false;
	} // if
	
	for(int i = 0; i < cantidad; i++)
	{
		ampliado[i] = semaforos[i];
	} // for
	
	ampliado[cantidad] = nuevo;
	
	delete[] semaforos;
	
	semaforos = ampliado;
	cantidad++;
	
	return true;
}

Semaforo* buscarSemaforo(Semaforo* semaforos, int cantidad, int codigo)
{
	for(int i = 0; i < cantidad; i++)
	{
		if(semaforos[i].codigo == codigo)
		{
			return &semaforos[i];
		} // if
	} // for
	
	return nullptr;
}

bool eliminarSemaforo(Semaforo*& semaforos, int& cantidad, int codigo)
{
	if(cantidad < 0)
	{
		cout << "\nError: tamanio logico invalido.";
		return false;
	} // if
	
	Semaforo* encontrado = buscarSemaforo(semaforos, cantidad, codigo);
	
	if(encontrado == nullptr)
	{
		return false;
	} // if
	
	int posicion = encontrado - semaforos;
	int nuevaCantidad = cantidad - 1;
	Semaforo* reducido = nullptr;   // queda nullptr si el vector queda vacio
	
	if(nuevaCantidad > 0)
	{
		reducido = new(nothrow) Semaforo[nuevaCantidad];
		
		if(reducido == nullptr)
		{
			cout << "\nError: no hay memoria suficiente.";
			return false;
		} // if
		
		int destino = 0;
		
		for(int i = 0; i < cantidad; i++)
		{
			if(i != posicion)
			{
				reducido[destino] = semaforos[i];
				destino++;
			} // if
		} // for
	} // if
	
	delete[] semaforos;
	
	semaforos = reducido;
	cantidad = nuevaCantidad;
	
	return true;
}

// ======================================================
// CALCULOS
// ======================================================

double calcularTraficoPonderado(const Semaforo* semaforos, int cantidad)
{
	double suma = 0;
	
	for(int i = 0; i < cantidad; i++)
	{
		suma += semaforos[i].nivelTrafico * semaforos[i].cantidadSemaforos;
	} // for
	
	return suma;
}

// ======================================================
// ORDENAMIENTO
// ======================================================

void ordenarPorDescripcion(Semaforo* semaforos, int cantidad)
{
	for(int pasada = 0; pasada < cantidad - 1; pasada++)
	{
		for(int i = 0; i < cantidad - 1 - pasada; i++)
		{
			if(semaforos[i].descripcion > semaforos[i + 1].descripcion)
			{
				swap(semaforos[i], semaforos[i + 1]);
			} // if
		} // for i
	} // for pasada
}

void ordenarPorTrafico(Semaforo* semaforos, int cantidad)
{
	for(int pasada = 0; pasada < cantidad - 1; pasada++)
	{
		for(int i = 0; i < cantidad - 1 - pasada; i++)
		{
			if(semaforos[i].nivelTrafico < semaforos[i + 1].nivelTrafico)
			{
				swap(semaforos[i], semaforos[i + 1]);
			} // if
		} // for i
	} // for pasada
}

// ======================================================
// SALIDA POR PANTALLA
// ======================================================

void mostrarSemaforo(const Semaforo& semaforo)
{
	cout << "\nCodigo interno del lugar: " << semaforo.codigo;
	cout << "\nCalle de ubicacion: " << semaforo.descripcion;
	cout << "\nNivel de trafico estimado (1 a 100): " << semaforo.nivelTrafico;
	cout << "\nCantidad de semaforos en el lugar: " << semaforo.cantidadSemaforos;
}

void mostrarSemaforos(const Semaforo* semaforos, int cantidad)
{
	if(cantidad == 0)
	{
		cout << "\nSin semaforos cargados.";
		return;
	} // if
	
	for(int i = 0; i < cantidad; i++)
	{
		mostrarSemaforo(semaforos[i]);
		cout << "\n----------------";
	} // for
}
