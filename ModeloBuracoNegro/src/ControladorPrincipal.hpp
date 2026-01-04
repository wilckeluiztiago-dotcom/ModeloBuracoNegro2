#ifndef CONTROLADOR_PRINCIPAL_HPP
#define CONTROLADOR_PRINCIPAL_HPP

#include "ConfiguracaoSimulacao.hpp"
#include <memory>
#include <string>

namespace ModeloBuracoNegro {
    
    /**
     * @class ControladorPrincipal
     * @brief Gerenciador central da simulação.
     * 
     * Padrão Facade. Responsável por:
     * 1. Instanciar os objetos de negócio (BuracoNegro, Metrica, Integrador).
     * 2. Gerenciar o loop principal de tempo.
     * 3. Coordenar a exportação de dados.
     * 4. Lidar com exceções e erros.
     */
    class ControladorPrincipal {
    private:
        ConfiguracaoSimulacao config;
        
        // Métodos internos de passos da simulação
        void inicializarComponentes();
        void executarLoopSimulacao();
        void finalizarExportacao();
        
        // Utilitário para exibir cabeçalho
        void imprimirCabecalho() const;

    public:
        ControladorPrincipal(ConfiguracaoSimulacao c);
        ~ControladorPrincipal();

        void executar();
    };
}

#endif
