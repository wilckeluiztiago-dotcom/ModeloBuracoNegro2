#include "ControladorPrincipal.hpp"
#include "BuracoNegro.hpp"
#include "MetricaSchwarzschild.hpp"
#include "IntegradorRK4.hpp"
#include "GeradorCondicoesIniciais.hpp"
#include "ExportadorCSV.hpp"
#include "VerificadorColisao.hpp"
#include "Logger.hpp"
#include "ConstantesFisicas.hpp"
#include "CalculadoraTensorRiemann.hpp" // Novo
#include "RelatorioSimulacao.hpp"       // Novo

#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>

namespace ModeloBuracoNegro {

    ControladorPrincipal::ControladorPrincipal(ConfiguracaoSimulacao c) 
        : config(c) {
    }

    ControladorPrincipal::~ControladorPrincipal() {
    }

    void ControladorPrincipal::imprimirCabecalho() const {
        std::cout << "==========================================================\n";
        std::cout << "   SIMULAÇÃO DE BURACO NEGRO - MODELO MATEMÁTICO          \n";
        std::cout << "==========================================================\n";
        std::cout << "Autor: Luiz Tiago Wilcke\n";
        std::cout << "Massa do Buraco Negro: " << config.massa_buraco_negro_sois << " massas solares\n";
        std::cout << "Passo de Tempo (dtau): " << config.passo_tempo << " s\n";
        std::cout << "Máximo de Passos:      " << config.max_passos << "\n";
        std::cout << "==========================================================\n\n";
    }

    void ControladorPrincipal::executar() {
        try {
            imprimirCabecalho();
            Logger::info("Iniciando rotina execução...");
            
            auto inicio_real = std::chrono::high_resolution_clock::now();

            executarLoopSimulacao();
            
            auto fim_real = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> duracao = fim_real - inicio_real;
            
            Logger::info("Execução completa em " + std::to_string(duracao.count()) + " segundos.");

        } catch (const std::exception& e) {
            Logger::erro(std::string("Exceção FATAL capturada: ") + e.what());
        } catch (...) {
            Logger::erro("Erro desconhecido capturado!");
        }
    }

    void ControladorPrincipal::executarLoopSimulacao() {
        // 1. Instanciação do Universo Físico
        Logger::info("Criando o Buraco Negro...");
        BuracoNegro bn(config.massa_buraco_negro_sois);
        
        long double rs = bn.getRaioSchwarzschild();
        std::cout << "   -> Raio de Schwarzschild calculado: " << rs << " metros.\n";
        std::cout << "   -> Raio da Esfera de Fótons: " << bn.getEsferaFotons() << " metros.\n";

        // 2. Configurar Motores Físicos
        Logger::info("Configurando métrica de Schwarzschild (Espaço-Tempo curvo)...");
        MetricaSchwarzschild metrica(bn, false); 
        
        // NOVO: Cálculo de Riemann Inicial
        CalculadoraTensorRiemann riemann(metrica);
        auto logs_riemann = riemann.calcularComponentes(10.0L * rs);
        for(const auto& l : logs_riemann) Logger::info("[Riemann] " + l);

        Logger::info("Inicializando Integrador Numérico RK4...");
        IntegradorRK4 integrador(metrica);

        // 3. Condições Iniciais
        Logger::info("Gerando condições iniciais para a partícula de teste...");
        Estado estado_atual = GeradorCondicoesIniciais::gerarTesteFisico(bn);
        
        std::cout << "   -> Posição Inicial R: " << estado_atual.r / rs << " Rs\n";
        
        // 4. Preparar container de dados
        std::vector<Estado> historia;
        historia.reserve(config.max_passos + 500); 
        historia.push_back(estado_atual);

        // 5. Loop Principal
        int passos = 0;
        
        Logger::info("Iniciando integração temporal...");
        while (passos < config.max_passos) {
            Estado proximo = integrador.proximoPasso(estado_atual, config.passo_tempo);
            
            if (VerificadorColisao::verificarHorizonteEventos(proximo, bn)) {
                Logger::aviso("Objeto atingiu o horizonte de eventos.");
                historia.push_back(proximo);
                break;
            }

            estado_atual = proximo;
            historia.push_back(estado_atual);
            passos++;

            if (passos % (config.max_passos / 5) == 0) {
                // Cálculo periódico de curvatura
                auto logs = riemann.calcularComponentes(estado_atual.r);
                // Apenas logar 1a linha para não poluir
                if(!logs.empty()) std::cout << "   [" << (passos * 100 / config.max_passos) << "%] " << logs[1] << "\n";
            }
        }

        // 6. Exportação e Relatório
        if (!historia.empty()) {
            Logger::info("Iniciando exportação de dados para disco...");
            ExportadorCSV exportador;
            exportador.salvarDados(historia, "dados_trajetoria.csv");

            // Gerar Relatório
            RelatorioSimulacao::gerarRelatorioFinal(historia, config, rs);
        }
    }

}
