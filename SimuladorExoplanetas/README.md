# Simulador de Exoplanetas Complexo

Este projeto é uma ferramenta de simulação avançada para exoplanetas do tipo terrestre, permitindo modelar a temperatura de equilíbrio planetário considerando a irradiância da estrela hospedeira e os efeitos atmosféricos calculados via rede neural.

**Autor:** Luiz Tiago Wilcke

## Características Técnicas
- **Motor Neural C++**: Implementação de uma rede neural modular do zero em C++, responsável pela predição e ajuste fino dos parâmetros planetários.
- **Física Estelar**: Cálculos baseados na Lei de Stefan-Boltzmann e na luminosidade estelar.
- **Interface Gráfica (GUI)**: Desenvolvida em Python (Tkinter) para controle interativo dos parâmetros do sistema.
- **Integração de Alto Nível**: Uso de Pybind11 para conectar o núcleo matemático C++ à interface Python.

## Estrutura do Projeto
- `motor_neural.hpp`: Classes de camadas e rede neural em C++.
- `fisica_exoplanetaria.hpp`: Modelagem física da estrela e do planeta.
- `interface.cpp`: Bindings para exportar as classes C++ para o Python.
- `gui_planeta.py`: Interface do usuário central.
- `Makefile`: Script de automação para compilação.

## Como Executar

### 1. Preparação do Ambiente
Certifique-se de ter o `pybind11` e `matplotlib` instalados:
```bash
python3 -m venv .venv
source .venv/bin/activate
pip install pybind11 matplotlib
```

### 2. Compilação
Compile o motor C++:
```bash
make
```

### 3. Iniciar o Simulador
```bash
python3 gui_planeta.py
```

## Creditos
Desenvolvido por **Luiz Tiago Wilcke** como uma ferramenta educacional e científica para simulação astrofísica.
