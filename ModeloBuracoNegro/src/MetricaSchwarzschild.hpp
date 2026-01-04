#ifndef METRICA_SCHWARZSCHILD_HPP
#define METRICA_SCHWARZSCHILD_HPP

#include "MetricaBase.hpp"
#include "BuracoNegro.hpp"
#include "ConstantesFisicas.hpp"
#include <vector>
#include <string>

namespace ModeloBuracoNegro {

    /**
     * @class MetricaSchwarzschild
     * @brief Implementação detalhada da Métrica de Schwarzschild.
     * 
     * Esta classe é responsável por calcular:
     * 1. O Tensor Métrico g_uv
     * 2. O Tensor Métrico Inverso g^uv
     * 3. Os Símbolos de Christoffel de Segunda Espécie
     * 4. As Equações Geodésicas (derivadas das quadrivelocidades)
     * 
     * A métrica descreve o espaço-tempo vazio fora de uma distribuição esférica de massa sem carga e sem rotação.
     */
    class MetricaSchwarzschild : public MetricaBase {
    private:
        const BuracoNegro& buraco_negro;
        bool debug_mode;

        // Métodos internos para cálculo dos símbolos específicos
        long double calcularGamma_t_tr(long double r, long double rs) const;
        long double calcularGamma_r_tt(long double r, long double rs) const;
        long double calcularGamma_r_rr(long double r, long double rs) const;
        long double calcularGamma_r_phiphi(long double r, long double rs, long double theta) const;
        long double calcularGamma_phi_rphi(long double r, long double rs) const;
        long double calcularGamma_theta_phiphi(long double theta) const;
        // ... outros símbolos se necessário para 3D completo

    public:
        /**
         * @brief Construtor da Métrica.
         * @param bn Referência para o objeto BuracoNegro contendo a massa e Rs.
         * @param debug Se true, imprime detalhes dos cálculos.
         */
        MetricaSchwarzschild(const BuracoNegro& bn, bool debug = false);
        
        /**
         * @brief Destrutor virtual.
         */
        virtual ~MetricaSchwarzschild();

        /**
         * @brief Calcula as acelerações (derivadas das velocidades) para um estado dado.
         * Resolve a equação geodésica: d^2x^u / dtau^2 = - Gamma^u_ab * u^a * u^b
         * 
         * @param atual O estado atual (t, r, theta, phi, ut, ur, utheta, uphi).
         * @return Estado contendo as derivadas (velocidades e acelerações).
         */
        Estado calcularAceleracoes(const Estado& atual) const override;

        /**
         * @brief Retorna o valor do componente g_tt da métrica.
         */
        long double g_tt(long double r) const;

        /**
         * @brief Retorna o valor do componente g_rr da métrica.
         */
        long double g_rr(long double r) const;

        /**
         * @brief Imprime todos os símbolos de Christoffel para um dado raio R.
         * Útil para validação física e debugging.
         */
        void imprimirChristoffel(long double r) const;
    };
}

#endif
