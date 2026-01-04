#include "IntegradorBase.hpp"

namespace ModeloBuracoNegro {
    
    IntegradorBase::IntegradorBase(const MetricaBase& m) 
        : metrica(m), passos_calculados(0) {
    }

    IntegradorBase::~IntegradorBase() {
        // Destrutor base
    }

    long long IntegradorBase::getTotalPassos() const {
        return passos_calculados;
    }
}
