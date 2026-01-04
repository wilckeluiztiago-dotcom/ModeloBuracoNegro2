#include "src/ControladorPrincipal.hpp"
#include "src/ConfiguracaoSimulacao.hpp"
#include <iostream>

int main(int argc, char** argv) {
    // Configurar localidade para garantir pontos decimais corretos, se necessário, mas C++ default é "C" (ponto)
    
    using namespace ModeloBuracoNegro;

    // Configuração
    ConfiguracaoSimulacao config;
    config.massa_buraco_negro_sois = 100.0L;
    // Ajustar passo conforme necessário para precisão vs velocidade
    config.passo_tempo = 0.0001L; 
    // Aumentar número de passos para simulação mais longa e arquivo maior
    config.max_passos = 500000; 

    // Execução
    ControladorPrincipal app(config);
    app.executar();

    return 0;
}
