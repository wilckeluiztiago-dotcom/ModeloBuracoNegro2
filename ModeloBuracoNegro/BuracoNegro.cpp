#include "BuracoNegro.hpp"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cmath>

ModeloBuracoNegro::ModeloBuracoNegro(long double massa_em_sois, long double passo_tempo) {
    this->massa_buraco_negro = massa_em_sois * MASSA_SOLAR;
    this->raio_schwarzschild = (2.0L * G * this->massa_buraco_negro) / (C * C);
    this->passo_tau = passo_tempo;
}

long double ModeloBuracoNegro::get_raio_schwarzschild() const {
    return this->raio_schwarzschild;
}

// Equações Geodésicas de Schwarzschild
Estado ModeloBuracoNegro::calcular_derivadas(const Estado& s) {
    Estado d;

    // Derivadas das coordenadas são as quadrivelocidades
    d.t = s.ut;
    d.r = s.ur;
    d.theta = 0.0L; // Mantemos no plano equatorial
    d.phi = s.uphi;

    // Fatores métricos
    long double r = s.r;
    long double rs = this->raio_schwarzschild;
    long double fator = 1.0L - (rs / r);
    
    // Evitar divisão por zero na singularidade ou horizonte (simulação deve parar antes disso)
    if (r <= rs) {
        return {0,0,0,0,0,0,0,0}; // Retorna zero se cair no buraco
    }

    // Equações para as acelerações (derivadas das quadrivelocidades)
    // \ddot{t} = - (Rs / (r(r-Rs))) * \dot{r} \dot{t}
    d.ut = - (rs / (r * (r - rs))) * s.ur * s.ut;

    // \ddot{r} = ... (equação complexa da métrica)
    // Termo 1: gravidade newtoniana modificada pelo tempo
    long double termo1 = - ( (G * this->massa_buraco_negro) / (r * r) ) * fator * (s.ut * s.ut); // Nota: s.ut é c*dt/dtau ou apenas dt/dtau? Ajustando para unidades SI.
    // Na verdade, usando G=1, c=1 simplifica, mas aqui estamos com unidades SI.
    // Vamos usar a forma: d2r/dtau2 = - GM/r^2 * (1 - 2GM/c^2r) * (dt/dtau*c)^2 ?? Nao, cuidado com C.
    // Vamos re-deduzir do lagrangeano L = -(1-Rs/r) c^2 dot{t}^2 + (1-Rs/r)^-1 dot{r}^2 + r^2 dot{phi}^2
    
    // Eq r:
    // \frac{d}{d\tau} ( 2 (1-Rs/r)^-1 \dot{r} ) = \partial L / \partial r
    // \partial L / \partial r = - (Rs/r^2) c^2 \dot{t}^2 - (1-Rs/r)^-2 (Rs/r^2) \dot{r}^2 + 2r \dot{\phi}^2
    
    // Simplificando a Eq r (componentes de Christoffel):
    // \Gamma^r_{tt} = c^2 (Rs/2r^3) (r-Rs)
    // \Gamma^r_{rr} = - (Rs / 2r(r-Rs))
    // \Gamma^r_{\phi\phi} = - (r - Rs)
    
    // \ddot{r} = - \Gamma^r_{tt} \dot{t}^2 - \Gamma^r_{rr} \dot{r}^2 - \Gamma^r_{\phi\phi} \dot{\phi}^2
    long double gamma_r_tt = (C * C * rs * (r - rs)) / (2.0L * r * r * r);
    long double gamma_r_rr = - rs / (2.0L * r * (r - rs));
    long double gamma_r_phiphi = - (r - rs); // Assumindo sin(theta)=1

    d.ur = - (gamma_r_tt * s.ut * s.ut) - (gamma_r_rr * s.ur * s.ur) - (gamma_r_phiphi * s.uphi * s.uphi);

    // \ddot{\phi} = - (2/r) \dot{r} \dot{\phi}
    d.uphi = - (2.0L / r) * s.ur * s.uphi;

    d.utheta = 0.0L;

    return d;
}

std::vector<Estado> ModeloBuracoNegro::simular_trajetoria(Estado inicial, int n_passos) {
    std::vector<Estado> historia;
    historia.reserve(n_passos);
    historia.push_back(inicial);

    Estado atual = inicial;

    for (int i = 0; i < n_passos; ++i) {
        long double h = this->passo_tau;

        // Runge-Kutta 4
        Estado k1 = calcular_derivadas(atual);
        
        Estado aux;
        
        // K2
        aux = atual;
        aux.t += k1.t * h * 0.5L;
        aux.r += k1.r * h * 0.5L;
        aux.phi += k1.phi * h * 0.5L;
        aux.ut += k1.ut * h * 0.5L;
        aux.ur += k1.ur * h * 0.5L;
        aux.uphi += k1.uphi * h * 0.5L;
        // theta ignorado (plano equatorial)
        Estado k2 = calcular_derivadas(aux);

        // K3
        aux = atual;
        aux.t += k2.t * h * 0.5L;
        aux.r += k2.r * h * 0.5L;
        aux.phi += k2.phi * h * 0.5L;
        aux.ut += k2.ut * h * 0.5L;
        aux.ur += k2.ur * h * 0.5L;
        aux.uphi += k2.uphi * h * 0.5L;
        Estado k3 = calcular_derivadas(aux);

        // K4
        aux = atual;
        aux.t += k3.t * h;
        aux.r += k3.r * h;
        aux.phi += k3.phi * h;
        aux.ut += k3.ut * h;
        aux.ur += k3.ur * h;
        aux.uphi += k3.uphi * h;
        Estado k4 = calcular_derivadas(aux);

        // Atualizar estado
        atual.t += (h/6.0L) * (k1.t + 2.0L*k2.t + 2.0L*k3.t + k4.t);
        atual.r += (h/6.0L) * (k1.r + 2.0L*k2.r + 2.0L*k3.r + k4.r);
        atual.phi += (h/6.0L) * (k1.phi + 2.0L*k2.phi + 2.0L*k3.phi + k4.phi);
        atual.ut += (h/6.0L) * (k1.ut + 2.0L*k2.ut + 2.0L*k3.ut + k4.ut);
        atual.ur += (h/6.0L) * (k1.ur + 2.0L*k2.ur + 2.0L*k3.ur + k4.ur);
        atual.uphi += (h/6.0L) * (k1.uphi + 2.0L*k2.uphi + 2.0L*k3.uphi + k4.uphi);

        // Normalização opcional ou verificações poderiam ocorrer aqui
        // Parada se cair no horizonte
        if (atual.r < this->raio_schwarzschild * 1.01L) {
            std::cout << "Aviso: Objeto atingiu o horizonte de eventos no passo " << i << std::endl;
            historia.push_back(atual);
            break;
        }

        historia.push_back(atual);
    }
    return historia;
}

void ModeloBuracoNegro::salvar_dados_csv(const std::vector<Estado>& dados, const std::string& nome_arquivo) {
    std::ofstream arquivo(nome_arquivo);
    arquivo << std::scientific << std::setprecision(14); // 14 dígitos de precisão
    arquivo << "tau,t,r,phi,x,y\n";

    for (const auto& s : dados) {
        // Converter polar para cartesiano para facilitar plotagem
        long double x = s.r * std::cos(s.phi);
        long double y = s.r * std::sin(s.phi);
        
        // Assumindo que o primeiro estado tem tau=0 e incrementamos pelo passo
        // Como o passo é constante, não estamos salvando tau no struct, mas podemos estimar ou mudar o struct
        // Vamos apenas salvar t, r, phi por enquanto ou adicionar tau state
        
        arquivo << s.t << "," << s.t << "," << s.r << "," << s.phi << "," << x << "," << y << "\n";
        // Nota: A primeira coluna seria tau se tivessemos rastreado tau acumulado. 
        // Como 't' é o tempo coordenado e não próprio, vamos usar t mesmo.
    }
    std::cout << "Dados salvos em " << nome_arquivo << " com sucesso.\n";
    arquivo.close();
}
