#ifndef INTEGRADOR_RK4_HPP
#define INTEGRADOR_RK4_HPP

#include "IntegradorBase.hpp"

namespace ModeloBuracoNegro {

    /**
     * @class IntegradorRK4
     * @brief Implementação do método Runge-Kutta de 4ª Ordem (Clássico).
     * 
     * O RK4 é um método de passo fixo com erro local de ordem O(h^5) e erro global de ordem O(h^4).
     * É amplamente utilizado em simulações gravitacionais devido ao seu bom balanço entre precisão e custo computacional.
     */
    class IntegradorRK4 : public IntegradorBase {
    private:
        // Métodos auxiliares para álgebra de vetores de estado
        Estado multiplicarEstado(const Estado& e, long double escalar) const;
        Estado somarEstados(const Estado& a, const Estado& b) const;
        
    public:
        IntegradorRK4(const MetricaBase& m);
        virtual ~IntegradorRK4();

        Estado proximoPasso(const Estado& atual, long double dt) override;
    };
}

#endif
