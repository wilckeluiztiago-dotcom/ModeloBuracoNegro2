#ifndef TIPOS_DADOS_HPP
#define TIPOS_DADOS_HPP

namespace ModeloBuracoNegro {
    struct Estado {
        long double t;      // Tempo coordenado
        long double r;      // Raio
        long double theta;  // Polar
        long double phi;    // Azimutal
        long double ut;     // Velocidade temporal (dt/dtau)
        long double ur;     // Velocidade radial
        long double utheta; // Velocidade polar
        long double uphi;   // Velocidade azimutal
    };
    
    struct CoordenadaCartesiana {
        long double x;
        long double y;
        long double z;
    };
}

#endif
