// INFORMATICA II
// Examen Parcial Nro.1 - 27-05-26
// PISSINATTO, ALEJANDRO
// Leg. 54178
// C++
#include <iostream>   // cout y cin
#include <string>     // string

using namespace std;

// ======================================================
// ESTRUCTURA
// ======================================================

struct Cemaforo
{
	int codigo;             // ID Unico
	
	string descripcion;     // nombre
	
	double trafico;         // trafico
	
	int cantidad;           // cantidad
};

// ======================================================
// PROTOTIPOS
// ======================================================

void agregarCemaforo(Cemaforo*&, int&);

void mostrarCemaforo(Cemaforo*, int);

Cemaforo* buscarCemaforo(Cemaforo*, int, int);

double calcularTotal(Cemaforo*, int);

void eliminarCemaforo(Cemaforo*&, int&, int);

void ordenarDescripcion(Cemaforo*, int);

void ordenarTrafico(Cemaforo*, int);

// ======================================================
// MAIN
// ======================================================

int main()
{
	// ==================================================
	// PUNTERO PRINCIPAL
	// ==================================================
	
	// nullptr:
	// no apunta a nada
	
	Cemaforo* v = nullptr;
	
	// tamanio logico
	
	int n = 0;
	
	int opcion;
	
	do
	{
		// ==================================================
		// MENU
		// ==================================================
		
		cout << "\n\n====== RED CEMAFORICA DE LA CIUDAD DE MENDOZA ======";
		
		cout << "\n1. Agregar cemaforo";
		
		cout << "\n2. Mostrar detalle de todos los cemaforos cargados en la plataforma";
		
		cout << "\n3. Buscar cemaforo por codigo";
		
		cout << "\n4. Total Trafico ponderdo de todos los cemaforos";
		
		cout << "\n5. Eliminar cemaforo";
		
		cout << "\n6. Ordenar cemaforos";
		
		cout << "\n7. Ordenar trafico";
		
		cout << "\n8. Salir";
		
		cout << "\nOpcion: ";
		
		cin >> opcion;
		
		switch(opcion)
		{
			
			// ==================================================
			// AGREGAR
			// ==================================================
			
		case 1:
			
			agregarCemaforo(v, n);
			
			break;
			
			// ==================================================
			// MOSTRAR
			// ==================================================
			
		case 2:
			
			mostrarCemaforo(v, n);
			
			break;
			
			// ==================================================
			// BUSCAR
			// ==================================================
			
		case 3:
		{
			int cod;
			
			cout << "\nCodigo interno del lugar de ubicacion del cemaforo: ";
			
			cin >> cod;
			
			// puntero resultado
			
			Cemaforo* p =
				buscarCemaforo(v, n, cod);
			
			// ==================================================
			// VALIDAR
			// ==================================================
			
			if(p != nullptr)
			{
				// ?? p es puntero
				
				cout << "\nENCONTRADO";
				
				cout << "\nDescripcion: "
					<< p->descripcion;
				
				cout << "\nTrafico segun intensidad estimada: "
					<< p->trafico;
				
				cout << "\nCantidad: "
					<< p->cantidad;
			}
			else
			{
				cout << "\nNo encontrado.";
			}
			
			break;
		}
		
		// ==================================================
		// TOTAL
		// ==================================================
		
		case 4:
			
			cout << "\nSumatoria Total de Trafico de Cemaforos: "
				<< calcularTotal(v, n);
			
			break;
			
			// ==================================================
			// ELIMINAR
			// ==================================================
			
		case 5:
		{
			int cod;
			
			cout << "\nCodigo a eliminar: ";
			
			cin >> cod;
			
			eliminarCemaforo(v, n, cod);
			
			break;
		}
		
		// ==================================================
		// ORDENAR DESCRIPCION
		// ==================================================
		
		case 6:
			
			ordenarDescripcion(v, n);
			
			cout << "\nOrdenado alfabeticamente.";
			
			break;
			
			// ==================================================
			// ORDENAR TRAFICO
			// ==================================================
			
		case 7:
			
			ordenarTrafico(v, n);
			
			cout << "\nOrdenado por trafico.";
			
			break;
		}
		
	} while(opcion != 8);
	
	// ==================================================
	// LIBERAR MEMORIA
	// ==================================================
	
	delete[] v;
	
	return 0;
}

// ======================================================
// AGREGAR ARTICULO
// ======================================================

void agregarCemaforo(Cemaforo*& v, int& n)
{
	// ==================================================
	// NUEVO VECTOR MAS GRANDE
	// ==================================================
	
	Cemaforo* nuevo =
		new Cemaforo[n + 1];
	
	// ==================================================
	// COPIAR ELEMENTOS
	// ==================================================
	
	for(int i = 0; i < n; i++)
	{
		nuevo[i] = v[i];
	}
	
	// ==================================================
	// CARGAR NUEVO ELEMENTO
	// ==================================================
	
	cout << "\nCodigo interno del lugar de ubicacion del cemaforo: ";
	
	cin >> nuevo[n].codigo;
	
	cout << "Calle de ubicacion cemaforo - NombreCompuesto escribir seguido (ejemplo: SanMartin): ";
	
	cin >> nuevo[n].descripcion;
	
	cout << "Nivel de Trafico estimado del 1 al 100: ";
	
	cin >> nuevo[n].trafico;
	
	cout << "Cantidad de Semaforos que se encuentran en el lugar: ";
	
	cin >> nuevo[n].cantidad;
	
	// ==================================================
	// LIBERAR MEMORIA VIEJA
	// ==================================================
	
	delete[] v;
	
	// ==================================================
	// ACTUALIZAR PUNTERO
	// ==================================================
	
	v = nuevo;
	
	// ==================================================
	// AUMENTAR TAMANIO LOGICO
	// ==================================================
	
	n++;
}

// ======================================================
// MOSTRAR
// ======================================================

void mostrarCemaforo(Cemaforo* v, int n)
{
	if(n == 0)
	{
		cout << "\nSin cemaforos.";
		
		return;
	}
	
	for(int i = 0; i < n; i++)
	{
		cout << "\nCodigo interno del lugar de ubicacion del cemaforo: "
			<< v[i].codigo;
		
		cout << "\nCalle de ubicacion cemaforo: "
			<< v[i].descripcion;
		
		cout << "\nNivel de Trafico estimado del 1 al 100: "
			<< v[i].trafico;
		
		cout << "\nCantidad de Semaforos que se encuentran en el lugar: "
			<< v[i].cantidad;
		
		cout << "\n----------------";
	}
}

// ======================================================
// BUSCAR
// ======================================================

Cemaforo* buscarCemaforo(Cemaforo* v,
						 int n,
						 int cod)
{
	for(int i = 0; i < n; i++)
	{
		if(v[i].codigo == cod)
		{
			// retorna direccion
			
			return &v[i];
		}
	}
	
	return nullptr;
}

// ======================================================
// CALCULAR TOTAL
// ======================================================

double calcularTotal(Cemaforo* v, int n)
{
	double suma = 0;
	
	for(int i = 0; i < n; i++)
	{
		suma += v[i].trafico
			* v[i].cantidad;
	}
	
	return suma;
}

// ======================================================
// ELIMINAR
// ======================================================

void eliminarCemaforo(Cemaforo*& v,
					  int& n,
					  int cod)
{
	int pos = -1;
	
	// ==================================================
	// BUSCAR UBICACION
	// ==================================================
	
	for(int i = 0; i < n; i++)
	{
		if(v[i].codigo == cod)
		{
			pos = i;
			
			break;
		}
	}
	
	// ==================================================
	// VALIDAR
	// ==================================================
	
	if(pos == -1)
	{
		cout << "\nNo encontrado.";
		
		return;
	}
	
	// ==================================================
	// NUEVO VECTOR MAS PEQUENIO
	// ==================================================
	
	Cemaforo* nuevo =
	   new Cemaforo[n - 1];
	
	int j = 0;
	
	// ==================================================
	// COPIAR EXCEPTO EL ELIMINADO
	// ==================================================
	
	for(int i = 0; i < n; i++)
	{
		if(i != pos)
		{
			nuevo[j] = v[i];
			
			j++;
		}
	}
	
	// ==================================================
	// LIBERAR VIEJO
	// ==================================================
	
	delete[] v;
	
	// ==================================================
	// ACTUALIZAR
	// ==================================================
	
	v = nuevo;
	
	n--;
	
	cout << "\nCemaforo eliminado.";
}

// ======================================================
// ORDENAR DESCRIPCION
// ======================================================

void ordenarDescripcion(Cemaforo* v, int n)
{
	Cemaforo aux;
	
	for(int i = 0; i < n - 1; i++)
	{
		for(int j = 0; j < n - 1; j++)
		{
			// A-Z
			
			if(v[j].descripcion >
			   v[j + 1].descripcion)
			{
				aux = v[j];
				
				v[j] = v[j + 1];
				
				v[j + 1] = aux;
			}
		}
	}
}

// ======================================================
// ORDENAR TRAFICO
// ======================================================

void ordenarTrafico(Cemaforo* v, int n)
{
	Cemaforo aux;
	
	for(int i = 0; i < n - 1; i++)
	{
		for(int j = 0; j < n - 1; j++)
		{
			// mayor a menor
			
			if(v[j].trafico <
			   v[j + 1].trafico)
			{
				aux = v[j];
				
				v[j] = v[j + 1];
				
				v[j + 1] = aux;
			}
		}
	}
}
