#ifndef MOTOR_NEURAL_HPP
#define MOTOR_NEURAL_HPP

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>

/**
 * @file motor_neural.hpp
 * @brief Motor de Redes Neurais C++ para Simulação de Exoplanetas.
 * Autor: Luiz Tiago Wilcke
 */

namespace Exosim {

    // Função de ativação Tanh e sua derivada
    inline double tanh_ativacao(double x) { return std::tanh(x); }
    inline double tanh_derivada(double x) { return 1.0 - x * x; }

    class Camada {
    public:
        int entradas;
        int neuronios;
        std::vector<std::vector<double>> pesos;
        std::vector<double> bias;
        std::vector<double> ultima_saida;
        std::vector<double> ultima_entrada;

        Camada(int in, int out) : entradas(in), neuronios(out) {
            pesos.resize(out, std::vector<double>(in));
            bias.resize(out, 0.01);
            // Inicialização Xavier/Glorot simplificada
            double limite = std::sqrt(6.0 / (in + out));
            for (int i = 0; i < out; ++i) {
                for (int j = 0; j < in; ++j) {
                    pesos[i][j] = ((double)rand() / RAND_MAX) * 2 * limite - limite;
                }
            }
        }

        std::vector<double> forward(const std::vector<double>& in) {
            ultima_entrada = in;
            ultima_saida.resize(neuronios);
            for (int i = 0; i < neuronios; ++i) {
                double soma = bias[i];
                for (int j = 0; j < entradas; ++j) {
                    soma += pesos[i][j] * in[j];
                }
                ultima_saida[i] = tanh_ativacao(soma);
            }
            return ultima_saida;
        }
    };

    class RedeNeural {
    public:
        std::vector<Camada> camadas;

        RedeNeural() {}

        void adicionar_camada(int in, int out) {
            camadas.emplace_back(in, out);
        }

        std::vector<double> predizer(const std::vector<double>& entrada) {
            std::vector<double> atual = entrada;
            for (auto& camada : camadas) {
                atual = camada.forward(atual);
            }
            return atual;
        }

        // Treinamento simplificado (SGD) para demonstração de integração
        void treinar(const std::vector<double>& entrada, const std::vector<double>& alvo, double taxa_aprendizado) {
            // Forward pass já armazena estados
            predizer(entrada);

            // Backward pass (simplificado)
            std::vector<double> gradientes;
            for (size_t i = 0; i < alvo.size(); ++i) {
                double erro = ultima_saida_rede()[i] - alvo[i];
                gradientes.push_back(erro * tanh_derivada(ultima_saida_rede()[i]));
            }

            for (int i = camadas.size() - 1; i >= 0; --i) {
                Camada& c = camadas[i];
                std::vector<double> prox_gradientes(c.entradas, 0.0);

                for (int j = 0; j < c.neuronios; ++j) {
                    for (int k = 0; k < c.entradas; ++k) {
                        prox_gradientes[k] += gradientes[j] * c.pesos[j][k];
                        c.pesos[j][k] -= taxa_aprendizado * gradientes[j] * c.ultima_entrada[k];
                    }
                    c.bias[j] -= taxa_aprendizado * gradientes[j];
                }

                if (i > 0) {
                    for (size_t k = 0; k < prox_gradientes.size(); ++k) {
                        prox_gradientes[k] *= tanh_derivada(camadas[i-1].ultima_saida[k]);
                    }
                }
                gradientes = prox_gradientes;
            }
        }

        std::vector<double> ultima_saida_rede() {
            return camadas.back().ultima_saida;
        }
    };
}

#endif
