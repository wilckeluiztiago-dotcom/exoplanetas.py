#ifndef FISICA_EXOPLANETARIA_HPP
#define FISICA_EXOPLANETARIA_HPP

#include <vector>
#include <cmath>

/**
 * @file fisica_exoplanetaria.hpp
 * @brief Modelagem física para diversos tipos de exoplanetas e estrelas.
 * Autor: Luiz Tiago Wilcke
 */

namespace Exosim {

    const double CONSTANTE_STEFAN_BOLTZMANN = 5.670373e-8; // W/(m^2*K^4)
    const double LUMINOSIDADE_SOLAR = 3.828e26; // Watts

    struct Estrela {
        double temperatura_superficie; // Kelvin
        double raio_estrela; // Metros
        double luminosidade; // Watts

        Estrela(double temp, double raio) : temperatura_superficie(temp), raio_estrela(raio) {
            // L = 4 * PI * R^2 * sigma * T^4
            luminosidade = 4.0 * M_PI * std::pow(raio, 2) * CONSTANTE_STEFAN_BOLTZMANN * std::pow(temp, 4);
        }
    };

    struct Planeta {
        double distancia_orbital; // Metros
        double albedo_terra;      // Albedo dos continentes
        double albedo_oceano;     // Albedo dos oceanos
        double fracao_agua;       // 0.0 a 1.0
        double emissividade;      // Efeito estufa
        
        Planeta(double dist, double alb_t, double alb_o, double agua, double emi) 
            : distancia_orbital(dist), albedo_terra(alb_t), albedo_oceano(alb_o), fracao_agua(agua), emissividade(emi) {}

        double calcular_temperatura_generica(const Estrela& estrela, double albedo_efetivo) {
            double fluxo = estrela.luminosidade / (4.0 * M_PI * std::pow(distancia_orbital, 2));
            return std::pow((fluxo * (1.0 - albedo_efetivo)) / (4.0 * CONSTANTE_STEFAN_BOLTZMANN * emissividade), 0.25);
        }

        double temp_global(const Estrela& estrela) {
            double albedo_medio = albedo_oceano * fracao_agua + albedo_terra * (1.0 - fracao_agua);
            return calcular_temperatura_generica(estrela, albedo_medio);
        }

        double temp_oceano(const Estrela& estrela) {
            return calcular_temperatura_generica(estrela, albedo_oceano);
        }

        double temp_terra(const Estrela& estrela) {
            return calcular_temperatura_generica(estrela, albedo_terra);
        }
    };

    class SimuladorPlanetario {
    public:
        Estrela estrela;
        Planeta planeta;
        
        SimuladorPlanetario(double t_estrela, double r_estrela, double dist, double alb_t, double alb_o, double agua, double emi)
            : estrela(t_estrela, r_estrela), planeta(dist, alb_t, alb_o, agua, emi) {}

        double obter_temp_global() { return planeta.temp_global(estrela); }
        double obter_temp_oceano() { return planeta.temp_oceano(estrela); }
        double obter_temp_terra() { return planeta.temp_terra(estrela); }
    };
}

#endif
