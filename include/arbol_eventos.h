#ifndef ARBOL_EVENTOS_H
#define ARBOL_EVENTOS_H

#include "evento.h"
#include <string>
#include <cstddef>

/**
 * @file arbol_eventos.h
 * @brief TDA ArbolEventos implementado como ABB con FIFO por fecha.
 *
 * Cada nodo del arbol representa una fecha distinta y contiene
 * una cola FIFO de eventos asociados a dicha fecha.
 *
 * Invariante:
 * - El arbol cumple la propiedad de ABB respecto a la fecha.
 * - Todos los eventos de un nodo tienen la misma fecha.
 * - Los eventos de un nodo se almacenan en orden FIFO.
 */
class ArbolEventos {
public:
    /**
     * @class ListaEventos
     * @brief Contenedor dinámico de eventos (sustituto de vector).
     *
     * Se utiliza para devolver listados ordenados de eventos.
     * Gestiona memoria dinámica manualmente usando new/delete.
     */
    class ListaEventos {
    private:
        Evento *datos;
        std::size_t nelem;
        std::size_t capacidad;

        /**
         * @brief Redimensiona el array dinámico.
         * @param nueva_cap Nueva capacidad solicitada.
         */
        void redimensionar(std::size_t nueva_cap);

    public:
        ListaEventos();
        ListaEventos(const ListaEventos &otro);
        ListaEventos& operator=(const ListaEventos &otro);
        ~ListaEventos();

        bool empty() const { return nelem == 0; }
        std::size_t size() const { return nelem; }

        /**
         * @brief Inserta un evento al final.
         */
        void push_back(const Evento &e);

        Evento* begin() { return datos; }
        Evento* end() { return datos + nelem; }
        const Evento* begin() const { return datos; }
        const Evento* end() const { return datos + nelem; }
    };

private:
    struct NodoCola {
        Evento ev;
        NodoCola *sig;
        NodoCola(const Evento &e) : ev(e), sig(nullptr) {}
    };

    struct Nodo {
        Fecha clave;
        NodoCola *primero;
        NodoCola *ultimo;
        Nodo *izq;
        Nodo *der;
        Nodo *padre;

        Nodo(const Fecha &f, Nodo *p);
    };

    Nodo *raiz;

    void liberar(Nodo *n);
    Nodo* insertarRec(Nodo *n, const Evento &e, Nodo *padre);
    Nodo* buscarNodo(Nodo *n, const Fecha &f) const;
    void inorden(Nodo *n, ListaEventos &out) const;
    int contarRec(Nodo *n) const;
    bool comprobarABB(Nodo *n, const Fecha *min, const Fecha *max) const;

public:
    ArbolEventos();
    ~ArbolEventos();

    void insertar(const Evento &e);
    int contarEventos() const;
    bool borrarEvento(const Fecha &f, const std::string &texto);
    bool cargarFichero(const std::string &ruta);
    ListaEventos listarInorden() const;
    bool invarianteCorrecto() const;
    void vaciar();
};

#endif