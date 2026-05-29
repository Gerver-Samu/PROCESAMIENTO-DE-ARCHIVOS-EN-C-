#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstring>
using namespace std;

struct Alumno {
    int id;
    char nombre[50];
    float nota;
};


void crearArchivoTxt() {
    ofstream archivo("alumnos.txt", ios::app);
    if (!archivo) {
        cout << "Error al abrir archivo alumnos.txt\n";
        return;
    }
    int id;
    string nombre;
    float nota;
    cout << "Ingrese ID: ";
    cin >> id;
    cin.ignore();
    cout << "Ingrese nombre: ";
    getline(cin, nombre);
    cout << "Ingrese nota: ";
    cin >> nota;
    archivo << id << " " << nombre << " " << nota << endl;
    archivo.close();
}

void listarTxt() {
    ifstream archivo("alumnos.txt");
    if (!archivo) {
        cout << "No existe archivo alumnos.txt\n";
        return;
    }
    int id;
    string nombre;
    float nota;
    cout << "\n--- LISTA DE ALUMNOS ---\n";
    while (archivo >> id >> nombre >> nota) {
        cout << "ID: " << id << " | Nombre: " << nombre << " | Nota: " << nota << endl;
    }
    archivo.close();
}


void buscarPorId(int idBuscado) {
    ifstream archivo("alumnos.txt");
    if (!archivo) {
        cout << "No existe archivo alumnos.txt\n";
        return;
    }
    int id;
    string nombre;
    float nota;
    bool encontrado = false;
    while (archivo >> id >> nombre >> nota) {
        if (id == idBuscado) {
            cout << "Encontrado -> ID: " << id << " | Nombre: " << nombre << " | Nota: " << nota << endl;
            encontrado = true;
            break;
        }
    }
    if (!encontrado) cout << "Alumno no encontrado.\n";
    archivo.close();
}


void actualizarNota(int idBuscado, float nuevaNota) {
    ifstream archivo("alumnos.txt");
    ofstream temp("temp.txt");
    if (!archivo || !temp) {
        cout << "Error al abrir archivos.\n";
        return;
    }
    int id;
    string nombre;
    float nota;
    bool actualizado = false;
    while (archivo >> id >> nombre >> nota) {
        if (id == idBuscado) {
            temp << id << " " << nombre << " " << nuevaNota << endl;
            actualizado = true;
        } else {
            temp << id << " " << nombre << " " << nota << endl;
        }
    }
    archivo.close();
    temp.close();
    remove("alumnos.txt");
    rename("temp.txt", "alumnos.txt");
    if (actualizado) cout << "Nota actualizada correctamente.\n";
    else cout << "Alumno no encontrado.\n";
}


void crearArchivoBinario() {
    ifstream archivoTxt("alumnos.txt");
    ofstream archivoBin("alumnos.dat", ios::binary);
    if (!archivoTxt || !archivoBin) {
        cout << "Error al abrir archivos.\n";
        return;
    }
    int id;
    string nombre;
    float nota;
    Alumno a;
    while (archivoTxt >> id >> nombre >> nota) {
        a.id = id;
        strncpy(a.nombre, nombre.c_str(), sizeof(a.nombre));
        a.nombre[sizeof(a.nombre)-1] = '\0';
        a.nota = nota;
        archivoBin.write(reinterpret_cast<char*>(&a), sizeof(Alumno));
    }
    archivoTxt.close();
    archivoBin.close();
    cout << "Archivo binario creado.\n";
}


void leerRegistro(int posicion) {
    ifstream archivoBin("alumnos.dat", ios::binary);
    if (!archivoBin) {
        cout << "No existe archivo alumnos.dat\n";
        return;
    }
    Alumno a;
    archivoBin.seekg(posicion * sizeof(Alumno), ios::beg);
    archivoBin.read(reinterpret_cast<char*>(&a), sizeof(Alumno));
    if (archivoBin) {
        cout << "Registro en posicion " << posicion << " -> ID: " << a.id 
             << " | Nombre: " << a.nombre << " | Nota: " << a.nota << endl;
    } else {
        cout << "No se pudo leer registro.\n";
    }
    archivoBin.close();
}


void listarBinario() {
    ifstream archivoBin("alumnos.dat", ios::binary);
    if (!archivoBin) {
        cout << "No existe archivo alumnos.dat\n";
        return;
    }
    Alumno a;
    cout << "\n--- LISTA BINARIA DE ALUMNOS ---\n";
    while (archivoBin.read(reinterpret_cast<char*>(&a), sizeof(Alumno))) {
        cout << "ID: " << a.id << " | Nombre: " << a.nombre << " | Nota: " << a.nota << endl;
    }
    archivoBin.close();
}

int main() {
    int opcion;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Crear alumno en TXT\n";
        cout << "2. Listar alumnos TXT\n";
        cout << "3. Buscar alumno por ID\n";
        cout << "4. Actualizar nota\n";
        cout << "5. Crear archivo binario\n";
        cout << "6. Leer registro especifico binario\n";
        cout << "7. Listar alumnos binario\n";
        cout << "8. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) crearArchivoTxt();
        else if (opcion == 2) listarTxt();
        else if (opcion == 3) {
            int id;
            cout << "Ingrese ID a buscar: ";
            cin >> id;
            buscarPorId(id);
        }
        else if (opcion == 4) {
            int id;
            float nota;
            cout << "Ingrese ID a actualizar: ";
            cin >> id;
            cout << "Ingrese nueva nota: ";
            cin >> nota;
            actualizarNota(id, nota);
        }
        else if (opcion == 5) crearArchivoBinario();
        else if (opcion == 6) {
            int pos;
            cout << "Ingrese posicion de registro: ";
            cin >> pos;
            leerRegistro(pos);
        }
        else if (opcion == 7) listarBinario();
    } while (opcion != 8);

    cout << "Saliendo...\n";
    return 0;
}