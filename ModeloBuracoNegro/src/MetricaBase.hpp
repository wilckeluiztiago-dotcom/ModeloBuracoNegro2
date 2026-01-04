#ifndef METRICA_BASE_HPP
#define METRICA_BASE_HPP

#include "TiposDados.hpp"

namespace ModeloBuracoNegro {
    class MetricaBase {
    public:
        virtual ~MetricaBase() = default;
        // Calcula os símbolos de Christoffel ou diretamente as acelerações (derivadas das velocidades)
        virtual Estado calcularAceleracoes(const Estado& atual) const = 0;
    };
}

#endif
