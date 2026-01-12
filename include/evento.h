#ifndef EVENTO_H
#define EVENTO_H

#include <string>
#include <ostream>

/**
 *  @file evento.h
 *  @brief Definición del TDA Evento y del tipo Fecha.
 *
 * Propósito:
 *  Este fichero define los tipos básicos utilizados para representar
 *  una actividad programada en una fecha concreta.
 * 
 * Representación:
 *  - Fecha: día, mes y año.
 *  - Evento: pareja (Fecha, texto descriptivo).
 *
 * Reglas (invariante):
 *  - La fecha debe ser válida a nivel básico.
 *  - La descripción no debe ser nula (si lo es, se normaliza).
 */

using namespace std;

/**
 *  @struct Fecha
 *  @brief Estructura que encapsula una fecha del calendario 
 * 
 * Propósito:
 *  Almacenar una fecha simple compuesta por día, mes y año.
 * 
 * Representación:
 *  - d: día del mes
 *  - m: mes del año
 *  - y: año
 *
 * Invariante:
 *  - y > 0
 *  - 1 <= m <= 12
 *  - 1 <= d <= 31
 */
struct Fecha {
    int d, m, y;

    /**
     *  @brief Constructor de Fecha
     *  @param dd Dia
     *  @param mm Mes
     *  @param yy Año
     *  @post Se crea una fecha con los valores indicados
     *  Complejidad: O(1).
     */
    Fecha(int dd=1, int mm=1, int yy=1970);

    /**
     *  @brief Funcion que comprueba si la fecha cumple el invariante
     *  @return true si la fecha es válida
     *  Complejidad: O(1).
     */
    
    bool esValida() const;

    /**
     *  @brief Funcion de comparacion cronologica
     *  @param otra Fecha con la que comparar
     *  @return true si esta fecha es anterior a otra
     *  Complejidad: O(1).
     */
    bool operator<(const Fecha &otra) const;

    /**
     *  @brief Funcion que comprueba igualdad entre fecha
     *  @param otra Fecha a comparar
     *  @return true si ambas fechas son iguales
     *  Complejidad: O(1)
     */
    bool operator==(const Fecha &otra) const;
};

/**
 *  @brief Funcion que imprime una fecha en formato dd/mm/aaaa
 *  @param otra Fecha a comparar
 *  @return true si ambas fechas son iguales
 *  Complejidad: O(1)
 */
ostream& operator<<(ostream &os, const Fecha &f);

/**
 *  @class Evento.
 *  @brief TDA que modela un evento asociado a una fecha
 *  
 * Propósito:
 *  Representa una ctividad identificada por una fecha y una descripción
 * 
 * Representación:
 *  - fecha: dia en el que tiene lugar el evento
 *  - texto: descripción asociada
 * 
 * Invariante:
 *  - fecha.esValida() == true
 *  - texto no vacio 
 */
class Evento {
private:
    Fecha fecha;
    string texto;

public:
    /**
     *  @brief Constructor por defecto
     *  @post Crea un evento con fecha por defecto y descripción generica
     *  Complejidad: O(1)
     */
    Evento();

    /**
     *  @brief Constructor con parámetros
     *  @param f Fecha del evento
     *  @param t Descripcion del evento
     *  @pre f.esValida() == true
     *  @post Se crea un evento con la fecha y descripción indicadas
     *  Complejidad: O(1)
     */
    Evento(const Fecha &f, const string &t);

    /**
     *  @brief Metodo que obtiene la fecha del evento
     *  @return Fecha asociada al evento
     *  Complejidad: O(1)
     */
    Fecha obtenerFecha() const;

    /**
     *  @brief Metodo que obtiene la descripción del evento
     *  @return Descripción (texto)
     *  Complejidad: O(1)
     */
    string obtenerTexto() const;

    /**
     *  @brief Metodo que comprueba si el evento coincide con una fecha y descripción dados
     *  @param f Fecha a comparar
     *  @param t Descripción a comparar
     *  @return true si ambos coinciden
     *  Complejidad: O(1)
     */
    bool mismoContenido(const Fecha &f, const string &t) const;
};

#endif