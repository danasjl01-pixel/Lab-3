#include <iostream>
using namespace std;

// ====================== ESTRUCTURA DEL NODO ======================
/*
   Un "Nodo" es como una cajita que guarda información.
   Cada cajita tiene:
   - valor: el número que queremos guardar
   - siguiente: apunta al siguiente nodo (lista simple/circular)
   - LIGAIZQ: apunta al nodo anterior (solo en listas dobles)
   - LIGADER: apunta al nodo siguiente (solo en listas dobles)
*/
struct Nodo {
    int valor;              // El dato que guarda el nodo
    struct Nodo* siguiente; // Enlace para listas simples y circulares
    struct Nodo* LIGAIZQ;   // Enlace hacia atrás (izquierda)
    struct Nodo* LIGADER;   // Enlace hacia adelante (derecha)
};

// ====================== PROTOTIPOS DE FUNCIONES ======================
// Solo declaramos las funciones para que el main las conozca
void insertarFinalSimple(Nodo*& cabeza, int val);
void mostrarListaSimple(Nodo* cabeza);
Nodo* busquedaOrdenada(Nodo* cabeza, int x);           // Actividad 1
Nodo* busquedaRecursiva(Nodo* actual, int x);          // Actividad 2
void convertirACircular(Nodo* cabeza);                 // Actividad 3
void mostrarCircularDosVeces(Nodo* cabeza);            // Actividad 3
void insertarInicioDoble(Nodo*& P, Nodo*& F, int val); // Actividad 4
void mostrarListaDoble(Nodo* P);

// ====================== FUNCIÓN PRINCIPAL (main) ======================
int main() {
    // Punteros para las listas
    Nodo* listaSimple = nullptr;   // Cabeza de la lista simple
    Nodo* listaDobleP = nullptr;   // Puntero al primer nodo (Inicio)
    Nodo* listaDobleF = nullptr;   // Puntero al último nodo (Fin)

    int opcion, valor;

    cout << "=== LABORATORIO #3 - ESTRUCTURAS ENLAZADAS AVANZADAS ===\n\n";

    do {
        cout << "1. Insertar números en lista simple\n";
        cout << "2. Buscar con busqueda ORDENADA \n";
        cout << "3. Buscar con busqueda RECURSIVA \n";
        cout << "4. Convertir a lista CIRCULAR y mostrar 2 vueltas\n";
        cout << "5. Insertar al INICIO en Lista DOBLEMENTE LIGADA \n";
        cout << "6. Mostrar lista doblemente ligada\n";
        cout << "0. Salir\n";
        cout << "Elige una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1:{
                cout << "Ingresa el valor: ";
                cin >> valor;
                insertarFinalSimple(listaSimple, valor);
                cout << "Valor insertado correctamente!\n";
                break;}
            case 2:{
                if(listaSimple == nullptr) {
                    cout << "Primero inserta algunos números (opción 1)\n";
                    break;
                }
                cout << "Qué número quieres buscar? ";
                cin >> valor;
                Nodo* encontrado = busquedaOrdenada(listaSimple, valor);
                if(encontrado)
                    cout << "¡Encontrado! Valor = " << encontrado->valor << endl;
                else
                    cout << "No se encontró el número " << valor << endl;
                break;}
            case 3:{
                if(listaSimple == nullptr) {
                    cout << "Primero inserta números (opción 1)\n"; 
                break;}
                convertirACircular(listaSimple);
                cout << "¡Lista convertida a CIRCULAR!\n";
                mostrarCircularDosVeces(listaSimple);
                break;}
            case 4:{
                cout << "Ingresa el valor para insertar al INICIO:  ";
                cin >> valor;
                insertarInicioDoble(listaDobleP, listaDobleF, valor);
                cout << "Insertado al inicio correctamente!\n";
                break;}
            case 5:{
                if(listaDobleP == nullptr)
                    cout << "Aún no hay nodos en la lista doble...\n";
                else
                    mostrarListaDoble(listaDobleP);
                break;}
            case 6:{
                cout << "¡Gracias por usar el programa del laboratorio!\n";
                break;}
            default:
                cout << "Opción inválida\n";
        }
    } while(opcion != 0);

    return 0;
}

// ====================== FUNCIONES AUXILIARES ======================

// Insertar al final en lista simplemente enlazada
void insertarFinalSimple(Nodo*& cabeza, int val) {
    // Creamos un nuevo nodo
    Nodo* nuevo = new Nodo{val, nullptr, nullptr, nullptr};
    
    // Si la lista está vacía, el nuevo nodo es la cabeza
    if(cabeza == nullptr) {
        cabeza = nuevo;
        return;
    }
    
    // Recorremos hasta el último nodo
    Nodo* temp = cabeza;
    while(temp->siguiente != nullptr) {
        temp = temp->siguiente;
    }
    // Enlazamos el último nodo con el nuevo
    temp->siguiente = nuevo;
}

// Mostrar lista simple
void mostrarListaSimple(Nodo* cabeza) {
    while(cabeza != nullptr) {
        cout << cabeza->valor << " -> ";
        cabeza = cabeza->siguiente;
    }
    cout << "NULL\n";
}

// ==================== ACTIVIDAD 1: BÚSQUEDA ORDENADA ====================
Nodo* busquedaOrdenada(Nodo* cabeza, int x) {
    Nodo* actual = cabeza;
    
    while(actual != nullptr) {
        if(actual->valor == x) 
            return actual;           // Encontrado
        
        if(actual->valor > x) 
            break;                   // Como está ordenada, no hay necesidad de seguir
        
        actual = actual->siguiente;
    }
    return nullptr; // No encontrado
}

// ==================== ACTIVIDAD 2: BÚSQUEDA RECURSIVA ====================
Nodo* busquedaRecursiva(Nodo* actual, int x) {
    // Caso base 1: Llegamos al final y no encontramos
    if(actual == nullptr) 
        return nullptr;
    
    // Caso base 2: Encontramos el valor
    if(actual->valor == x) 
        return actual;
    
    // Optimización: si el valor actual ya es mayor, no seguimos
    if(actual->valor > x) 
        return nullptr;
    
    // Llamada recursiva: buscar en el siguiente nodo
    return busquedaRecursiva(actual->siguiente, x);
}

// ==================== ACTIVIDAD 3: LISTA CIRCULAR ====================
void convertirACircular(Nodo* cabeza) {
    if(cabeza == nullptr) return;
    
    Nodo* temp = cabeza;
    // Ir hasta el último nodo
    while(temp->siguiente != nullptr) {
        temp = temp->siguiente;
    }
    // El último nodo apunta al primero → se hace circular
    temp->siguiente = cabeza;
}

void mostrarCircularDosVeces(Nodo* cabeza) {
    if(cabeza == nullptr) return;
    
    Nodo* temp = cabeza;
    cout << "\nRecorrido circular (2 vueltas completas):\n";
    
    for(int vuelta = 1; vuelta <= 2; vuelta++) {
        cout << "Vuelta " << vuelta << ": ";
        do {
            cout << temp->valor << " -> ";
            temp = temp->siguiente;
        } while(temp != cabeza);
        cout << "(regreso al inicio)\n";
    }
}

// ==================== ACTIVIDAD 4: LISTA DOBLEMENTE LIGADA ====================
void insertarInicioDoble(Nodo*& P, Nodo*& F, int val) {
    // Crear nuevo nodo
    Nodo* nuevo = new Nodo{val, nullptr, nullptr, nullptr};
    
    // Configurar enlaces del nuevo nodo
    nuevo->LIGADER = P;     // Apunta al que antes era el primero
    nuevo->LIGAIZQ = nullptr; // No tiene nodo anterior (es el nuevo primero)
    
    // Si ya había nodos, el antiguo primero ahora apunta hacia atrás
    if(P != nullptr) {
        P->LIGAIZQ = nuevo;
    }
    
    // Actualizar puntero P (siempre apunta al primer nodo)
    P = nuevo;
    
    // Si es el primer nodo de la lista, también actualizamos F
    if(F == nullptr) {
        F = nuevo;
    }
}

void mostrarListaDoble(Nodo* P) {
    cout << "\nLista DOBLEMENTE LIGADA:\n";
    Nodo* temp = P;
    while(temp != nullptr) {
        cout << temp->valor;
        if(temp->LIGADER != nullptr)
            cout << " <-> ";
        temp = temp->LIGADER;
    }
    cout << " NULL\n";
}