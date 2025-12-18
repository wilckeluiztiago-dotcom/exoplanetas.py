#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "motor_neural.hpp"
#include "fisica_exoplanetaria.hpp"

/**
 * @file interface.cpp
 * @brief Bindings Pybind11 para o Simulador de Exoplanetas.
 * Autor: Luiz Tiago Wilcke
 */

namespace py = pybind11;
using namespace Exosim;

PYBIND11_MODULE(motor_exoplaneta, m) {
    m.doc() = "Motor C++ para Simulação Neural de Exoplanetas";

    py::class_<Estrela>(m, "Estrela")
        .def(py::init<double, double>())
        .def_readwrite("temperatura_superficie", &Estrela::temperatura_superficie)
        .def_readwrite("luminosidade", &Estrela::luminosidade);

    py::class_<Planeta>(m, "Planeta")
        .def(py::init<double, double, double, double, double>())
        .def("temp_global", &Planeta::temp_global)
        .def("temp_oceano", &Planeta::temp_oceano)
        .def("temp_terra", &Planeta::temp_terra);

    py::class_<RedeNeural>(m, "RedeNeural")
        .def(py::init<>())
        .def("adicionar_camada", &RedeNeural::adicionar_camada)
        .def("predizer", &RedeNeural::predizer)
        .def("treinar", &RedeNeural::treinar);

    py::class_<SimuladorPlanetario>(m, "SimuladorPlanetario")
        .def(py::init<double, double, double, double, double, double, double>())
        .def("obter_temp_global", &SimuladorPlanetario::obter_temp_global)
        .def("obter_temp_oceano", &SimuladorPlanetario::obter_temp_oceano)
        .def("obter_temp_terra", &SimuladorPlanetario::obter_temp_terra);
}
