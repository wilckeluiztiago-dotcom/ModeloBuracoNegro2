# Modelo Matemático de Buraco Negro

**Autor:** **Luiz Tiago Wilcke**

Este projeto implementa uma simulação numérica de alta precisão (14 dígitos) das equações geodésicas de uma partícula orbitando um Buraco Negro de Schwarzschild com 100 massas solares.

O modelo é implementado em C++ para o núcleo numérico e Python para visualização (animação e gráficos).

## Equações Utilizadas

O modelo resolve as equações geodésicas baseadas na métrica de Schwarzschild.

### Métrica de Schwarzschild
O elemento de linha em coordenadas esféricas $(t, r, \theta, \phi)$ é dado por:

$$ ds^2 = c^2 d\tau^2 = \left(1 - \frac{R_s}{r}\right) c^2 dt^2 - \left(1 - \frac{R_s}{r}\right)^{-1} dr^2 - r^2 d\theta^2 - r^2 \sin^2\theta d\phi^2 $$

Onde $R_s = \frac{2GM}{c^2}$ é o raio de Schwarzschild.

### Equações de Movimento (Geodésicas)
Para o plano equatorial ($\theta = \pi/2, \dot{\theta}=0$), o sistema de equações diferenciais resolvido numericamente é derivadas do Lagrangiano:

1. **Aceleração Temporal:**
$$ \frac{d^2t}{d\tau^2} = -\frac{R_s}{r(r - R_s)} \frac{dr}{d\tau} \frac{dt}{d\tau} $$

2. **Aceleração Radial:**
$$ \frac{d^2r}{d\tau^2} = -\frac{GM}{r^2}\left(1 - \frac{R_s}{r}\right)\left(\frac{dt}{d\tau}\right)^2 + \frac{R_s}{2r(r - R_s)}\left(\frac{dr}{d\tau}\right)^2 + (r - R_s)\left(\frac{d\phi}{d\tau}\right)^2 $$

3. **Aceleração Azimutal:**
$$ \frac{d^2\phi}{d\tau^2} = -\frac{2}{r} \frac{dr}{d\tau} \frac{d\phi}{d\tau} $$

## Compilação e Uso

### Pré-requisitos
- Compilador C++ (g++)
- Python 3
- Bibliotecas Python: `pygame`, `pandas`, `matplotlib`

### 1. Compilar e Executar o Modelo (C++)
Na pasta raiz do projeto:

```bash
# Compilar
g++ main.cpp BuracoNegro.cpp -o modelo_buraco_negro -O3

# Executar
./modelo_buraco_negro
```
Isso gerará o arquivo `dados_trajetoria.csv`.

### 2. Gerar Gráficos e Animação
Na pasta raiz ou pasta `viz/`:

```bash
# Gerar gráficos estáticos
python3 viz/graficos.py

# Rodar animação em tempo real
python3 viz/animacao.py
```

## Estrutura do Código
- `BuracoNegro.hpp/cpp`: Implementação da classe com equações em C++. Variáveis em português (`massa`, `velocidade`, `posicao`, etc.).
- `main.cpp`: Configuração das condições iniciais e loop principal.
- `viz/`: Scripts de visualização Python.

## Resultados
Os dados numéricos são gerados com precisão de `long double` e salvos com 14 casas decimais para análise precisa de efeitos relativísticos, como a precessão do periastro.

## Termodinâmica e Evaporação (Radiação de Hawking)

O modelo inclui cálculos de efeitos quânticos semiclássicos próximos ao horizonte de eventos.

### Temperatura de Hawking
A temperatura de radiação de corpo negro emitida pelo buraco negro é inversamente proporcional à sua massa:

$$ T_H = \frac{\hbar c^3}{8 \pi G M k_B} $$

### Tempo de Vida (Evaporação)
Devido à perda de energia por radiação, o buraco negro perde massa e eventualmente evapora. O tempo total estimado é:

$$ t_{evap} = \frac{5120 \pi G^2 M^3}{\hbar c^4} $$

### Entropia de Bekenstein-Hawking
A medida da informação oculta no interior do horizonte de eventos:

$$ S_{BH} = \frac{k_B c^3 A}{4 G \hbar} = \frac{k_B A}{4 l_P^2} $$

Onde $A = 4\pi R_s^2$ é a área do horizonte.
