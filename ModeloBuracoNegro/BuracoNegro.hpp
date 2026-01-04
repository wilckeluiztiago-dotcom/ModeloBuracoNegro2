#ifndef BURACO_NEGRO_HPP
#define BURACO_NEGRO_HPP

#include <vector>
#include <string>
#include <cmath>

// Constantes Físicas
const long double G = 6.67430e-11L; // Constante Gravitacional
const long double C = 2.99792458e8L; // Velocidade da Luz
const long double MASSA_SOLAR = 1.989e30L; // Massa do Sol em kg

struct Estado {
    long double t;      // Tempo coordenado
    long double r;      // Coordenada radial
    long double theta;  // Coordenada polar (fixa em pi/2)
    long double phi;    // Coordenada azimutal
    long double ut;     // dt/dtau
    long double ur;     // dr/dtau
    long double utheta; // dtheta/dtau (zero)
    long double uphi;   // dphi/dtau
};

class ModeloBuracoNegro {
private:
    long double massa_buraco_negro; // Massa em kg
    long double raio_schwarzschild; // Rs = 2GM/c^2
    long double passo_tau;          // Passo de tempo próprio para integração

    // Função para calcular as derivadas geodésicas (Sistema de EDOs)
    Estado calcular_derivadas(const Estado& estado_atual);

public:
    // Construtor: aceita massa em unidades de massa solar
    ModeloBuracoNegro(long double massa_em_sois, long double passo_tempo);

    // Método para integrar a trajetória usando Runge-Kutta de 4ª ordem
    std::vector<Estado> simular_trajetoria(Estado estado_inicial, int numero_passos);

    // Métodos auxiliares
    long double get_raio_schwarzschild() const;
    void salvar_dados_csv(const std::vector<Estado>& dados, const std::string& nome_arquivo);
};

#endif // BURACO_NEGRO_HPP
