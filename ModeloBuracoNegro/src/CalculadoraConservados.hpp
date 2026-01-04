#ifndef CALCULADORA_CONSERVADOS_HPP
#define CALCULADORA_CONSERVADOS_HPP

#include "TiposDados.hpp"
#include "BuracoNegro.hpp"
#include <cmath>

namespace ModeloBuracoNegro {
    class CalculadoraConservados {
    public:
        // Energia E por unidade de massa
        // E = (1 - Rs/r) * ut * c^2 (se ut for dimensionada) ou E/mc^2
        // Da metrica: g_tt = (1-Rs/r). u_t (covariante) = g_tt u^t = (1-Rs/r) u^t
        // E = u_t
        static long double calcularEnergiaEspecifica(const Estado& s, const BuracoNegro& bn) {
            long double rs = bn.getRaioSchwarzschild();
            long double g_tt = 1.0L - (rs / s.r);
            return g_tt * s.ut;
        }

        // Momento Angular L por unidade de massa
        // L = - u_phi = - g_phiphi u^phi = r^2 u^phi (se no equador)
        static long double calcularMomentoAngularEspecifico(const Estado& s) {
            // g_phiphi = - r^2 sin^2 theta. No equador sin=1 => -r^2
            // u_phi_cov = g_phiphi * u^phi = -r^2 * u^phi
            // L é frequentemente definido como p_phi, que é constante.
            return (s.r * s.r) * s.uphi; 
        }
    };
}

#endif
