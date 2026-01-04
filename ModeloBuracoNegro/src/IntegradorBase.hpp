#ifndef INTEGRADOR_BASE_HPP
#define INTEGRADOR_BASE_HPP

#include "TiposDados.hpp"
#include "MetricaBase.hpp"
#include <iostream>

namespace ModeloBuracoNegro {
    
    /**
     * @class IntegradorBase
     * @brief Classe base abstrata para algoritmos de integração numérica de EDOs.
     * 
     * Define a interface comum que todos os integradores (RK4, Verlet, Euler, etc.) devem seguir.
     * Mantém uma referência para a Métrica física que fornece as equações diferenciais.
     */
    class IntegradorBase {
    protected:
        const MetricaBase& metrica;
        long long passos_calculados;

    public:
        /**
         * @brief Construtor
         * @param m Referência polimórfica para a métrica
         */
        IntegradorBase(const MetricaBase& m);
        
        virtual ~IntegradorBase();

        /**
         * @brief Calcula o estado do sistema após um passo de tempo dt.
         * @param atual Estado inicial do passo.
         * @param dt Tamanho do passo de integração.
         * @return Novo estado calculado.
         */
        virtual Estado proximoPasso(const Estado& atual, long double dt) = 0;

        /**
         * @brief Retorna o total de passos calculados desde a criação.
         */
        long long getTotalPassos() const;
    };
}

#endif
