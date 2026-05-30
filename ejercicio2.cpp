#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <limits> // Necesario para limpiar el buffer de std::cin

// Clase RAII para medir el tiempo de ejecución automáticamente
class Cronometro {
private:
std::string nombre_funcion;
std::chrono::time_point<std::chrono::high_resolution_clock> inicio;
public:
Cronometro(const std::string& nombre) : nombre_funcion(nombre) {
inicio = std::chrono::high_resolution_clock::now();
}
~Cronometro() {
auto fin = std::chrono::high_resolution_clock::now();
std::chrono::duration<double> duracion = fin - inicio;
std::cout << "[Tiempo Algoritmo] " << nombre_funcion << ": "
<< std::fixed << std::setprecision(8) << duracion.count() << " segundos\n";
}
};

struct Vehiculo {
std::string placa;
std::string tipo;
std::string hora_entrada;

Vehiculo(std::string p, std::string t, std::string h) : placa(p), tipo(t), hora_entrada(h) {
// Estandarizar a minúsculas
std::transform(tipo.begin(), tipo.end(), tipo.begin(), [](unsigned char c){ return std::tolower(c); });
}
};

class EstacionParqueo {
private:
std::vector<Vehiculo> vehiculos;

public:
void registrar_vehiculo(const std::string& placa, const std::string& tipo, const std::string& hora_entrada) {
Cronometro t("registrar_vehiculo (Insercion en memoria)");
vehiculos.emplace_back(placa, tipo, hora_entrada);
std::cout << "\n-> Vehiculo registrado con exito.\n";
}

void mostrar_vehiculos() const {
Cronometro t("mostrar_vehiculos");
std::cout << "\n--- Registro de Vehiculos ---\n";
if (vehiculos.empty()) {
std::cout << "No hay vehiculos registrados.\n";
return;
}

int idx = 1;
for (const auto& v : vehiculos) {
std::cout << idx++ << ". Placa: " << v.placa
<< " | Tipo: " << v.tipo
<< " | Hora: " << v.hora_entrada << "\n";
}
}

int contar_motos() const {
Cronometro t("contar_motos");
int conteo = std::count_if(vehiculos.begin(), vehiculos.end(), [](const Vehiculo& v) {
return v.tipo == "moto";
});

std::cout << "\nTotal de motocicletas en la estacion: " << conteo << "\n";
return conteo;
}
};

// Orquesta el menú interactivo
void ejecutar_menu() {
Cronometro t("ejecutar_menu (Tiempo Total de la Sesion)");
EstacionParqueo parqueo;
int opcion = 0;

while (opcion != 4) {
std::cout << "\n=====================================\n";
std::cout << " SISTEMA DE ESTACIONAMIENTO \n";
std::cout << "=====================================\n";
std::cout << "1. Registrar entrada de vehiculo\n";
std::cout << "2. Mostrar todos los vehiculos\n";
std::cout << "3. Contar motocicletas\n";
std::cout << "4. Salir\n";
std::cout << "Seleccione una opcion: ";

// Validar que la entrada sea un número
if (!(std::cin >> opcion)) {
std::cin.clear(); // Limpiar el estado de error
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Descartar entrada inválida
std::cout << "Entrada no valida. Intente de nuevo.\n";
continue;
}

// Limpiar el buffer del salto de línea ('\n') que deja std::cin >>
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

switch (opcion) {
case 1: {
std::string placa, tipo, hora;
std::cout << "\n--- Nuevo Registro ---\n";
std::cout << "Ingrese numero de placa: ";
std::getline(std::cin, placa);

std::cout << "Ingrese el tipo (carro/moto): ";
std::getline(std::cin, tipo);

std::cout << "Ingrese la hora de entrada (ej. 08:30 AM): ";
std::getline(std::cin, hora);

// Llamamos a la función que medirá estrictamente la inserción
parqueo.registrar_vehiculo(placa, tipo, hora);
break;
}
case 2:
parqueo.mostrar_vehiculos();
break;
case 3:
parqueo.contar_motos();
break;
case 4:
std::cout << "Saliendo del sistema...\n";
break;
default:
std::cout << "Opcion no valida. Seleccione del 1 al 4.\n";
}
}
}

int main() {
ejecutar_menu();
return 0;
}