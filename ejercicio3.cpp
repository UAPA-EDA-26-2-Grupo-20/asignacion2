#include <iostream>
#include <string>
#include <chrono>

using namespace std;

// Estructura básica del nodo para la lista doble
struct Nodo {
    string url;
    string hora;
    Nodo* sig;
    Nodo* ant;

    Nodo(string u, string h) {
        url = u;
        hora = h;
        sig = nullptr;
        ant = nullptr;
    }
};

class Historial {
private:
    Nodo* primero;
    Nodo* ultimo;
    Nodo* actual;

public:
    Historial() {
        primero = nullptr;
        ultimo = nullptr;
        actual = nullptr;
    }

    // a) Insertar cada nueva visita al final de la lista.
    void visitarPagina(string url, string hora) {
        auto t_inicio = chrono::high_resolution_clock::now();

        Nodo* nuevo = new Nodo(url, hora);

        if (primero == nullptr) {
            primero = nuevo;
            ultimo = nuevo;
            actual = nuevo; // Al ser la primera página, se asigna aquí por defecto
        } else {
            // Si el usuario retrocedió y mete una URL nueva, borramos lo que quedó "adelante"
            if (actual != ultimo) {
                Nodo* viajero = actual->sig;
                actual->sig = nullptr;
                ultimo = actual;

                // Limpieza de memoria del futuro descartado
                while (viajero != nullptr) {
                    Nodo* temp = viajero->sig;
                    delete viajero;
                    viajero = temp;
                }
            }

            // Enganchar el nuevo nodo al final
            ultimo->sig = nuevo;
            nuevo->ant = ultimo;
            ultimo = nuevo;
        }

        auto t_fin = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> total = t_fin - t_inicio;
        cout << "[OK] Pagina guardada en historial. (Tardo: " << total.count() << " ms)\n";
    }

    // b) Permitir al usuario desplazarse hacia adelante o atrás desde la página actual.
    void irAtras() {
        auto t_inicio = chrono::high_resolution_clock::now();

        if (actual != nullptr && actual->ant != nullptr) {
            actual = actual->ant;
            cout << "-> Retrocediste a: " << actual->url << "\n";
        } else {
            cout << "[!] Alerta: No hay paginas atras.\n";
        }

        auto t_fin = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> total = t_fin - t_inicio;
        cout << "(Tiempo operacion: " << total.count() << " ms)\n";
    }

    void irAdelante() {
        auto t_inicio = chrono::high_resolution_clock::now();

        if (actual != nullptr && actual->sig != nullptr) {
            actual = actual->sig;
            cout << "-> Avanzaste a: " << actual->url << "\n";
        } else {
            cout << "[!] Alerta: Ya estas en la ultima pagina visitada.\n";
        }

        auto t_fin = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> total = t_fin - t_inicio;
        cout << "(Tiempo operacion: " << total.count() << " ms)\n";
    }

    // c) Eliminar una URL específica del historial.
    void borrarPagina(string urlTarget) {
        auto t_inicio = chrono::high_resolution_clock::now();
        
        Nodo* aux = primero;
        bool exito = false;

        while (aux != nullptr) {
            if (aux->url == urlTarget) {
                exito = true;
                
                // Si justo borramos donde está parado el usuario, lo movemos
                if (actual == aux) {
                    if (aux->ant) actual = aux->ant;
                    else actual = aux->sig;
                }

                // Descomponer enlaces de la lista doble
                if (aux == primero) {
                    primero = aux->sig;
                    if (primero) primero->ant = nullptr;
                } else if (aux == ultimo) {
                    ultimo = aux->ant;
                    if (ultimo) ultimo->sig = nullptr;
                } else {
                    aux->ant->sig = aux->sig;
                    aux->sig->ant = aux->ant;
                }

                Nodo* borrar = aux;
                aux = aux->sig; // Movernos antes de romper el nodo
                delete borrar;
                
                cout << "[Eliminado]: " << urlTarget << " fuera del historial.\n";
            } else {
                aux = aux->sig;
            }
        }

        if (!exito) {
            cout << "[X] No se encontro '" << urlTarget << "' en el registro.\n";
        }

        auto t_fin = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> total = t_fin - t_inicio;
        cout << "(Tiempo operacion: " << total.count() << " ms)\n";
    }

    // d) Mostrar el historial completo en orden cronológico inverso (última a primera visita).
    void imprimirInverso() {
        auto t_inicio = chrono::high_resolution_clock::now();

        if (ultimo == nullptr) {
            cout << "Historial vacio.\n";
            return;
        }

        cout << "\n--- HISTORIAL DE NAVEGACION (Reciente primero) ---\n";
        Nodo* temp = ultimo;
        while (temp != nullptr) {
            cout << " * [" << temp->hora << "] " << temp->url;
            if (temp == actual) {
                cout << "  <--- [Viendo ahora]";
            }
            cout << "\n";
            temp = temp->ant;
        }
        cout << "-------------------------------------------------\n";

        auto t_fin = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> total = t_fin - t_inicio;
        cout << "(Tiempo operacion: " << total.count() << " ms)\n";
    }

    string obtenerActual() {
        return (actual != nullptr) ? actual->url : "Ninguna (Vacio)";
    }

    // Destructor para limpiar todo al cerrar
    ~Historial() {
        Nodo* temp = primero;
        while (temp != nullptr) {
            Nodo* proximo = temp->sig;
            delete temp;
            temp = proximo;
        }
    }
};

int main() {
    // e) Calcular el tiempo de ejecución de cada función y el tiempo total del programa.
    auto inicio_global = chrono::high_resolution_clock::now();
    Historial nav;
    int op;
    string direccion, tiempo;

    do {
        cout << "\n=========================================\n";
        cout << " PANTALLA ACTUAL: " << nav.obtenerActual() << "\n";
        cout << "=========================================\n";
        cout << "1.  Insertar cada nueva visita al final de la lista.\n";
        cout << "2.  Desplazarse hacia atras desde la pagina actual.\n";
        cout << "3.  Desplazarse hacia adelante desde la pagina actual.\n";
        cout << "4.  Eliminar una URL especifica del historial.\n";
        cout << "5.  Mostrar el historial completo en orden cronologico inverso.\n";
        cout << "6. Salir del programa\n";
        cout << "Elige una opcion: ";
        cin >> op;

        switch (op) {
            case 1:
                cout << "Escribe la URL: ";
                cin >> direccion;
                cout << "Hora actual (hh:mm): ";
                cin >> tiempo;
                nav.visitarPagina(direccion, tiempo);
                break;
            case 2:
                nav.irAtras();
                break;
            case 3:
                nav.irAdelante();
                break;
            case 4:
                cout << "URL a remover: ";
                cin >> direccion;
                nav.borrarPagina(direccion);
                break;
            case 5:
                nav.imprimirInverso();
                break;
            case 6:
                cout << "Cerrando programa...\n";
                break;
            default:
                cout << "Opcion no valida, intenta de nuevo.\n";
        }
    } while (op != 6);

    auto fin_global = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> total_programa = fin_global - inicio_global;
    cout << "\n=============================================\n";
    cout << " TIEMPO TOTAL DE EJECUCION: " << total_programa.count() << " ms\n";
    cout << "=============================================\n";

    return 0;
}