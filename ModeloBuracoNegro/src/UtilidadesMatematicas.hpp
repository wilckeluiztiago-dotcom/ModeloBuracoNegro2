#ifndef UTILIDADES_MATEMATICAS_HPP
#define UTILIDADES_MATEMATICAS_HPP

#include <cmath>
#include "TiposDados.hpp"

namespace ModeloBuracoNegro {
    class UtilidadesMatematicas {
    public:
        static long double quadrado(long double x) {
            return x * x;
        }
        
        static CoordenadaCartesiana converterParaCartesiana(const Estado& e) {
            CoordenadaCartesiana c;
            c.x = e.r * std::sin(e.theta) * std::cos(e.phi);
            c.y = e.r * std::sin(e.theta) * std::sin(e.phi);
            c.z = e.r * std::cos(e.theta);
            return c;
        }
    };
}

#endif
