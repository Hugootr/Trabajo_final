#include <iostream>
#include <string>
#include <vector>
#include <fstream> //se utiliza para leer datos de actividades.txt 
using namespace std;

struct actividad { 
	int codigo_actividad;
	string nombre;
	string monitor;
	string horario;
	float precio[3];
	int numero_plazas;
	int numero_inscritos;
};

actividad actividades [100];
int contador_actividades = 0;

void consultas();
void insertar_actividad();
void inscribir_usuario();
void modificar_precio();
void calculo_estadisticas();
void salir();

void cargar_datos () { //coge los datos del .txt y los mete en 'fichero'
	ifstream fichero;
	fichero.open("actividades.txt");
	
	while (fichero >> actividades[contador_actividades].codigo_actividad) { //uso >> porque no tiene espacios
		fichero.ignore(); //ignoramos el enter
		getline(fichero, actividades[contador_actividades].nombre); //uso getline porque tiene espacios
		getline(fichero, actividades[contador_actividades].monitor);	
		getline(fichero, actividades[contador_actividades].horario);
		fichero >> actividades[contador_actividades].precio[0];
		fichero >> actividades[contador_actividades].precio[1];
		fichero >> actividades[contador_actividades].precio[2];
		fichero >> actividades[contador_actividades].numero_plazas;
		fichero >> actividades[contador_actividades].numero_inscritos;
		
		contador_actividades ++;
	}
	fichero.close();
}

void menu_principal() {
	int eleccion;
	
	do {
		cout << "Elija una opción: " << endl; 
		cout << "1. Consultas" << endl; 
		cout << "2. Insertar nueva actividad" << endl;
		cout << "3. Inscribir usuario" << endl; 
		cout << "4. Modificar precio" << endl; 
		cout << "5. Cálculo de estadísticas" << endl; 
		cout << "6. Salir" << endl;
		cin >> eleccion;
	
		switch (eleccion) {
			case 1:
				consultas();
				break;
			case 2: 
				insertar_actividad();
				break;
			case 3: 
				inscribir_usuario();
				break;
			case 4:
				modificar_precio();
				break;
			case 5:
				calculo_estadisticas();
				break;
			case 6:
				salir();
				break;
			default:
				cout << "Opción no válida" << endl;
		}
	
	}
	while (eleccion != 6);
}

void consultas() {
	int codigo_consulta;
	cout << "Introduce el código de la actividad a consultar: ";
	cin >> codigo_consulta;
	
	for (int i=0; i < contador_actividades; i++){
		if (codigo_consulta == actividades[i].codigo_actividad) {
			cout << "Nombre: " << actividades[i].nombre << endl;
			cout << "Monitor: " << actividades[i].monitor << endl;
			cout << "Horario: " << actividades[i].horario << endl;
			cout << "Precio estudiantes: " << actividades[i].precio[0] << endl;
			cout << "Precio adultos: " << actividades[i].precio[1] << endl;
			cout << "Precio senior: " << actividades[i].precio[2] << endl;
			cout << "Numero de plazas: " << actividades[i].numero_plazas << endl;
			cout << "Numero de inscritos: " << actividades[i].numero_inscritos << endl;
		}
	}
}

void insertar_actividad() {
	
}
void inscribir_usuario() {
	cout << "Hola desde inscribir usuario" << endl; //Los hola son de prueba para ver que funciona
}
void modificar_precio() {
	cout << "Hola desde modificar precio" << endl;
}

void calculo_estadisticas() {
	cout << "Hola desde calculo de estadisticas" << endl;
}

void salir() {
	cout << "Hola desde salir" << endl;
}

int main () {
	cargar_datos ();
	menu_principal ();
	return 0;
}





















