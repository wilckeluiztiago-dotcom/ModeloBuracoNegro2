#include "TermodinamicaBuracoNegro.hpp"
#include "ConstantesFisicas.hpp"
#include <cmath>
#include <sstream>
#include <iomanip>
#include <vector>
#include <fstream>

namespace ModeloBuracoNegro {

    long double TermodinamicaBuracoNegro::calcularTemperatura(const BuracoNegro& bn) {
        // T_H = (hbar * c^3) / (8 * pi * G * M * k_B)
        long double numerador = H_BAR * std::pow(C, 3);
        long double massa = bn.getMassa();
        long double denominador = 8.0L * M_PI * G * massa * K_B;
        
        return numerador / denominador;
    }

    long double TermodinamicaBuracoNegro::calcularLuminosidade(const BuracoNegro& bn) {
        // P = A * sigma * T^4
        // A (Area do Horizonte) = 4 * pi * Rs^2
        long double rs = bn.getRaioSchwarzschild();
        long double area = 4.0L * M_PI * rs * rs;
        long double temp = calcularTemperatura(bn);
        
        // Fator de corpo cinza (Gray body factor) seria necessário para exatidão,
        // mas assumimos corpo negro ideal para esta ordem de magnitude.
        return area * SIGMA_SB * std::pow(temp, 4);
    }

    long double TermodinamicaBuracoNegro::calcularTempoEvaporacaoAnos(const BuracoNegro& bn) {
        // t_evap = (5120 * pi * G^2 * M^3) / (hbar * c^4)
        long double massa = bn.getMassa();
        
        long double numerador = 5120.0L * M_PI * G * G * std::pow(massa, 3);
        long double denominador = H_BAR * std::pow(C, 4);
        
        long double segundos = numerador / denominador;
        long double anos = segundos / (365.25L * 24.0L * 3600.0L);
        
        return anos;
    }

    long double TermodinamicaBuracoNegro::calcularEntropia(const BuracoNegro& bn) {
        // S = k_B * (A / (4 * lp^2)) onde lp é comprimento de Planck
        // S = (k_B * c^3 * A) / (4 * G * hbar)
        long double rs = bn.getRaioSchwarzschild();
        long double area = 4.0L * M_PI * rs * rs;
        
        long double num = K_B * std::pow(C, 3) * area;
        long double den = 4.0L * G * H_BAR;
        
        return num / den;
    }

    std::string TermodinamicaBuracoNegro::gerarRelatorioEvolucao(const BuracoNegro& bn) {
        std::stringstream ss;
        long double t_kelvin = calcularTemperatura(bn);
        long double t_vida = calcularTempoEvaporacaoAnos(bn);
        long double luminosidade = calcularLuminosidade(bn);
        long double entropia = calcularEntropia(bn);

        ss << std::scientific << std::setprecision(4);
        ss << "### Análise Termodinâmica (Radiação de Hawking)\n";
        ss << "- **Temperatura de Hawking:** " << t_kelvin << " K (Extremamente frio)\n";
        ss << "- **Entropia (Bekenstein):** " << entropia << " J/K\n";
        ss << "- **Luminosidade:** " << luminosidade << " Watts\n";
        ss << "- **Tempo de Evaporação Total:** " << t_vida << " Anos\n";
        
        ss << "\n**Nota:** Para um buraco negro de " << bn.getMassaSolar() << " massas solares,\n";
        ss << "a temperatura é muito menor que a do fundo cósmico de micro-ondas (2.7K),\n";
        ss << "portanto ele atualmente ganha massa absorvendo radiação em vez de evaporar.\n";

        return ss.str();
    }

    std::string TermodinamicaBuracoNegro::gerarTabelaEvaporacao(const BuracoNegro& bn, const std::string& arquivo_saida) {
        std::vector<long double> fracoes_massa = {1.0, 0.9, 0.75, 0.5, 0.25, 0.1, 0.01, 1e-5, 1e-15};
        long double massa_inicial = bn.getMassa();
        long double tempo_vida_total = calcularTempoEvaporacaoAnos(bn); // Proporcional a M^3
        
        std::ofstream csv(arquivo_saida);
        csv << "fracao_massa,massa_kg,tempo_restante_anos,temperatura_K,luminosidade_W,raio_schwarzschild_m\n";
        csv << std::scientific << std::setprecision(6);

        std::stringstream md;
        md << "### Tabela de Evolução da Evaporação\n\n";
        md << "| Fração Massa | Massa (kg) | Tempo Restante (Anos) | Temperatura (K) | Raio Rs (m) |\n";
        md << "| :--- | :--- | :--- | :--- | :--- |\n";
        
        md << std::scientific << std::setprecision(3);

        for (long double f : fracoes_massa) {
            long double m_atual = massa_inicial * f;
            
            // Criar objeto temporário para calculos
            long double m_sois_atual = m_atual / MASSA_SOLAR;
            BuracoNegro bn_temp(m_sois_atual);
            
            long double t_restante = calcularTempoEvaporacaoAnos(bn_temp);
            long double temp = calcularTemperatura(bn_temp);
            long double lum = calcularLuminosidade(bn_temp);
            long double rs = bn_temp.getRaioSchwarzschild();

            csv << f << "," << m_atual << "," << t_restante << "," << temp << "," << lum << "," << rs << "\n";
            md << "| " << (f * 100.0) << "% | " << m_atual << " | " << t_restante << " | " << temp << " | " << rs << " |\n";
        }
        
        csv.close();
        return md.str();
    }
}
