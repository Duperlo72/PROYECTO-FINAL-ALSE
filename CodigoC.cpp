#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sqlite3.h>
using namespace std;

class Componente {
private:
    int id;
    string nombre;
    string tipo;
    int cantidad;
    string ubicacion;
    string fechaCompra;

public:
    Componente() = default;

    Componente(int id, const string& nombre,
               const string& tipo, int cantidad,
               const string& ubicacion,
               const string& fechaCompra)
        : id(id), nombre(nombre), tipo(tipo),
          cantidad(cantidad), ubicacion(ubicacion),
          fechaCompra(fechaCompra) {}

    int getId() const { return id; }
    string getNombre() const { return nombre; }
    string getTipo() const { return tipo; }
    int getCantidad() const { return cantidad; }
    string getUbicacion() const { return ubicacion; }
    string getFechaCompra() const { return fechaCompra; }

    void setCantidad(int nuevaCantidad) { cantidad = nuevaCantidad; }
};

class Inventario {
private:
    vector<Componente> componentes;

public:
    void agregar(const Componente& c) {
        componentes.push_back(c);
        cout << "Componente agregado: " << c.getNombre() << endl;
    }

    vector<Componente> buscarPorNombre(const string& nombre) {
        vector<Componente> resultado;
        for (const auto& c : componentes)
            if (c.getNombre() == nombre)
                resultado.push_back(c);
        return resultado;
    }

    vector<Componente> getComponentes() const {
        return componentes;
    }
};

class Database {
private:
    sqlite3* db;

public:
    Database() : db(nullptr) {}

    bool conectar(const string& rutaDB) {
        if (sqlite3_open(rutaDB.c_str(), &db) == SQLITE_OK) {
            cout << "Base de datos abierta correctamente." << endl;

            string sql =
                "CREATE TABLE IF NOT EXISTS components ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                "name TEXT,"
                "type TEXT,"
                "quantity INTEGER,"
                "location TEXT,"
                "purchase_date TEXT"
                ");";

            char* errorMsg;
            if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errorMsg) != SQLITE_OK) {
                cout << "Error creando tabla" << errorMsg << endl;
                sqlite3_free(errorMsg);
            }

            return true;
        }
        cout << "Error" << endl;
        return false;
    }

    bool guardarComponente(const Componente& c) {
        string sql =
            "INSERT INTO components (name, type, quantity, location, purchase_date) "
            "VALUES ('" + c.getNombre() + "', '" + c.getTipo() + "', " +
            to_string(c.getCantidad()) + ", '" + c.getUbicacion() +
            "', '" + c.getFechaCompra() + "');";

        char* errorMsg;
        if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errorMsg) == SQLITE_OK) {
            cout << "Componente guardado en SQLite." << endl;
            return true;
        } else {
            cout << "Error guardando componente: " << errorMsg << endl;
            sqlite3_free(errorMsg);
            return false;
        }
    }

    ~Database() {
        if (db) sqlite3_close(db);
    }
};

class Reporte {
public:
    void generarCSV(const vector<Componente>& lista, const string& nombreArchivo) {
        ofstream archivo(nombreArchivo);

        if (!archivo.is_open()) {
            cout << "No se pudo abrir archivo CSV." << endl;
            return;
        }

        archivo << "ID,Nombre,Tipo,Cantidad,Ubicacion,FechaCompra\n";

        for (const auto& c : lista) {
            archivo << c.getId() << ","
                    << c.getNombre() << ","
                    << c.getTipo() << ","
                    << c.getCantidad() << ","
                    << c.getUbicacion() << ","
                    << c.getFechaCompra() << "\n";
        }

        archivo.close();
        cout << "Reporte CSV generado: " << nombreArchivo << endl;
    }
};

void mostrarMenu() {
    cout << "\n===== MENU DE INVENTARIO =====\n";
    cout << "1. Agregar componente\n";
    cout << "2. Buscar componente por nombre\n";
    cout << "3. Mostrar inventario completo\n";
    cout << "4. Generar reporte CSV\n";
    cout << "5. Salir\n";
    cout << "Seleccione una opcion: ";
}

void imprimirComponente(const Componente& c) {
    cout << "ID: " << c.getId()
         << " | Nombre: " << c.getNombre()
         << " | Tipo: " << c.getTipo()
         << " | Cantidad: " << c.getCantidad()
         << " | Ubicacion: " << c.getUbicacion()
         << " | Fecha: " << c.getFechaCompra()
         << endl;
}

int main() {
    cout << "=== Sistema de Inventario C++ ===" << endl;

    Inventario inventario;
    Database db;
    Reporte reporte;

    // Conectar a BD
    if (!db.conectar("inventario.db")) {
        cout << "Error: No se pudo conectar a la base de datos." << endl;
        return 1;
    }

    int opcion = 0;

    while (true) {
        cout << "\n------ MENU ------\n";
        cout << "1. Agregar componente\n";
        cout << "2. Buscar por nombre\n";
        cout << "3. Generar reporte CSV\n";
        cout << "4. Salir\n";
        cout << "Seleccione: ";
        cin >> opcion;
        cin.ignore(); // limpiar buffer

        if (opcion == 1) {
            int id, cantidad;
            string nombre, tipo, ubicacion, fecha;

            cout << "ID: ";
            cin >> id;
            cin.ignore();

            cout << "Nombre: ";
            getline(cin, nombre);

            cout << "Tipo: ";
            getline(cin, tipo);

            cout << "Cantidad: ";
            cin >> cantidad;
            cin.ignore();

            cout << "Ubicacion: ";
            getline(cin, ubicacion);

            cout << "Fecha compra (YYYY-MM-DD): ";
            getline(cin, fecha);

            Componente c(id, nombre, tipo, cantidad, ubicacion, fecha);

            inventario.agregar(c);
            db.guardarComponente(c);

        } else if (opcion == 2) {
            string nombre;
            cout << "Buscar nombre: ";
            cin.ignore();
            getline(cin, nombre);

            auto encontrados = inventario.buscarPorNombre(nombre);

            if (encontrados.empty()) {
                cout << "No se encontraron componentes." << endl;
            } else {
                cout << "Resultados:\n";
                for (const auto& c : encontrados) {
                    cout << "ID: " << c.getId()
                         << " | Nombre: " << c.getNombre()
                         << " | Cantidad: " << c.getCantidad() << endl;
                }
            }

        } else if (opcion == 3) {
            string archivo;
            cout << "Nombre del archivo CSV: ";
            cin >> archivo;

            reporte.generarCSV(inventario.getComponentes(), archivo);

        } else if (opcion == 4) {
            cout << "Saliendo..." << endl;
            break;

        } else {
            cout << "Opcion invalida." << endl;
        }
    }

    return 0;
}