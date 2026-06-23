# GraphFusion

Sistema embarcado para visualização e exploração interativa de funções matemáticas utilizando ESP32 e display TFT ILI9341.

## Sobre o Projeto

O **GraphFusion** é uma calculadora gráfica física desenvolvida com ESP32 que permite a visualização em tempo real de diferentes tipos de funções matemáticas. Por meio de potenciômetros, o usuário pode alterar os coeficientes da função exibida, enquanto um botão permite alternar entre os diferentes modelos matemáticos disponíveis.

O projeto foi desenvolvido com fins educacionais e demonstrativos, servindo como uma plataforma de aprendizado para conceitos de programação embarcada, eletrônica, matemática aplicada e visualização gráfica.

> Este projeto é o meu primeiro projeto utilizando ESP32 e um treinamento para o desenvolvimento de sistemas embarcados mais complexos no futuro. Seu objetivo principal é consolidar conhecimentos fundamentais sobre manipulação de hardware, processamento matemático e renderização gráfica em microcontroladores.

---

## Desenvolvedor

**[Luiz Holanda](https://www.linkedin.com/in/luiz-holanda-030bb0282/)**

---

## Demonstração

### Simulação no Wokwi

[LINK WOKWI](https://wokwi.com/projects/466314037421175809)

---

## Tecnologias Utilizadas

* ESP32
* Arduino Framework
* Display TFT ILI9341
* Biblioteca Adafruit GFX
* Biblioteca Adafruit ILI9341
* Wokwi Simulator

---

## Funcionalidades

* Alteração dinâmica de coeficientes através de potenciômetros.
* Troca de funções matemáticas por botão físico.
* Renderização gráfica em tempo real.
* Exibição da equação atual na tela.
* Monitor Serial para acompanhamento dos coeficientes e resultados.
* Ajuste automático da escala vertical do gráfico.

---

## Hardware Utilizado

| Componente          | Quantidade |
| ------------------- | ---------- |
| ESP32               | 1          |
| Display TFT ILI9341 | 1          |
| Potenciômetros      | 3          |
| Botão Push Button   | 1          |
| Jumpers             | Diversos   |

---

# Circuito em Simulação

![Circuito](./img/circuito.jpeg)

---

# Funções Implementadas

## 1. Função Seno

Equação:

```math
f(x) = A \cdot sen(Bx) + C
```

Permite visualizar oscilações periódicas típicas de fenômenos ondulatórios.

![Função Seno](./img/seno.jpeg)

---

## 2. Função Cosseno

Equação:

```math
f(x) = A \cdot cos(Bx) + C
```

Semelhante à função seno, porém deslocada em fase.

![Função Cosseno](./img/cosseno.jpeg)

---

## 3. Função Tangente

Equação:

```math
f(x) = A \cdot tan(Bx) + C
```

Apresenta assíntotas verticais e crescimento não limitado em determinados pontos.

![Função Tangente](./img/tangente.jpeg)

---

## 4. Função Logarítmica

Equação:

```math
f(x) = A \cdot log(Bx) + C
```

Utilizada para representar processos de crescimento desacelerado. (Log Natural)

![Função Logarítmica](./img/logaritmo.jpeg)

---

## 5. Função Exponencial

Equação:

```math
f(x) = A \cdot e^{Bx} + C
```

Representa fenômenos de crescimento ou decaimento exponencial.

![Função Exponencial](./img/exponencial.jpeg)

---

## 6. Função Afim

Equação:

```math
f(x) = Ax + C
```

Modelo matemático de uma reta.

![Função Afim](./img/afim.jpeg)

---

## 7. Função Quadrática

Equação:

```math
f(x) = A(Bx)^2 + C
```

Permite a visualização de parábolas e seus comportamentos.

![Função Quadrática](./img/quadratica.jpeg)

---

# Controles

## Potenciômetro A

Controla o coeficiente de amplitude da função.

## Potenciômetro B

Controla a frequência, inclinação ou taxa de crescimento da função.

## Potenciômetro C

Controla o deslocamento vertical da função.

## Botão

Alterna entre as funções disponíveis.

---

# Objetivos de Aprendizagem

Este projeto foi desenvolvido para praticar:

* Programação em C++ para microcontroladores.
* Manipulação de displays gráficos.
* Utilização de bibliotecas gráficas.
* Leitura de entradas analógicas.
* Tratamento de eventos por botão.
* Matemática aplicada à computação.
* Simulação de sistemas embarcados.

---

# Melhorias Futuras

* Interface gráfica com menus.
* Zoom e movimentação do gráfico.
* Armazenamento de configurações.
* Seleção direta das funções.
* Geração de múltiplos gráficos simultâneos.
* Exportação de dados.
* Suporte a mais funções matemáticas.
* Utilização de tela touchscreen.

---

# Licença

Este projeto é disponibilizado exclusivamente para fins educacionais e de estudo.
