#include "arbol_eventos.h"
#include <fstream>
#include <sstream>

using namespace std;

ArbolEventos::ListaEventos::ListaEventos()
    : datos(nullptr), nelem(0), capacidad(0) {}

ArbolEventos::ListaEventos::ListaEventos(const ListaEventos &otro)
    : datos(nullptr), nelem(0), capacidad(0) {
    if (otro.nelem > 0) {
        capacidad = otro.nelem;
        datos = new Evento[capacidad];
        for (size_t i = 0; i < otro.nelem; ++i)
            datos[i] = otro.datos[i];
        nelem = otro.nelem;
    }
}

ArbolEventos::ListaEventos&
ArbolEventos::ListaEventos::operator=(const ListaEventos &otro) {
    if (this == &otro) return *this;

    delete[] datos;
    datos = nullptr;
    nelem = capacidad = 0;

    if (otro.nelem > 0) {
        capacidad = otro.nelem;
        datos = new Evento[capacidad];
        for (size_t i = 0; i < otro.nelem; ++i)
            datos[i] = otro.datos[i];
        nelem = otro.nelem;
    }
    return *this;
}

ArbolEventos::ListaEventos::~ListaEventos() {
    delete[] datos;
}

void ArbolEventos::ListaEventos::redimensionar(size_t nueva_cap) {
    Evento *nuevo = new Evento[nueva_cap];
    for (size_t i = 0; i < nelem; ++i)
        nuevo[i] = datos[i];
    delete[] datos;
    datos = nuevo;
    capacidad = nueva_cap;
}

void ArbolEventos::ListaEventos::push_back(const Evento &e) {
    if (nelem == capacidad) {
        size_t nueva_cap = (capacidad == 0 ? 4 : capacidad * 2);
        redimensionar(nueva_cap);
    }
    datos[nelem++] = e;
}

ArbolEventos::Nodo::Nodo(const Fecha &f, Nodo *p)
    : clave(f), primero(nullptr), ultimo(nullptr),
      izq(nullptr), der(nullptr), padre(p) {}

ArbolEventos::ArbolEventos() : raiz(nullptr) {}

ArbolEventos::~ArbolEventos() {
    vaciar();
}

void ArbolEventos::liberar(Nodo *n) {
    if (!n) return;

    liberar(n->izq);
    liberar(n->der);

    NodoCola *c = n->primero;
    while (c) {
        NodoCola *aux = c;
        c = c->sig;
        delete aux;
    }
    delete n;
}

void ArbolEventos::vaciar() {
    liberar(raiz);
    raiz = nullptr;
}

ArbolEventos::Nodo*
ArbolEventos::buscarNodo(Nodo *n, const Fecha &f) const {
    if (!n) return nullptr;
    if (f < n->clave) return buscarNodo(n->izq, f);
    if (n->clave < f) return buscarNodo(n->der, f);
    return n;
}

ArbolEventos::Nodo*
ArbolEventos::insertarRec(Nodo *n, const Evento &e, Nodo *padre) {
    if (!n) {
        Nodo *nuevo = new Nodo(e.obtenerFecha(), padre);
        NodoCola *c = new NodoCola(e);
        nuevo->primero = nuevo->ultimo = c;
        return nuevo;
    }

    if (e.obtenerFecha() < n->clave)
        n->izq = insertarRec(n->izq, e, n);
    else if (n->clave < e.obtenerFecha())
        n->der = insertarRec(n->der, e, n);
    else {
        NodoCola *c = new NodoCola(e);
        n->ultimo->sig = c;
        n->ultimo = c;
    }
    return n;
}

void ArbolEventos::insertar(const Evento &e) {
    if (!e.obtenerFecha().esValida()) return;
    raiz = insertarRec(raiz, e, nullptr);
}

int ArbolEventos::contarRec(Nodo *n) const {
    if (!n) return 0;
    int total = contarRec(n->izq) + contarRec(n->der);
    for (NodoCola *c = n->primero; c; c = c->sig)
        ++total;
    return total;
}

int ArbolEventos::contarEventos() const {
    return contarRec(raiz);
}

bool ArbolEventos::borrarEvento(const Fecha &f, const string &texto) {
    Nodo *n = buscarNodo(raiz, f);
    if (!n) return false;

    NodoCola *ant = nullptr;
    NodoCola *act = n->primero;

    while (act) {
        if (act->ev.mismoContenido(f, texto)) {
            if (ant) ant->sig = act->sig;
            else n->primero = act->sig;
            if (act == n->ultimo) n->ultimo = ant;
            delete act;
            return true;
        }
        ant = act;
        act = act->sig;
    }
    return false;
}

bool ArbolEventos::cargarFichero(const string &ruta) {
    ifstream f(ruta);
    if (!f) return false;

    string linea;
    while (getline(f, linea)) {
        if (linea.empty() || linea[0] == '#') continue;
        istringstream iss(linea);
        int d, m, y;
        if (!(iss >> d >> m >> y)) continue;
        string texto;
        getline(iss, texto);
        if (!texto.empty() && texto[0] == ' ')
            texto.erase(0, 1);
        insertar(Evento(Fecha(d, m, y), texto));
    }
    return true;
}

void ArbolEventos::inorden(Nodo *n, ListaEventos &out) const {
    if (!n) return;
    inorden(n->izq, out);
    for (NodoCola *c = n->primero; c; c = c->sig)
        out.push_back(c->ev);
    inorden(n->der, out);
}

ArbolEventos::ListaEventos ArbolEventos::listarInorden() const {
    ListaEventos v;
    inorden(raiz, v);
    return v;
}

bool ArbolEventos::comprobarABB(Nodo *n, const Fecha *min, const Fecha *max) const {
    if (!n) return true;
    if ((min && !(*min < n->clave)) || (max && !(n->clave < *max)))
        return false;
    return comprobarABB(n->izq, min, &n->clave) &&
           comprobarABB(n->der, &n->clave, max);
}

bool ArbolEventos::invarianteCorrecto() const {
    return comprobarABB(raiz, nullptr, nullptr);
}