#include <iostream>
#include <string>
#include <chrono>

using namespace std;

// Clase para el nodo de la lista enlazada
class Empleado {
public:
    string nombre;
    double salarioBase;
    double porcentajeDescuento; // Ejemplo: 10% se ingresa como 10
    double salarioNeto;
    Empleado* siguiente;
};

// Función para insertar un empleado al inicio de la lista
void insertarAlInicio(Empleado*& cabeza, string nombre, double salarioBase, double descuento) {
    auto inicio = chrono::high_resolution_clock::now();

    Empleado* nuevoNode = new Empleado();
    nuevoNode->nombre = nombre;
    nuevoNode->salarioBase = salarioBase;
    nuevoNode->porcentajeDescuento = descuento;
    nuevoNode->salarioNeto = salarioBase - (salarioBase * (descuento / 100.0));
    nuevoNode->siguiente = cabeza;
    cabeza = nuevoNode;

    auto fin = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> tiempo = fin - inicio;
    cout << "[Tiempo] 'insertarAlInicio' tomó: " << tiempo.count() << " microsegundos.\n\n";
}

// Mostrar los empleados cuyo salario neto supere los RD$50,000
void mostrarAltosSalarios(Empleado* cabeza) {
    auto inicio = chrono::high_resolution_clock::now();
    
    cout << "--- Empleados con Salario Neto mayor a RD$50,000 ---\n";
    Empleado* actual = cabeza;
    bool hayEmpleados = false;

    while (actual != nullptr) {
        if (actual->salarioNeto > 50000.0) {
            cout << "Nombre: " << actual->nombre << "\n"
                 << "  Salario Base: RD$" << actual->salarioBase << "\n"
                 << "  Descuento: " << actual->porcentajeDescuento << "%\n"
                 << "  Salario Neto: RD$" << actual->salarioNeto << "\n"
                 << "-----------------------------------------\n";
            hayEmpleados = true;
        }
        actual = actual->siguiente;
    }

    if (!hayEmpleados) {
        cout << "No se encontraron empleados con salario neto mayor a RD$50,000.\n";
    }

    auto fin = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> tiempo = fin - inicio;
    cout << "[Tiempo] 'mostrarAltosSalarios' tomó: " << tiempo.count() << " microsegundos.\n\n";
}

// Función para liberar la memoria de la lista al finalizar
void liberarMemoria(Empleado*& cabeza) {
    Empleado* actual = cabeza;
    while (actual != nullptr) {
        Empleado* siguiente = actual->siguiente;
        delete actual;
        actual = siguiente;
    }
    cabeza = nullptr;
}

int main() {
    // Inicia el contador de tiempo total del programa
    auto tiempoInicioPrograma = chrono::high_resolution_clock::now();

    Empleado* listaEmpleados = nullptr;
    int opcion;

    do {
        cout << "=== MENU DE GESTION DE EMPLEADOS ===\n";
        cout << "1. Insertar empleado al inicio\n";
        cout << "2. Mostrar empleados con salario neto > RD$50,000\n";
        cout << "3. Salir del programa\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cout << "\n";

        if (opcion == 1) {
            string nombre;
            double salario, descuento;

            cout << "Ingrese el nombre del empleado: ";
            cin.ignore(); // Limpiar el buffer del cin
            getline(cin, nombre);
            cout << "Ingrese el salario base (RD$): ";
            cin >> salario;
            cout << "Ingrese el porcentaje de descuento por impuestos (0-100): ";
            cin >> descuento;
            cout << "\n";

            insertarAlInicio(listaEmpleados, nombre, salario, descuento);

        } else if (opcion == 2) {
            mostrarAltosSalarios(listaEmpleados);
        }

    } while (opcion != 3);

    // Liberamos la memoria antes de cerrar
    liberarMemoria(listaEmpleados);

    // Fin del contador de tiempo total del programa
    auto tiempoFinPrograma = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> tiempoTotal = tiempoFinPrograma - tiempoInicioPrograma;
    
    cout << "==================================================\n";
    cout << "Programa finalizado.\n";
    cout << "[Tiempo Total] El programa estuvo activo por: " << tiempoTotal.count() << " milisegundos.\n";
    cout << "==================================================\n";

    return 0;
}
