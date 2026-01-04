#ifndef TERMODINAMICA_BURACO_NEGRO_HPP
#define TERMODINAMICA_BURACO_NEGRO_HPP

#include "BuracoNegro.hpp"
#include <string>

namespace ModeloBuracoNegro {

    /**
     * @class TermodinamicaBuracoNegro
     * @brief Modela os efeitos quânticos semib-clássicos (Radiação de Hawking).
     * 
     * Permite calcular a temperatura, entropia e tempo de evaporação.
     */
    class TermodinamicaBuracoNegro {
    public:
        /**
         * @brief Calcula a Temperatura de Hawking (em Kelvin).
         * T_H = (hbar c^3) / (8 pi G M k_B)
         */
        static long double calcularTemperatura(const BuracoNegro& bn);

        /**
         * @brief Calcula a Luminosidade (Potência irradiada em Watts).
         * L = sigma * A * T^4 (aproximação de corpo negro)
         */
        static long double calcularLuminosidade(const BuracoNegro& bn);

        /**
         * @brief Calcula o tempo estimado para evaporação total (em Anos).
         * t = (5120 pi G^2 M^3) / (hbar c^4)
         */
        static long double calcularTempoEvaporacaoAnos(const BuracoNegro& bn);

        /**
         * @brief Entropia de Bekenstein-Hawking (em J/K ou bits adimensionais).
         * S = (k_B c^3 A) / (4 G hbar)
         */
        static long double calcularEntropia(const BuracoNegro& bn);
        
        /**
         * @brief Gera uma tabela de evolução temporal da evaporação.
         * Retorna string formatada (Markdown).
         */
        static std::string gerarRelatorioEvolucao(const BuracoNegro& bn);
        
        /**
         * @brief Gera dados detalhados da evaporação em etapas (100%, 75%, 50%... 0.0001%).
         * Salva em arquivo CSV e retorna tabela Markdown.
         */
        static std::string gerarTabelaEvaporacao(const BuracoNegro& bn, const std::string& arquivo_saida);
    };
}

#endif
