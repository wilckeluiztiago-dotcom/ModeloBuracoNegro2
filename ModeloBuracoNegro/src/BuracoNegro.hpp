#ifndef BURACO_NEGRO_ENTIDADE_HPP
#define BURACO_NEGRO_ENTIDADE_HPP

#include "ConstantesFisicas.hpp"
#include <string>

namespace ModeloBuracoNegro {

    /**
     * @class BuracoNegro
     * @brief Representação de um Buraco Negro de Schwarzschild.
     * 
     * Esta classe encapsula as propriedades físicas e geométricas fundamentais
     * de um buraco negro estático, esfericamente simétrico e sem carga.
     * 
     * Principais características modeladas:
     * - Massa (M)
     * - Raio de Schwarzschild (Rs = 2GM/c^2)
     * - Raio da Esfera de Fótons (Rp = 1.5 Rs)
     * - Raio da Órbita Estável Mínima (ISCO = 3 Rs)
     */
    class BuracoNegro {
    private:
        long double massa_kg;       ///< Massa do buraco negro em quilogramas
        long double massa_solar;    ///< Massa do buraco negro em massas solares
        long double raio_schwarzschild; ///< O horizonte de eventos

    public:
        /**
         * @brief Construtor padrão.
         * @param massa_em_sois Massa do objeto em unidades de massa solar.
         */
        BuracoNegro(long double massa_em_sois);
        
        // --- Getters ---

        /**
         * @brief Retorna a massa em Kg.
         */
        long double getMassa() const;

        /**
         * @brief Retorna a massa em unidades solares.
         */
        long double getMassaSolar() const;

        /**
         * @brief Retorna o raio do horizonte de eventos (Rs).
         */
        long double getRaioSchwarzschild() const;

        /**
         * @brief Retorna o raio da esfera de fótons (última órbita instável para luz).
         */
        long double getEsferaFotons() const;

        /**
         * @brief Retorna o raio da órbita circular estável mais interna (ISCO).
         */
        long double getISCO() const;

        /**
         * @brief Retorna uma descrição textual do objeto (string formatada em português).
         */
        std::string getDescricao() const;
    };
}

#endif
