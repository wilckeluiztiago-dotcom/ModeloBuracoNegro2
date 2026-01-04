#include "BuracoNegro.hpp"
#include <sstream>
#include <iostream>
#include <cmath>

namespace ModeloBuracoNegro {

    // =========================================================================================
    // Construtor
    // =========================================================================================

    /**
     * @details
     * O construtor inicializa o objeto calculando imediatamente as constantes derivadas
     * fundamentais, como o raio de Schwarzschild.
     * 
     * A fórmula utilizada para o raio de Schwarzschild é:
     * \f$ R_s = \frac{2GM}{c^2} \f$
     * 
     * Onde:
     * - G é a constante gravitacional universal.
     * - M é a massa do objeto central.
     * - c é a velocidade da luz no vácuo.
     * 
     * Este raio define a superfície de "não retorno" para qualquer objeto, incluindo a luz.
     */
    BuracoNegro::BuracoNegro(long double massa_em_sois) : massa_solar(massa_em_sois) {
        // Conversão de massa solar para quilogramas
        this->massa_kg = massa_em_sois * MASSA_SOLAR;

        // Cálculo do Raio de Schwarzschild
        // 2 * G * M / c^2
        long double numerador = 2.0L * G * this->massa_kg;
        long double denominador = C * C;
        
        this->raio_schwarzschild = numerador / denominador;

        // Logging interno (em uma aplicação real seria via Logger, mas aqui usamos cout para volume didático)
        // std::cout << "Buraco Negro instanciado. M = " << this->massa_kg << " kg.\n";
    }

    // =========================================================================================
    // Getters e Propriedades Físicas
    // =========================================================================================

    long double BuracoNegro::getMassa() const {
        return this->massa_kg;
    }

    long double BuracoNegro::getMassaSolar() const {
        return this->massa_solar;
    }

    long double BuracoNegro::getRaioSchwarzschild() const {
        return this->raio_schwarzschild;
    }

    /**
     * @details
     * A Esfera de Fótons é a região onde a gravidade é tão intensa que os fótons 
     * (partículas de luz) são forçados a viajar em órbitas circulares instáveis.
     * 
     * Para um buraco negro de Schwarzschild, este raio localiza-se exatamente em:
     * \f$ R_{ph} = 1.5 R_s = \frac{3GM}{c^2} \f$
     * 
     * Qualquer fóton que cruze esta fronteira vindo de fora e perturbe sua órbita radialmente
     * para dentro cairá irremediavelmente no buraco negro.
     */
    long double BuracoNegro::getEsferaFotons() const {
        return 1.5L * this->raio_schwarzschild;
    }

    /**
     * @details
     * A ISCO (Innermost Stable Circular Orbit) é a menor órbita circular na qual uma
     * partícula massiva pode orbitar de forma estável.
     * 
     * Se uma partícula orbitando a ISCO perder o menor momento angular ou for perturbada
     * radialmente para dentro, ela não orbitará mais em uma elipse, mas espiralará
     * rapidamente para dentro do buraco negro.
     * 
     * Para Schwarzschild:
     * \f$ R_{ISCO} = 3 R_s = \frac{6GM}{c^2} \f$
     */
    long double BuracoNegro::getISCO() const {
        return 3.0L * this->raio_schwarzschild;
    }

    std::string BuracoNegro::getDescricao() const {
        std::stringstream ss;
        ss << "Buraco Negro de Schwarzschild [Estático]\n";
        ss << "Massa: " << this->massa_solar << " M_sol (" << this->massa_kg << " kg)\n";
        ss << "Horizonte de Eventos (Rs): " << this->raio_schwarzschild << " m\n";
        return ss.str();
    }
}
