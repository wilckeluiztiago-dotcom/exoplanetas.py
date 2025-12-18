import tkinter as tk
from tkinter import ttk, messagebox
import matplotlib.pyplot as plt
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
import numpy as np
import motor_exoplaneta
import threading
import time

"""
Interface Gráfica: Simulador de Exoplanetas
Autor: Luiz Tiago Wilcke
"""

class AppExoplaneta:
    def __init__(self, root):
        self.root = root
        self.root.title("Simulador de Exoplanetas Avançado - Luiz Tiago Wilcke")
        self.root.geometry("1000x700")

        # Configurações do Motor C++
        self.rede = motor_exoplaneta.RedeNeural()
        self.rede.adicionar_camada(3, 16)
        self.rede.adicionar_camada(16, 1)

        self.setup_ui()

    def setup_ui(self):
        # Painel Lateral de Controles
        painel_controles = ttk.LabelFrame(self.root, text="Parâmetros Estelares e Planetários")
        painel_controles.pack(side=tk.LEFT, fill=tk.Y, padx=10, pady=10)

        # Temp Estrela
        ttk.Label(painel_controles, text="Temp. Estrela (K):").pack(pady=5)
        self.entry_temp_estrela = ttk.Entry(painel_controles)
        self.entry_temp_estrela.insert(0, "5778") # Sol
        self.entry_temp_estrela.pack(padx=10)

        # Raio Estrela
        ttk.Label(painel_controles, text="Raio Estrela (m):").pack(pady=5)
        self.entry_raio_estrela = ttk.Entry(painel_controles)
        self.entry_raio_estrela.insert(0, "6.957e8")
        self.entry_raio_estrela.pack(padx=10)

        # Distância Orbital
        ttk.Label(painel_controles, text="Distância Orbital (AU):").pack(pady=5)
        self.entry_distancia = ttk.Entry(painel_controles)
        self.entry_distancia.insert(0, "1.0")
        self.entry_distancia.pack(padx=10)

        # Albedo Terra
        ttk.Label(painel_controles, text="Albedo Terra (0-1):").pack(pady=5)
        self.entry_albedo_terra = ttk.Entry(painel_controles)
        self.entry_albedo_terra.insert(0, "0.3")
        self.entry_albedo_terra.pack(padx=10)

        # Albedo Oceano
        ttk.Label(painel_controles, text="Albedo Oceano (0-1):").pack(pady=5)
        self.entry_albedo_oceano = ttk.Entry(painel_controles)
        self.entry_albedo_oceano.insert(0, "0.06")
        self.entry_albedo_oceano.pack(padx=10)

        # Fração de Água
        ttk.Label(painel_controles, text="Fração de Água (0-1):").pack(pady=5)
        self.entry_agua = ttk.Entry(painel_controles)
        self.entry_agua.insert(0, "0.71")
        self.entry_agua.pack(padx=10)

        # Botão Simular
        self.btn_simular = ttk.Button(painel_controles, text="Simular!", command=self.executar_simulacao)
        self.btn_simular.pack(pady=20)

        # Painel de Resultados (Gráfico)
        self.painel_grafico = ttk.Frame(self.root)
        self.painel_grafico.pack(side=tk.RIGHT, expand=True, fill=tk.BOTH)
        
        self.fig, self.ax = plt.subplots(figsize=(6, 5))
        self.canvas = FigureCanvasTkAgg(self.fig, master=self.painel_grafico)
        self.canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)

    def executar_simulacao(self):
        try:
            temp_e = float(self.entry_temp_estrela.get())
            raio_e = float(self.entry_raio_estrela.get())
            dist_au = float(self.entry_distancia.get())
            
            alb_terra = float(self.entry_albedo_terra.get())
            alb_oceano = float(self.entry_albedo_oceano.get())
            pct_agua = float(self.entry_agua.get())

            dist_m = dist_au * 1.496e11 

            # Criar simulador no C++ com Oceanos
            sim = motor_exoplaneta.SimuladorPlanetario(temp_e, raio_e, dist_m, alb_terra, alb_oceano, pct_agua, 0.7)
            
            t_global = sim.obter_temp_global()
            t_oceano = sim.obter_temp_oceano()
            t_terra = sim.obter_temp_terra()

            # Rede Neural aprende a prever a temperatura global baseada no albedo efetivo
            albedo_efetivo = alb_oceano * pct_agua + alb_terra * (1 - pct_agua)
            
            # Treinamento
            for _ in range(100):
                self.rede.treinar([temp_e/6000, dist_au/10, albedo_efetivo], [t_global/300], 0.01)

            predicao_global = self.rede.predizer([temp_e/6000, dist_au/10, albedo_efetivo])[0] * 300
            
            self.atualizar_grafico(t_global, t_oceano, t_terra, predicao_global)
            
            infos = f"Global: {t_global:.2f} K\nOceano: {t_oceano:.2f} K\nTerra: {t_terra:.2f} K\nIA (Global): {predicao_global:.2f} K"
            messagebox.showinfo("Resultados da Simulação", infos)

        except Exception as e:
            messagebox.showerror("Erro", str(e))

    def atualizar_grafico(self, t_global, t_oceano, t_terra, t_pred_ia):
        self.ax.clear()
        categorias = ['Global', 'Oceano', 'Terra', 'Rede Neural']
        valores = [t_global, t_oceano, t_terra, t_pred_ia]
        cores = ['gray', 'blue', 'green', 'purple']
        
        self.ax.bar(categorias, valores, color=cores)
        self.ax.set_ylabel("Temperatura (Kelvin)")
        self.ax.set_title("Temperaturas Simuladas (Multifásica)")
        self.ax.set_ylim(0, max(valores) * 1.2)
        
        for i, v in enumerate(valores):
            self.ax.text(i, v + 5, f"{v:.1f} K", ha='center')
        
        self.canvas.draw()

if __name__ == "__main__":
    root = tk.Tk()
    app = AppExoplaneta(root)
    root.mainloop()
