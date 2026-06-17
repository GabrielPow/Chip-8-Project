<div style="text-align: right;">
  <a href="README.md">English</a> | <a href="README.pt.md">Português</a>
</div>

# Emulador Chip-8

Uma implementação em C++ de um emulador CHIP-8 para a clássica máquina virtual dos anos 1970. Este projeto serve como uma exploração prática de arquitetura de computadores e programação de baixo nível.

## Motivação do Projeto

Este emulador foi criado com dois objetivos principais de aprendizado em mente:

1. **Entender C++**: Construir este projeto proporcionou experiência prática com fundamentos de C++, incluindo gerenciamento de memória, design orientado a objetos e o uso de bibliotecas externas como SDL3 para renderização gráfica.

2. **Entender Arquitetura de Computadores**: Ao implementar um emulador do zero, ganhei insights mais profundos sobre como processadores funcionam em um nível fundamental. A máquina virtual CHIP-8 serve como uma plataforma educacional ideal — simples o suficiente para ser compreensível, mas complexa o bastante para cobrir conceitos essenciais de design de CPU.

O CHIP-8 é uma máquina virtual dos anos 1970, originalmente projetada para tornar jogos mais portáteis entre diferentes plataformas. Sua simplicidade a torna um excelente assunto para aprender princípios de emulação.

## Arquitetura do Projeto

Este emulador é estruturado como um sistema CHIP-8 simples e modular com estes componentes principais:

- **CPU / Motor de Opcodes**: Implementa o ciclo de busca-decodificação-execução do CHIP-8, lê opcodes de 2 bytes da memória e realiza operações de registrador, pilha, temporizadores, entrada e exibição.
- **Memória & Registradores**: Armazena o espaço de endereço de 4K do CHIP-8, incluindo a área do interpretador, dados do ROM carregado, registradores gerais V, registrador de índice, contador de programa, ponteiro de pilha e temporizadores de atraso/som.
- **Sistema Gráfico**: Usa um buffer de quadro monocromático de 64x32 para renderizar sprites e atualizações de tela. O SDL3 é usado para criação de janela, escala e apresentação da exibição ao usuário.
- **Entrada / Manipulação do Teclado**: Mapeia eventos de teclado do host para o teclado de 16 teclas do CHIP-8 para que os programas possam detectar pressionamentos e liberações de teclas.
- **Abstração de Plataforma**: Mantém o código específico do SDL3 para janela, áudio e temporização separado da lógica da CPU, tornando o núcleo do emulador mais fácil de entender e manter.

Juntas, essas peças formam uma arquitetura clássica de emulador CHIP-8: a CPU executa instruções da memória, atualiza o estado e os temporizadores, o sistema gráfico renderiza as mudanças de tela e a entrada/estado são comunicados por meio de uma camada de plataforma limpa.

## O Que Eu Aprendi

### O Ciclo Buscar-Decodificar-Executar

O coração de qualquer CPU é o ciclo buscar-decodificar-executar — o processo fundamental que impulsiona toda computação. Ao construir este emulador, desenvolvi uma compreensão prática de:
- **Busca**: Recuperar a próxima instrução da memória no contador de programa
- **Decodificação**: Interpretar a instrução binária para determinar qual operação executar
- **Execução**: Realizar a operação e atualizar o estado do sistema

Esse ciclo se repete bilhões de vezes por segundo em processadores modernos, mas implementá-lo explicitamente em um emulador torna o conceito cristalino.

### Tipos de Dados Sem Sinal vs. Com Sinal

Uma lição crítica foi entender as implicações dos tipos de dados sem sinal versus com sinal. No CHIP-8:
- **Valores sem sinal** são usados para endereços de memória e padrões brutos de bits, permitindo toda a faixa de valores positivos
- **Valores com sinal** são necessários para operações que precisam representar números negativos ou usar aritmética em complemento de dois

Escolher o tipo de dado correto evita bugs sutis e garante o comportamento adequado de operações aritméticas e comparações.

### Renderização Gráfica

Implementar gráficos foi esclarecedor de várias maneiras:
- Entender como funcionam os buffers de quadro — um array 2D de pixels que representa o que é exibido na tela
- Aprender sobre os requisitos de sincronização entre emulação e renderização (assegurando que a emulação execute na velocidade correta)
- Usar SDL3 para abstrair o código específico da plataforma e focar na lógica de emulação

Os gráficos monocromáticos simples do CHIP-8 (64x32 pixels) tornaram isso uma introdução gerenciável à programação gráfica.

## Compilação e Execução

### Pré-requisitos
- Compilador C++ (GCC/G++ ou compatível)
- Bibliotecas de desenvolvimento SDL3
- CMake ou um sistema de build

### Compilando
Crie um arquivo .bat e compile usando C++ com as pastas lib e include do SDL3

Ou use a tarefa de build fornecida no VS Code.

## Fontes

Este projeto foi construído com referência a vários recursos excelentes:

- **[How to write an emulator: Chip-8 interpreter](https://multigesture.net/articles/how-to-write-an-emulator-chip-8-interpreter/)** por Laurence Miller - Um guia abrangente sobre a arquitetura e conjunto de instruções do CHIP-8
- **[Building a Chip-8 Emulator](https://austinmorlan.com/posts/chip8_emulator/)** por Austin Morlan - Passo a passo detalhado de implementação com excelentes explicações
- **[Timendus Chip-8 Test Suite](https://github.com/Timendus/chip8-test-suite/tree/main)** - Arquivos ROM e casos de teste para validar o comportamento do emulador
- **[CHIP-8 Variant Opcode Table](https://chip8.gulrak.net/#quirk5)** - Tabela de variantes de opcodes do CHIP-8

## Notas de Implementação

Esta é uma implementação do **CHIP-8 original**, não das extensões Super-Chip. O emulador se concentra na funcionalidade principal e na precisão em relação à especificação original.