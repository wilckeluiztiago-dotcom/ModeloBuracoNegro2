import pandas as pd
import matplotlib.pyplot as plt
import sys

# Carregar Dados
import os

# Determinar caminho do arquivo
possible_paths = [
    'dados_trajetoria.csv',
    '../dados_trajetoria.csv'
]

file_path = None
for p in possible_paths:
    if os.path.exists(p):
        file_path = p
        break

if file_path is None:
    print("Erro: Arquivo 'dados_trajetoria.csv' não encontrado.")
    sys.exit()

df = pd.read_csv(file_path)

# Configuração de Estilo
plt.style.use('dark_background')

# Gráfico da Órbita (X vs Y)
plt.figure(figsize=(10, 10))
plt.plot(df['x'], df['y'], color='cyan', linewidth=1, label='Trajetória')
plt.scatter([0], [0], color='black', edgecolor='white', s=100, label='Buraco Negro')
plt.axis('equal')
plt.title('Órbita Relativística no Plano Equatorial\nAutor: Luiz Tiago Wilcke')
plt.xlabel('x (m)')
plt.ylabel('y (m)')
plt.legend()
plt.grid(alpha=0.2)
plt.savefig('viz/orbita.png')
print("Gráfico viz/orbita.png salvo.")

# Gráfico da Distância Radial (R vs T)
plt.figure(figsize=(12, 6))
plt.plot(df['t'], df['r'], color='orange')
plt.title('Distância Radial em Função do Tempo\nAutor: Luiz Tiago Wilcke')
plt.xlabel('Tempo Coordenado t (s)')
plt.ylabel('Raio r (m)')
plt.grid(alpha=0.2)
plt.savefig('viz/distancia_radial.png')
print("Gráfico viz/distancia_radial.png salvo.")
