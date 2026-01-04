#ifndef GERADOR_CONDICOES_INICIAIS_HPP
#define GERADOR_CONDICOES_INICIAIS_HPP

#include "TiposDados.hpp"
#include "BuracoNegro.hpp"
#include "ConstantesFisicas.hpp"
#include <cmath>

namespace ModeloBuracoNegro {
    class GeradorCondicoesIniciais {
    public:
        static Estado gerarOrbitaCircular(const BuracoNegro& bn, long double raio_multiplicador_rs) {
            Estado s;
            long double rs = bn.getRaioSchwarzschild();
            s.r = raio_multiplicador_rs * rs;
            s.theta = M_PI / 2.0L;
            s.phi = 0.0L;
            s.t = 0.0L;

            // Velocidade Radial Nula
            s.ur = 0.0L;
            s.utheta = 0.0L;

            // Velocidade Circular Aproximada (Newtoniana para chute inicial)
            // v = sqrt(GM/r)
            // u^phi = v/r (SI/geo misto, cuidado) -> u^phi ~ sqrt(GM/r^3)
            // Mais preciso: equilibrio de força
            // Aceleração radial deve ser zero.
            // d2r/dtau2 = 0 => (GM/r^2)(1-Rs/r) (dt/dtau)^2 = ... (termos centrifugos)
            // Para orbita circular exata em Schwarzschild:
            // Omega_phi = dphi/dt = sqrt(M/r^3) (em unidades geom G=c=1) -> sqrt(GM/r^3)
            
            long double omega = std::sqrt( (G * bn.getMassa()) / (s.r * s.r * s.r) );
            
            // Mas precisamos de u^phi = dphi/dtau
            // Relação: u^phi = ut * dphi/dt = ut * omega
            
            // Precisamos de ut. Pela normalização:
            // g_tt (ut)^2 + g_rr (ur)^2 + g_pp (uphi)^2 = c^2 (ou 1)
            // (1-Rs/r) c^2 ut^2 - r^2 uphi^2 = c^2 (com ur=0)
            // (1-Rs/r) c^2 ut^2 - r^2 (ut * omega)^2 = c^2
            // ut^2 [ c^2 (1-Rs/r) - r^2 omega^2 ] = c^2
            
            long double termo1 = (C*C) * (1.0L - rs/s.r);
            long double termo2 = (s.r * s.r) * (omega * omega);
            
            if (termo1 <= termo2) {
                // Orbita impossível (abaixo da órbita de fótons?)
                s.ut = 0; 
                s.uphi = 0;
            } else {
                s.ut = std::sqrt( (C*C) / (termo1 - termo2) );
                s.uphi = s.ut * omega;
            }

            return s;
        }

        static Estado gerarTesteFisico(const BuracoNegro& bn) {
            // Orbita elíptica/precessiva customizada
            Estado s = gerarOrbitaCircular(bn, 20.0L); 
            // Dar um "kick" para tornar elíptica
            s.uphi *= 1.2L;
            // Recalcular ut
            recalcularUt(s, bn);
            return s;
        }

    private:
        static void recalcularUt(Estado& s, const BuracoNegro& bn) {
             long double rs = bn.getRaioSchwarzschild();
             long double fator = 1.0L - (rs / s.r);
             long double termo_radial = (s.ur * s.ur) / fator;
             long double termo_angular = (s.r * s.r) * (s.uphi * s.uphi);
             long double rhs = (C * C) + termo_radial + termo_angular;
             s.ut = std::sqrt(rhs / ((C*C)*fator));
        }
    };
}

#endif
