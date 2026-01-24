#include <iostream>
#include <string>
#include <vector>
#include <fstream> //se utiliza para leer datos de actividades.txt 
using namespace std;

/**
 * @struct actividad
 * @brief Estructura que representa una actividad del gimnasio
 *
 * Almacena toda la informacion necesaria de una actividad:
 * codigo identificativo, nombre, monitor, horario, precios,
 * numero de plazas disponibles y numero total de inscritos.
 */

struct actividad { 
	int codigo_actividad;
	string nombre;
	string monitor;
	string horario;
	float precio[3];
	int numero_plazas;
	int numero_inscritos;
};

/**
 * @var actividades
 * @brief vector que almacena las actividades del gimnasio
 */

actividad actividades [100];

/**
 * @var contador_actividades
 * @brief numero de actividades cargadas actualmente en memoria
 */

int contador_actividades = 0;

void consultas();
void insertar_actividad();
void inscribir_usuario();
void modificar_precio();
void calculo_estadisticas();
void salir();


/**
 * @brief carga las actividades desde el fichero actividades.txt
 *
 * lee los datos del fichero de texto y los guarda en el vector
 * global de actividades. incrementará el contador de actividades
 * por cada actividad leida.
 */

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

/**
 * @brief muestra el menu principal del programa
 *
 *  el usuario  puede seleccionar las distintas opciones
 * del sistema de gestion del gimnasio.
 */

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

/**
 * @brief realiza consultas sobre las actividades del gimnasio
 *
 *  buscar una actividad por su codigo y mostrar
 * toda su informacion por pantalla.
 */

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

/**
 * @brief inserta una nueva actividad en el sistema anterior
 *
 * solicita por teclado los datos de una nueva actividad y la
 * añade al vector de actividades si el codigo no existe previamente.
 *
 */

void insertar_actividad() {
    int codigo;
    cout << "Introduce el codigo de la actividad: ";
    cin >> codigo;

    for (int i = 0; i < contador_actividades; i++) {
        if (actividades[i].codigo_actividad == codigo) {
            cout << "Ese codigo ya existe" << endl;
            return;
        }
	}
	actividades[contador_actividades].codigo_actividad = codigo;
	cin.ignore();
	
	cout << "Nombre de la actividad: ";
	getline(cin, actividades[contador_actividades].nombre);
	
	cout << "Nombre del monitor: ";
	getline(cin, actividades[contador_actividades].monitor);
	
	cout << "Horario: ";
	getline(cin, actividades[contador_actividades].horario);
	
	cout << "Precio estudiantes: ";
	getline(cin, actividades[contador_actividades].precio[0]);
	cout << "Precio adulto: ";
	getline(cin, actividades[contador_actividades].precio[1]);
	cout << "Precio senior: ";
	getline(cin, actividades[contador_actividades].precio[2]);
	
	cout << "Plazas totales: ";
	getline(cin, actividades[contador_actividades].numero_plazas);
	
	actividades[contador_actovodades].numero_inscritos = 0;
	
	contador_actividades++;
	cout << "Actividad creada correctamente" << endl;
}

/**
 * @brief inscribe  a un usuario en una actividad
 *
 * solicita el codigo de la actividad y el tipo de usuario.
 * comprueba que la actividad existe y que hay plazas disponibles.
 * actualizara el numero de plazas y de inscritos.
 */

void inscribir_usuario() {
    int codigo, tipo;
    cout << "Introduce el codigo de la actividad: ";
    cin >> codigo;

    bool encontrado = false;

    for (int i = 0; i < contador_actividades; i++) {
        if (actividades[i].codigo_actividad == codigo) {
            encontrado = true;

            if (actividades[i].numero_plazas > 0) {
                cout << "Tipo de usuario 0 estudiante, 1 adulto, 2 senior: ";
                cin >> tipo;

                actividades[i].numero_inscritos++;

                cout << "Precio a pagar: " << actividades[i].precio[tipo] << " euros."<< endl;
            }
            else {
                cout << "No quedan plazas disponibles" << endl;
            }
        }
    }

    if (!encontrado) {
        cout << "Actividad no encontrada" << endl;
    }
}

/**
 * @brief modifica el precio de una actividad
 *
 * permite cambiar el precio de una actividad para
 * un tipo de usuario determinado.
 */

void modificar_precio() {
 	int codigo, tipo;
    float nuevo_precio;

    cout << "Codigo de actividad: ";
    cin >> codigo;

    for (int i = 0; i < contador_actividades; i++) {
        if (actividades[i].codigo_actividad == codigo) {
            cout << "Tipo 0 estudiante, 1 adulto, 2 senior: ";
            cin >> tipo;
            cout << "Nuevo precio: ";
            cin >> nuevo_precio;

            actividades[i].precio[tipo] = nuevo_precio;
            cout << "Precio modificado correctamente" << endl;
        }
        else {
        	cout << "Actividad no encontrada" << endl;
		}
    }
    
}

/**
 * @brief calcula estadisticas del sistema
 *
 * permite calcular el precio medio de una actividad
 * y el porcentaje de actividades sin plazas disponibles.
 */
 
void calculo_estadisticas() {
    int opcion, codigo;
    float media;

    cout << "1 para precio medio de una actividad" << endl;
    cout << "2 para porcentaje de actividades sin plazas" << endl;
    cin >> opcion;
    
    if (opcion == 1) {
    	cout << "Introduzca el codigo: ";
    	cin >> codigo;

    	for (int i = 0; i < contador_actividades; i++) {
        	if (actividades[i].codigo_actividad == codigo) {
            	media = (actividades[i].precio[0] + actividades[i].precio[1] + actividades[i].precio[2]) / 3;

            	cout << "Precio medio: " << media << endl;
        	}
        	else {
        		cout << "Actividad no encontrada" << endl;
			}
    	}		
	}
	else if (opcion == 2) {
		if (contador_actividades == 0) {
			cout << "No hay actividades registradas" << endl;
		}
		
		int actividades_llenas = 0;
		
		for (int i=0; i < contador_actividades; i++) {
			if (actividades[i].numero_inscritos >= actividades[i].numero_plazas) {
				actividades_llenas++;
			}
		}
		
		float porcentaje = (actividades_llenas * 100) / contador_actividades;
		
		cout << "El porcentaje de actividades completas es: " << porcentaje << " %" << endl; 
	}
    
    
}
   
/**
 * @brief Pregunta al usuario si desea conservar los cambios realizados en memoria.
 *
 * carga los datos desde el fichero y ejecuta el menu principal.
 *
 * @return 0 si el programa finaliza como debe.
 */
 
void salir() {
	string respuesta;
	cout << "¿Desea conservar los cambios realizados? (s/n): ";
	cin >> respuesta;
	
	if (respuesta == 's' || respuesta == 'S') {
		ofstream fichero;
		fichero.open("actividades.txt");
		for (int i = 0; i < contador_actividades; i++){
			fichero << actividades[i].codigo_actividad << endl;
			fichero << actividades[i].nombre << endl;
			fichero << actividades[i].horario << endl;
			fichero << actividades[i].precio[0] << endl;
			fichero << actividades[i].precio[1] << endl;
			fichero << actividades[i].precio[2] << endl;
			fichero << actividades[i].numero_plazas << endl;
			fichero << actividades[i].numero_inscritos << endl;
		}
		
		fichero.close();
		cout << "Datos guardados correctamente" << endl;
	}
	else {
		cout << "No se guardarán los datos.";
	}
		
}

/**
 * @brief funcion principal del programa
 *
 * carga los datos desde el fichero y ejecuta el menu principal.
 *
 * @return 0 si el programa finaliza como debe.
 */
 
int main () {
	cargar_datos ();
	menu_principal ();
}


