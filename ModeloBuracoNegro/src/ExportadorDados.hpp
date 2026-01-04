#ifndef EXPORTADOR_DADOS_HPP
#define EXPORTADOR_DADOS_HPP

#include <vector>
#include <string>
#include "TiposDados.hpp"

namespace ModeloBuracoNegro {
    class ExportadorDados {
    public:
        virtual ~ExportadorDados() = default;
        virtual void salvarDados(const std::vector<Estado>& dados, const std::string& arquivo) = 0;
    };
}

#endif
