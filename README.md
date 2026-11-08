# Fábrica em Marte - POO 2026/2027

Ricardo Santos - 2024117073

Yasmine Pina - 2024153072

Projeto em C++17 para a Meta 1: ecrã virtual, criação e apresentação da fábrica,
carregamento de mapas, consulta do terreno e saída do programa.

## Compilar

No CLion, abrir a pasta que contém CMakeLists.txt e executar o alvo
`poo_2627` como CMake Application. Não executar main.cpp isoladamente.

Com CMake e um compilador C++17 configurados:

```text
cmake -S . -B build
cmake --build build
```

## Utilização

Escrever a operação e os parâmetros na mesma linha:

| Operação | Resultado |
| --- | --- |
| `fabrica 10 10` | Cria terreno aleatório com 10 linhas e 10 colunas. |
| `carrega "caminho/mapa.txt"` | Cria terreno a partir de um ficheiro fornecido pelo utilizador. |
| `lposicao ac` | Consulta o terreno de ac. |
| `lposicao aa 1` | Consulta a área de raio 1 em redor de aa. |
| `fim` | Termina o programa. |

Escolher uma das formas de criação por execução. A fábrica não pode ser
substituída nem redimensionada. Entradas inválidas permitem tentar novamente.

## Mapas e Settings

A primeira linha do mapa contém linhas e colunas. Seguem-se as linhas do terreno,
com o número exato de caracteres indicado: `.` solo, `#` cratera, `%` ferro,
`$` silício e `~` gelo. Usar aspas nos caminhos que contenham espaços.

Dimensões máximas, contagens, créditos e quantidades vêm de Settings.h.
Com os valores fornecidos, o terreno aleatório precisa de pelo menos 25 posições.
O painel apresenta informação parcial; não existe avanço de tempo nesta meta.

## Organização

- main.cpp: leitura, validação e execução das operações.
- Ecra: buffer de caracteres, cursor, escrita e molduras.
- Posicao: coordenadas e conversão de letras.
- Terreno: tipo e quantidade de recurso.
- Fabrica: criação, mapas e consultas.
- Interface: apresentação da fábrica e das consultas.
- Relatorio_Meta1.pdf: decisões e planeamento das classes futuras.

O código utiliza a biblioteca standard. As validações usam condições e resultados
de sucesso/erro, sem exception ou stdexcept. Os limites e o baralhamento usam
comparações e ciclos, sem algorithm. Mantém-se limits. A geração usa rand e srand de cstdlib, com time de ctime.
A semente é inicializada uma vez no main. O baralhamento mantém posições únicas;
as quantidades respeitam o intervalo de Settings. O operador % pode favorecer
ligeiramente certos resultados; execuções iniciadas no mesmo segundo podem
produzir o mesmo terreno.

Os testes, materiais das aulas, ficheiros temporários e produtos de compilação
não fazem parte desta versão do repositório. O ZIP da entrega é mantido localmente.
