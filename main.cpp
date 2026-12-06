#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// ---------------------------------------------------------------
// Clase Computadora: representa un equipo del laboratorio
// ---------------------------------------------------------------
class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;   // en GB
    bool disponible;  // true = libre, false = ocupado
    bool danada;      // true = con danos

public:
    // Todo equipo inicia disponible y sin danos
    Computadora(string codigo, string marca, int memoriaRAM) {
        this->codigo = codigo;
        this->marca = marca;
        this->memoriaRAM = (memoriaRAM > 0) ? memoriaRAM : 1;
        this->disponible = true;
        this->danada = false;
    }

    // ----- Getters -----
    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    // ----- Setters -----
    void setCodigo(string nuevoCodigo) { codigo = nuevoCodigo; }
    void setMarca(string nuevaMarca) { marca = nuevaMarca; }

    // La RAM debe ser mayor que cero
    bool setMemoriaRAM(int nuevaRAM) {
        if (nuevaRAM <= 0) {
            cout << "Error: la RAM debe ser mayor que cero." << endl;
            return false;
        }
        memoriaRAM = nuevaRAM;
        return true;
    }

    void setDisponible(bool valor) { disponible = valor; }
    void setDanada(bool valor) { danada = valor; }

    // ----- Operaciones -----
    // Solo equipos disponibles y sin danos
    void asignar() {
        if (danada) {
            cout << "No se puede asignar: el equipo " << codigo << " esta danado." << endl;
        } else if (!disponible) {
            cout << "No se puede asignar: el equipo " << codigo << " ya esta ocupado." << endl;
        } else {
            disponible = false;
            cout << "Equipo " << codigo << " asignado correctamente." << endl;
        }
    }

    // Solo equipos ocupados
    void liberar() {
        if (disponible) {
            cout << "No se puede liberar: el equipo " << codigo << " no esta ocupado." << endl;
        } else {
            disponible = true;
            cout << "Equipo " << codigo << " liberado correctamente." << endl;
        }
    }

    void reportarDano() {
        if (danada) {
            cout << "El equipo " << codigo << " ya estaba reportado como danado." << endl;
        } else {
            danada = true;
            cout << "Dano reportado en el equipo " << codigo << "." << endl;
        }
    }

    void reparar() {
        if (!danada) {
            cout << "No se puede reparar: el equipo " << codigo << " no esta danado." << endl;
        } else {
            danada = false;
            cout << "Equipo " << codigo << " reparado correctamente." << endl;
        }
    }

    void mostrarInformacion() const {
        cout << "Codigo: " << codigo
             << " | Marca: " << marca
             << " | RAM: " << memoriaRAM << " GB"
             << " | Estado: " << (disponible ? "Disponible" : "Ocupado")
             << " | Dano: " << (danada ? "Si" : "No") << endl;
    }
};

// ---------------------------------------------------------------
// Funciones auxiliares de entrada
// ---------------------------------------------------------------
int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cout << "Entrada invalida. Escriba un numero entero." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string leerTexto(const string& mensaje) {
    string texto;
    do {
        cout << mensaje;
        getline(cin, texto);
        if (texto.empty()) {
            cout << "El campo no puede estar vacio." << endl;
        }
    } while (texto.empty());
    return texto;
}

// Devuelve la posicion del equipo con ese codigo, o -1 si no existe
int buscarEquipo(const vector<Computadora>& lista, const string& codigo) {
    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == codigo) {
            return (int)i;
        }
    }
    return -1;
}

void mostrarMenu(const string& seleccionado) {
    cout << "\n===== LABORATORIO DE INFORMATICA - LOS SABIOS =====" << endl;
    cout << "Equipo seleccionado: " << (seleccionado.empty() ? "(ninguno)" : seleccionado) << endl;
    cout << "1. Elegir equipo" << endl;
    cout << "2. Asignar equipo" << endl;
    cout << "3. Liberar equipo" << endl;
    cout << "4. Reportar dano" << endl;
    cout << "5. Reparar equipo" << endl;
    cout << "6. Mostrar informacion del equipo elegido" << endl;
    cout << "7. Mostrar todos los equipos" << endl;
    cout << "8. Salir" << endl;
}

// ---------------------------------------------------------------
// Programa principal
// ---------------------------------------------------------------
int main() {
    vector<Computadora> equipos;

    cout << "=== REGISTRO DE EQUIPOS (minimo 3) ===" << endl;
    int cantidad;
    do {
        cantidad = leerEntero("Cuantos equipos desea registrar (minimo 3)? ");
        if (cantidad < 3) {
            cout << "Debe registrar al menos 3 equipos." << endl;
        }
    } while (cantidad < 3);

    for (int i = 1; i <= cantidad; i++) {
        cout << "\nEquipo #" << i << endl;

        string codigo;
        bool repetido;
        do {
            codigo = leerTexto("Codigo: ");
            repetido = (buscarEquipo(equipos, codigo) != -1);
            if (repetido) {
                cout << "Ese codigo ya existe. Use otro." << endl;
            }
        } while (repetido);

        string marca = leerTexto("Marca: ");

        int ram;
        do {
            ram = leerEntero("Memoria RAM (GB): ");
            if (ram <= 0) {
                cout << "La RAM debe ser mayor que cero." << endl;
            }
        } while (ram <= 0);

        equipos.push_back(Computadora(codigo, marca, ram));
        cout << "Equipo registrado." << endl;
    }

    int indice = -1;  // posicion del equipo elegido (-1 = ninguno)
    int opcion;

    do {
        mostrarMenu(indice == -1 ? "" : equipos[indice].getCodigo());
        opcion = leerEntero("Seleccione una opcion: ");

        if (opcion >= 2 && opcion <= 6 && indice == -1) {
            cout << "Primero debe elegir un equipo (opcion 1)." << endl;
            continue;
        }

        switch (opcion) {
            case 1: {
                string codigo = leerTexto("Codigo del equipo a elegir: ");
                int pos = buscarEquipo(equipos, codigo);
                if (pos == -1) {
                    cout << "No existe un equipo con el codigo " << codigo << "." << endl;
                } else {
                    indice = pos;
                    cout << "Equipo " << codigo << " seleccionado." << endl;
                }
                break;
            }
            case 2:
                equipos[indice].asignar();
                break;
            case 3:
                equipos[indice].liberar();
                break;
            case 4:
                equipos[indice].reportarDano();
                break;
            case 5:
                equipos[indice].reparar();
                break;
            case 6:
                equipos[indice].mostrarInformacion();
                break;
            case 7:
                cout << "\n--- Lista de equipos ---" << endl;
                for (size_t i = 0; i < equipos.size(); i++) {
                    equipos[i].mostrarInformacion();
                }
                break;
            case 8:
                cout << "Saliendo del programa. Hasta luego." << endl;
                break;
            default:
                cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 8);

    return 0;
}
