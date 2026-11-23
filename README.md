# Fábrica em Marte - Checkpoint 2

Ricardo Santos - 2024117073
Yasmine Pina - 2024153072

Projeto em C++17, sem vetores ou outras coleções standard. Os valores de
Settings.h foram preservados.

## Compilação no CLion

Abrir a pasta que contém CMakeLists.txt, recarregar o projeto CMake e executar
o alvo poo_2627 como CMake Application. Em alternativa:

```text
cmake -S . -B build
cmake --build build
```

## Mapa e utilização

mapa.txt acompanha o projeto e é copiado pelo CMake para a pasta de compilação.
Usar a pasta do projeto ou a de compilação como diretório de trabalho.
Numa nova execução:

```text
carrega mapa.txt
compra p ac d
compra t ad d
compra s ae b
avanca 10
lposicao ae
estado
ajuda compra
fim
```

A extração e a perda de itens são aleatórias, de acordo com Settings.
Não executar fabrica antes de carrega: só se pode criar a fábrica uma vez.
O mapa começa com linhas e colunas e contém exatamente essa quantidade de
linhas e caracteres. Símbolos: . solo, # cratera, % ferro, $ silício, ~ gelo.
Aceita UTF-8 com ou sem BOM e finais de linha Windows/Linux. Guardar mapas
UTF-16 como UTF-8. Usar aspas nos caminhos com espaços. Os caminhos relativos,
incluindo os de scripts, partem do diretório de trabalho do programa.

## Funcionalidade do checkpoint

- Ecrã, criação aleatória, leitura do mapa e consulta do terreno.
- Os 17 comandos têm classes próprias, validação e ajuda geral/detalhada.
- compra, vende e roda gerem os seis tipos de máquina, com custos de Settings.
- avanca chama as máquinas e apresenta o ecrã em cada instante.
- Silo com fila FIFO dinâmica, sem capacidade fixa: recebe qualquer item,
  perde probabilisticamente o mais antigo e tenta entregar o primeiro restante.
- Início da atuação das máquinas através de perfuradoras e transportadores.
  Itens recebidos ou extraídos num instante só avançam no seguinte.
- estado e lposicao incluem máquinas, conteúdo e configuração.
- executa usa o mesmo processamento do teclado. fim termina também os scripts
  exteriores. A recursão fica limitada a 16 ficheiros encadeados.

Os ciclos completos de refinaria, oficina e lançador ficam para a entrega
final. Estas máquinas já podem ser compradas, vendidas, orientadas e consultadas,
mas ainda não recebem nem processam itens. Por isso, os totais de envios e o
número de engenheiros permanecem em zero neste checkpoint.

melhora, contrata, atribui, despede, grava e recupera validam os parâmetros e
apresentam ajuda, mas informam que a ação fica para a entrega final.
Fabrica, Maquina e Silo fazem cópias profundas dos recursos que possuem.
Cada máquina é duplicada pelo seu método virtual clone, preservando o tipo.
Os comandos grava e recupera continuam reservados à entrega final.

Relatorio_Meta2.pdf descreve as classes, as decisões e a participação individual.
O ZIP inclui o projeto, o mapa e o relatório, sem executáveis, testes ou ficheiros
do ambiente local.
