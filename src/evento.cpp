#include "evento.h"
#include <iomanip>

using namespace std;

Fecha::Fecha(int dd, int mm, int yy) : d(dd), m(mm), y(yy) {}

bool Fecha::esValida() const {
    return y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= 31;
}

bool Fecha::operator<(const Fecha &o) const {
    if (y != o.y) return y < o.y;
    if (m != o.m) return m < o.m;
    return d < o.d;
}

bool Fecha::operator==(const Fecha &o) const {
    return d==o.d && m==o.m && y==o.y;
}

ostream& operator<<(ostream &os, const Fecha &f) {
    os << setfill('0') << setw(2) << f.d << "/"
       << setw(2) << f.m << "/" << setw(4) << f.y;
    return os;
}

Evento::Evento() : fecha(2,8,1983), texto("Sin descripcion") {}

Evento::Evento(const Fecha &f, const string &t)
    : fecha(f), texto(t.empty() ? "Sin descripcion" : t) {}

Fecha Evento::obtenerFecha() const { return fecha; }
string Evento::obtenerTexto() const { return texto; }

bool Evento::mismoContenido(const Fecha &f, const string &t) const {
    return fecha == f && texto == t;
}