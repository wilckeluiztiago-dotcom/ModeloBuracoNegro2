import pygame
import pandas as pd
import sys
import math

# Inicialização do Pygame
pygame.init()

# Configurações de Tela
WIDTH, HEIGHT = 1300, 1000
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Simulação Buraco Negro - Autor: Luiz Tiago Wilcke")

# Cores
BLACK = (0, 0, 0)
WHITE = (255, 255, 255)
YELLOW = (255, 255, 0)
DARK_GREY = (20, 20, 20)
BLUE = (50, 50, 255)

# Carregar Dados
import os

# Determinar caminho do arquivo
possible_paths = [
    'dados_trajetoria.csv',
    '../dados_trajetoria.csv',
    'ModeloBuracoNegro/dados_trajetoria.csv'
]

file_path = None
for p in possible_paths:
    if os.path.exists(p):
        file_path = p
        break

if file_path is None:
    print("Erro: Arquivo 'dados_trajetoria.csv' não encontrado em nenhum local esperado.")
    sys.exit()

df = pd.read_csv(file_path)
print(f"Dados carregados de {file_path}: {len(df)} pontos.")

# Escala
# Precisamos mapear as coordenadas (x,y) grandes do espaço para a tela.
# Encontrar max dimensão
max_dist = max(df['x'].abs().max(), df['y'].abs().max())
scale = (min(WIDTH, HEIGHT) / 2) / (max_dist * 1.1) # 10% de margem

# Centro da tela
center_x, center_y = WIDTH // 2, HEIGHT // 2

# Relógio para controle de FPS
clock = pygame.time.Clock()
speed_multiplier = 20 # Acelerar animação

# Loop Principal
running = True
index = 0
trail = []
TRAIL_LENGTH = 1000

font = pygame.font.SysFont("monospace", 16)

while running:
    # Eventos
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False

    # Atualização de lógica
    for _ in range(speed_multiplier):
        if index < len(df):
            row = df.iloc[index]
            x_screen = int(center_x + row['x'] * scale)
            y_screen = int(center_y - row['y'] * scale) # Y invertido no pygame
            trail.append((x_screen, y_screen))
            if len(trail) > TRAIL_LENGTH:
                trail.pop(0)
            index += 1
        else:
            # Reiniciar ou pausar no fim? Vamos reiniciar.
            index = 0
            trail.clear()

    # Desenho
    screen.fill(BLACK)

    # Desenhar grade de fundo (opcional)
    # pygame.draw.line(screen, DARK_GREY, (center_x, 0), (center_x, HEIGHT))
    # pygame.draw.line(screen, DARK_GREY, (0, center_y), (WIDTH, center_y))

    # Desenhar Buraco Negro (Horizonte de Eventos)
    # Raio de Schwarzchild precisa ser calculado ou pego escalarmente. 
    # Sabemos que começou em 20 RS. Então RS = max_dist / 20 aprox (se for circular).
    # Melhor pegar do primeiro ponto se R for aprox constante, mas R muda.
    # Vamos estimar visualmente: max_dist ~ 20Rs => Rs ~ max_dist/20
    # Mas o código C++ diz exato: Rs = 295413 m. R inicial = 5.9e6 m.
    # Scale * Rs
    # Vamos pegar o Rs do arquivo C++ se possível, ou hardcoded para visualização correta
    # Do output anterior: Raio de Schwarzschild: 295413 metros.
    rs_real = 295413.0
    rs_screen = max(2, int(rs_real * scale))
    
    # Desenhar Esfera de Fótons (1.5 Rs) e Horizonte (1.0 Rs)
    pygame.draw.circle(screen, (30, 30, 30), (center_x, center_y), int(rs_screen * 2.5), 1) # Disco de acresção? não, só orbita visual
    pygame.draw.circle(screen, (100, 50, 0), (center_x, center_y), int(rs_screen * 1.5), 1) # Esfera de fótons
    pygame.draw.circle(screen, (0, 0, 0), (center_x, center_y), rs_screen) # Horizonte (preto)
    pygame.draw.circle(screen, (100, 100, 100), (center_x, center_y), rs_screen, 1) # Borda do Horizonte

    # Desenhar rastro
    if len(trail) > 1:
        pygame.draw.lines(screen, BLUE, False, trail, 2)

    # Desenhar partícula
    if trail:
        pygame.draw.circle(screen, YELLOW, trail[-1], 4)

    # Info
    if index < len(df):
        cur_row = df.iloc[index-1] if index > 0 else df.iloc[0]
        label = font.render(f"Tempo: {cur_row['t']:.2f} s | R: {cur_row['r']:.2e} m", 1, WHITE)
        screen.blit(label, (10, 10))
    
    author_label = font.render("Autor: Luiz Tiago Wilcke", 1, (150, 150, 150))
    screen.blit(author_label, (WIDTH - 250, HEIGHT - 30))

    pygame.display.flip()
    clock.tick(60)

pygame.quit()
