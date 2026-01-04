#ifndef EXPORTADOR_CSV_HPP
#define EXPORTADOR_CSV_HPP

#include "ExportadorDados.hpp"
#include <string>
#include <vector>

namespace ModeloBuracoNegro {
    
    /**
     * @class ExportadorCSV
     * @brief Exportador concreto para formato CSV (Comma Separated Values).
     * 
     * Gera arquivos compatíveis com Pandas, Excel, Gnuplot, etc.
     * Cabeçalho padrão: tau, t, r, phi, x, y, z
     */
    class ExportadorCSV : public ExportadorDados {
    private:
        std::string separador;
        int precisao_decimais;

    public:
        ExportadorCSV();
        virtual ~ExportadorCSV();

        void salvarDados(const std::vector<Estado>& dados, const std::string& nome_arquivo) override;
    };
}

#endif
