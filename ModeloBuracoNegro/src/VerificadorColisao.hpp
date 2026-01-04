#ifndef VERIFICADOR_COLISAO_HPP
#define VERIFICADOR_COLISAO_HPP

#include "TiposDados.hpp"
#include "BuracoNegro.hpp"

namespace ModeloBuracoNegro {
    class VerificadorColisao {
    public:
        static bool verificarHorizonteEventos(const Estado& s, const BuracoNegro& bn) {
            // Margem de 1%
            return s.r <= (bn.getRaioSchwarzschild() * 1.01L);
        }
    };
}

#endif
