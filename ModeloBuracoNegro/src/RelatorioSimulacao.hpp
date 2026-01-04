#ifndef RELATORIO_SIMULACAO_HPP
#define RELATORIO_SIMULACAO_HPP

#include "TiposDados.hpp"
#include "ConfiguracaoSimulacao.hpp"
#include <vector>
#include <string>

namespace ModeloBuracoNegro {

    class RelatorioSimulacao {
    public:
        static void gerarRelatorioFinal(const std::vector<Estado>& historia, 
                                        const ConfiguracaoSimulacao& config,
                                        long double rs);
    };
}

#endif
