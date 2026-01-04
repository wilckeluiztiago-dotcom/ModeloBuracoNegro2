#ifndef CALCULADORA_TENSOR_RIEMANN_HPP
#define CALCULADORA_TENSOR_RIEMANN_HPP

#include "TiposDados.hpp"
#include "MetricaSchwarzschild.hpp"
#include <string>
#include <vector>

namespace ModeloBuracoNegro {
    
    /**
     * @class CalculadoraTensorRiemann
     * @brief Responsável por calcular os componentes do Tensor de Curvatura de Riemann.
     * 
     * O tensor de Riemann R^rho_sigma,mu,nu codifica a curvatura do espaço-tempo.
     * Em 4 dimensões, possui 256 componentes, mas devido às simetrias, apenas 20 são independentes.
     * 
     * Esta classe realiza o cálculo explícito dos componentes não nulos para a métrica de Schwarzschild.
     */
    class CalculadoraTensorRiemann {
    private:
        const MetricaSchwarzschild& metrica;

    public:
        CalculadoraTensorRiemann(const MetricaSchwarzschild& m);

        /**
         * @brief Calcula e descreve os componentes não nulos do tensor em um dado ponto (r, theta).
         * @return Uma lista de strings descrevendo cada componente não nulo.
         */
        std::vector<std::string> calcularComponentes(long double r) const;
        
        // Componentes individuais específicos (R^t_rtr, etc.)
        long double R_t_rtr(long double r, long double rs) const;
        long double R_t_thtth(long double r, long double rs) const;
        long double R_t_php(long double r, long double rs, long double theta) const;
        long double R_r_thrth(long double r, long double rs) const;
        long double R_r_phrph(long double r, long double rs, long double theta) const;
        long double R_th_phthph(long double r, long double rs, long double theta) const;

        /**
         * @brief Verifica a vacuidade (Ricci = 0).
         */
        bool verificarVacuo(long double r) const;
    };
}

#endif
