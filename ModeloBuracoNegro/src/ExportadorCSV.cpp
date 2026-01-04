#include "ExportadorCSV.hpp"
#include "UtilidadesMatematicas.hpp"
#include "Logger.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>

namespace ModeloBuracoNegro {

    ExportadorCSV::ExportadorCSV() 
        : separador(","), precisao_decimais(14) {
    }

    ExportadorCSV::~ExportadorCSV() {
    }

    void ExportadorCSV::salvarDados(const std::vector<Estado>& dados, const std::string& nome_arquivo) {
        Logger::info("Preparando para salvar arquivo CSV: " + nome_arquivo);
        
        std::ofstream arquivo(nome_arquivo);
        
        if (!arquivo.is_open()) {
            Logger::erro("Falha ao abrir o arquivo " + nome_arquivo + " para escrita.");
            return;
        }

        // Configurar precisão numérica para alta fidelidade (14 dígitos como solicitado)
        arquivo << std::scientific << std::setprecision(precisao_decimais);

        // Escrever Cabeçalho
        arquivo << "tau" << separador 
                << "t" << separador 
                << "r" << separador 
                << "phi" << separador 
                << "ut" << separador
                << "ur" << separador
                << "uphi" << separador
                << "x" << separador 
                << "y" << separador 
                << "z" << "\n";

        long long linhas_escritas = 0;

        for (const auto& s : dados) {
            // Conversão para Cartesianas para facilitar visualização direta
            CoordenadaCartesiana c = UtilidadesMatematicas::converterParaCartesiana(s);
            
            // O tempo próprio (tau) poderia estar sendo rastreado explicitamente. 
            // Como usamos passo fixo e não armazenamos tau no struct (apenas as coordenadas t,r,phi de Schwarzschild),
            // colocamos 0.0 ou poderíamos estimar baseada no índice.
            // Para manter a pureza dos dados do struct Estado:
            
            arquivo << 0.0 << separador // Placeholder para tau acumulado
                    << s.t << separador
                    << s.r << separador
                    << s.phi << separador
                    << s.ut << separador
                    << s.ur << separador
                    << s.uphi << separador
                    << c.x << separador
                    << c.y << separador
                    << c.z << "\n";
            
            linhas_escritas++;
        }
        
        arquivo.close();
        
        std::string msg = "Arquivo salvo com sucesso. Total de linhas: " + std::to_string(linhas_escritas);
        Logger::info(msg);
    }
}
