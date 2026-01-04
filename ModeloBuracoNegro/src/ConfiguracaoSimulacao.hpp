#ifndef CONFIGURACAO_SIMULACAO_HPP
#define CONFIGURACAO_SIMULACAO_HPP

namespace ModeloBuracoNegro {
    struct ConfiguracaoSimulacao {
        long double massa_buraco_negro_sois;
        long double passo_tempo;
        int max_passos;
        bool usar_precisao_dupla; // Placeholder
        
        ConfiguracaoSimulacao() 
            : massa_buraco_negro_sois(100.0L), 
              passo_tempo(0.1L), 
              max_passos(100000), 
              usar_precisao_dupla(true) {}
    };
}

#endif
