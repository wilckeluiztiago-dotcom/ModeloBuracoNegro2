import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.animation as animation
import os
import sys

# Configurar caminho
possible_paths = ['dados_trajetoria.csv', '../dados_trajetoria.csv']
file_path = None
for p in possible_paths:
    if os.path.exists(p):
        file_path = p
        break

if not file_path:
    print("Dados não encontrados.")
    sys.exit()

# Carregar dados (Downsample para o GIF não ficar gigante)
df = pd.read_csv(file_path)
step = max(1, len(df) // 500) # Limitar a 500 frames
df_small = df.iloc[::step]

fig, ax = plt.subplots(figsize=(8, 8))
plt.style.use('dark_background')

# Limites
limit = max(df['x'].abs().max(), df['y'].abs().max()) * 1.1
ax.set_xlim(-limit, limit)
ax.set_ylim(-limit, limit)
ax.set_aspect('equal')

# Elementos
black_hole = plt.Circle((0, 0), 295413, color='black', zorder=10) # Rs aprox
photon_sphere = plt.Circle((0, 0), 295413*1.5, color='orange', fill=False, linestyle='--', zorder=5)
ax.add_artist(black_hole)
ax.add_artist(photon_sphere)

line, = ax.plot([], [], color='cyan', lw=1)
point, = ax.plot([], [], 'o', color='yellow')

def init():
    line.set_data([], [])
    point.set_data([], [])
    return line, point

x_data = df_small['x'].values
y_data = df_small['y'].values

def update(frame):
    # Rastro
    current_slice_start = max(0, frame - 50)
    line.set_data(x_data[current_slice_start:frame], y_data[current_slice_start:frame])
    # Ponto atual
    point.set_data([x_data[frame]], [y_data[frame]])
    ax.set_title(f"Simulação Buraco Negro - Frame {frame}")
    return line, point

ani = animation.FuncAnimation(fig, update, frames=len(df_small), init_func=init, blit=True)

output_file = 'viz/animacao_preview.gif'
print(f"Gerando {output_file}...")
ani.save(output_file, writer='pillow', fps=30)
print("Concluído.")
