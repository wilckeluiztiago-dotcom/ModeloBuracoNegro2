#include "IntegradorRK4.hpp"
#include <cmath>

namespace ModeloBuracoNegro {

    IntegradorRK4::IntegradorRK4(const MetricaBase& m) 
        : IntegradorBase(m) {
    }

    IntegradorRK4::~IntegradorRK4() {
    }

    Estado IntegradorRK4::multiplicarEstado(const Estado& e, long double s) const {
        Estado res;
        res.t = e.t * s;
        res.r = e.r * s;
        res.theta = e.theta * s;
        res.phi = e.phi * s;
        res.ut = e.ut * s;
        res.ur = e.ur * s;
        res.utheta = e.utheta * s;
        res.uphi = e.uphi * s;
        return res;
    }

    Estado IntegradorRK4::somarEstados(const Estado& a, const Estado& b) const {
        Estado res;
        res.t = a.t + b.t;
        res.r = a.r + b.r;
        res.theta = a.theta + b.theta;
        res.phi = a.phi + b.phi;
        res.ut = a.ut + b.ut;
        res.ur = a.ur + b.ur;
        res.utheta = a.utheta + b.utheta;
        res.uphi = a.uphi + b.uphi;
        return res;
    }

    Estado IntegradorRK4::proximoPasso(const Estado& atual, long double h) {
        // Incrementa contador de estatísticas
        this->passos_calculados++;

        // k1 = f(tn, yn)
        Estado k1 = metrica.calcularAceleracoes(atual);

        // k2 = f(tn + h/2, yn + h*k1/2)
        Estado aux = somarEstados(atual, multiplicarEstado(k1, h * 0.5L));
        // Pequena correção: o tempo da derivada tbm avança se t fosse explícito, mas EDO é autonoma ou t é coordinate time?
        // Na Relatividade, as derivadas são d/dtau. As equações usam variáveis de estado (r,t,etc).
        // Se t está no estado, ele é atualizado corretamente.
        Estado k2 = metrica.calcularAceleracoes(aux);

        // k3 = f(tn + h/2, yn + h*k2/2)
        aux = somarEstados(atual, multiplicarEstado(k2, h * 0.5L));
        Estado k3 = metrica.calcularAceleracoes(aux);

        // k4 = f(tn + h, yn + h*k3)
        aux = somarEstados(atual, multiplicarEstado(k3, h));
        Estado k4 = metrica.calcularAceleracoes(aux);

        // yn+1 = yn + h/6 * (k1 + 2k2 + 2k3 + k4)
        Estado termo1 = k1;
        Estado termo2 = multiplicarEstado(k2, 2.0L);
        Estado termo3 = multiplicarEstado(k3, 2.0L);
        Estado termo4 = k4;

        Estado somaTotal = somarEstados(termo1, termo2);
        somaTotal = somarEstados(somaTotal, termo3);
        somaTotal = somarEstados(somaTotal, termo4);

        Estado incremento = multiplicarEstado(somaTotal, h / 6.0L);
        
        Estado proximo = somarEstados(atual, incremento);

        return proximo;
    }
}
