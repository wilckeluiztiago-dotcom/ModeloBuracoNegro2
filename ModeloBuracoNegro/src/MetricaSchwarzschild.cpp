#include "MetricaSchwarzschild.hpp"
#include <iostream>
#include <cmath>
#include <iomanip>

namespace ModeloBuracoNegro {

    // ==========================================================================================
    // Construtor e Destrutor
    // ==========================================================================================

    MetricaSchwarzschild::MetricaSchwarzschild(const BuracoNegro& bn, bool debug) 
        : buraco_negro(bn), debug_mode(debug) {
        if (debug_mode) {
            std::cout << "[MetricaSchwarzschild] Inicializada para massa " << bn.getMassa() << " kg.\n";
            std::cout << "[MetricaSchwarzschild] Raio de Schwarzschild (Rs) = " << bn.getRaioSchwarzschild() << " m.\n";
        }
    }

    MetricaSchwarzschild::~MetricaSchwarzschild() {
        // Destrutor padrão (não há recursos dinâmicos para liberar aqui, 
        // mas mantemos para extensibilidade futura)
    }

    // ==========================================================================================
    // Componentes do Tensor Métrico
    // ds^2 = (1 - Rs/r)c^2 dt^2 - (1 - Rs/r)^-1 dr^2 - r^2 dtheta^2 - r^2 sin^2(theta) dphi^2
    // Nota: Aqui usamos convenção (- + + +) ou (+ - - -)? 
    // O código usa (+ - - -) implicitamente nas equações de movimento padrão.
    // ==========================================================================================

    long double MetricaSchwarzschild::g_tt(long double r) const {
        // g_tt = (1 - Rs/r) * c^2
        // Em unidades geométricas c=1, mas aqui usamos SI.
        long double rs = buraco_negro.getRaioSchwarzschild();
        return (1.0L - (rs / r)) * (C * C); 
    }

    long double MetricaSchwarzschild::g_rr(long double r) const {
        // g_rr = - (1 - Rs/r)^-1
        long double rs = buraco_negro.getRaioSchwarzschild();
        return -1.0L / (1.0L - (rs / r));
    }

    // ==========================================================================================
    // Cálculo dos Símbolos de Christoffel (Gamma^u_ab)
    // Formula geral: Gamma^u_ab = 1/2 * g^ud * (d_b g_da + d_a g_db - d_d g_ab)
    // ==========================================================================================

    /**
     * @brief Gamma^t_{tr} = Gamma^t_{rt}
     * Derivação:
     * g_tt = c^2 (1 - Rs/r)
     * d_r g_tt = c^2 (Rs / r^2)
     * Gamma^t_{tr} = 1/2 g^tt (d_r g_tt)
     * g^tt = 1/g_tt
     * Resulta em: (Rs / r^2) / (2 * (1 - Rs/r))
     * Simplificando: Rs / (2r(r - Rs))
     */
    long double MetricaSchwarzschild::calcularGamma_t_tr(long double r, long double rs) const {
        long double numerador = rs;
        long double denominador = 2.0L * r * (r - rs);
        return numerador / denominador;
    }

    /**
     * @brief Gamma^r_{tt}
     * Derivação:
     * g_rr = - (1 - Rs/r)^-1
     * g^rr = - (1 - Rs/r)
     * d_r g_tt = c^2 (Rs/r^2)
     * Gamma^r_{tt} = 1/2 g^rr (- d_r g_tt) ... (pois d_t g_rt e d_t g_tr sao 0)
     * = - 1/2 (1 - Rs/r) * (- c^2 Rs/r^2) = (c^2 Rs (1 - Rs/r)) / 2r^2
     * = c^2 Rs (r - Rs) / 2r^3
     */
    long double MetricaSchwarzschild::calcularGamma_r_tt(long double r, long double rs) const {
        long double numerador = (C * C) * rs * (r - rs);
        long double denominador = 2.0L * r * r * r;
        return numerador / denominador;
    }

    /**
     * @brief Gamma^r_{rr}
     * Derivação:
     * g_rr = - (r / (r - Rs))
     * d_r g_rr = - [ (r-Rs) - r ] / (r-Rs)^2 = - (-Rs) / (r-Rs)^2 = Rs / (r-Rs)^2
     * Gamma^r_{rr} = 1/2 g^rr (d_r g_rr)
     * = 1/2 * (-(r-Rs)/r) * (Rs / (r-Rs)^2)
     * = - Rs / (2r(r - Rs))
     */
    long double MetricaSchwarzschild::calcularGamma_r_rr(long double r, long double rs) const {
        return - rs / (2.0L * r * (r - rs));
    }

    /**
     * @brief Gamma^r_{\phi\phi}
     * Derivação:
     * g_phiphi = - r^2 sin^2(theta). No equador (theta=90), g_phiphi = -r^2
     * d_r g_phiphi = -2r
     * Gamma^r_{\phi\phi} = 1/2 g^rr (- d_r g_phiphi)
     * = 1/2 * (-(1-Rs/r)) * (- (-2r))
     * = - (1 - Rs/r) * r
     * = - (r - Rs)
     */
    long double MetricaSchwarzschild::calcularGamma_r_phiphi(long double r, long double rs, long double theta) const {
        // Assume theta = pi/2 por enquanto, ou incluir sin^2
        long double sin_theta = std::sin(theta);
        long double t1 = - (r - rs) * sin_theta * sin_theta;
        return t1;
    }

    /**
     * @brief Gamma^\phi_{r\phi} = Gamma^\phi_{\phi r}
     * Derivação:
     * g_phiphi = -r^2
     * g^\phi\phi = -1/r^2
     * d_r g_phiphi = -2r
     * Gamma^\phi_{r\phi} = 1/2 g^\phi\phi (d_r g_phiphi)
     * = 1/2 (-1/r^2) (-2r) = 1/r
     */
    long double MetricaSchwarzschild::calcularGamma_phi_rphi(long double r, long double rs) const {
        return 1.0L / r;
    }

    // ==========================================================================================
    // Funções de Diagnóstico e Visualização
    // ==========================================================================================

    void MetricaSchwarzschild::imprimirChristoffel(long double r) const {
        long double rs = buraco_negro.getRaioSchwarzschild();
        std::cout <<  std::scientific << std::setprecision(5);
        std::cout << "--- Símbolos de Christoffel para r = " << r << " (Rs=" << rs << ") ---\n";
        std::cout << "Gamma^t_{tr}: " << calcularGamma_t_tr(r, rs) << "\n";
        std::cout << "Gamma^r_{tt}: " << calcularGamma_r_tt(r, rs) << "\n";
        std::cout << "Gamma^r_{rr}: " << calcularGamma_r_rr(r, rs) << "\n";
        std::cout << "Gamma^r_{pp}: " << calcularGamma_r_phiphi(r, rs, M_PI/2) << "\n";
        std::cout << "Gamma^p_{rp}: " << calcularGamma_phi_rphi(r, rs) << "\n";
        std::cout << "--------------------------------------------------------\n";
    }

    // ==========================================================================================
    // Cálculo das Geodésicas (Core da Simulação)
    // ==========================================================================================

    Estado MetricaSchwarzschild::calcularAceleracoes(const Estado& s) const {
        Estado d; // Vetor de derivadas
        
        // 1. Derivadas das posições são simplesmente as velocidades (u^a)
        d.t = s.ut;
        d.r = s.ur;
        d.theta = s.utheta;
        d.phi = s.uphi;

        // Recuperar raio e propriedades
        long double r = s.r;
        long double theta = s.theta;
        long double rs = buraco_negro.getRaioSchwarzschild();

        // Verificar singularidade
        if (std::abs(r) < 1.0e-9L || r <= rs) {
            // Em uma implementação de produção, poderíamos lançar exceção ou retornar status
            // Aqui retornamos zeros para evitar NaN
            return {0,0,0,0,0,0,0,0};
        }

        // 2. Calcular Símbolos de Christoffel necessários
        // Nota: Calculamos on-the-fly. Para otimização máxima, poderiam ser cacheados se o integrador chamar repetidamente no mesmo ponto.
        
        long double G_t_tr = calcularGamma_t_tr(r, rs);
        long double G_r_tt = calcularGamma_r_tt(r, rs);
        long double G_r_rr = calcularGamma_r_rr(r, rs);
        long double G_r_pp = calcularGamma_r_phiphi(r, rs, theta);
        long double G_p_rp = calcularGamma_phi_rphi(r, rs);

        // 3. Equações Geodésicas: d(u^u)/dtau = - Gamma^u_ab u^a u^b
        
        // Aceleração Temporal: d(u^t)/dtau
        // Componentes não nulos envolvendo t: Gamma^t_{tr} e Gamma^t_{rt}
        // Equação: - (Gamma^t_{tr} u^t u^r + Gamma^t_{rt} u^r u^t) = - 2 * Gamma^t_{tr} * u^t * u^r
        d.ut = - 2.0L * G_t_tr * s.ut * s.ur;

        // Aceleração Radial: d(u^r)/dtau
        // Componentes não nulos: Gamma^r_{tt}, Gamma^r_{rr}, Gamma^r_{phiphi}, (e Gamma^r_{thetatheta} se theta variar)
        // Equação: - (Gamma^r_{tt} (u^t)^2 + Gamma^r_{rr} (u^r)^2 + Gamma^r_{phiphi} (u^phi)^2 )
        d.ur = - (G_r_tt * s.ut * s.ut) 
               - (G_r_rr * s.ur * s.ur) 
               - (G_r_pp * s.uphi * s.uphi);
        
        // Se theta variar (não equatorial), teríamos o termo Gamma^r_{th th} (u^th)^2
        // Gamma^r_{th th} = - (r - Rs)
        if (std::abs(s.utheta) > 1.0e-15L) {
             long double G_r_thth = - (r - rs);
             d.ur -= G_r_thth * s.utheta * s.utheta;
        }

        // Aceleração Polar: d(u^theta)/dtau
        // Gamma^theta_{r theta} = 1/r
        // Gamma^theta_{phi phi} = - sin(theta)cos(theta)
        // Equação: - (2 Gamma^theta_{r theta} u^r u^theta + Gamma^theta_{phi phi} (u^phi)^2)
        long double G_th_rth = 1.0L / r;
        long double G_th_pp = - std::sin(theta) * std::cos(theta);
        
        d.utheta = - (2.0L * G_th_rth * s.ur * s.utheta) 
                   - (G_th_pp * s.uphi * s.uphi);

        // Aceleração Azimutal: d(u^phi)/dtau
        // Componentes: Gamma^phi_{r phi}, Gamma^phi_{theta phi}
        // Equação: - (2 Gamma^phi_{r phi} u^r u^phi + 2 Gamma^phi_{theta phi} u^theta u^phi)
        
        // Gamma^phi_{theta phi} = cot(theta) = cos/sin
        long double G_p_thp = std::cos(theta) / std::sin(theta);

        d.uphi = - (2.0L * G_p_rp * s.ur * s.uphi) 
                 - (2.0L * G_p_thp * s.utheta * s.uphi);

        return d;
    }
}
