# Fábrica em Marte

Simulador de uma fábrica em Marte, desenvolvido em **C++17** para a unidade curricular de Programação Orientada a Objetos do ISEC, no ano letivo de 2026/2027.

O objetivo é construir uma linha de produção que transforme recursos marcianos em produtos para enviar à Terra. O jogador escolhe a localização e a orientação das máquinas, gere os créditos disponíveis e distribui engenheiros pela fábrica.

O tempo avança por comando. Entre dois instantes, é possível consultar o terreno, alterar a linha de produção ou guardar o estado da fábrica para experimentar outra estratégia.

## Compilar e executar

O projeto requer **CMake 3.20 ou superior** e um compilador com suporte para **C++17**. Foi testado em Windows com CLion e MinGW.

### No CLion

1. Abra como projeto a pasta que contém o [CMakeLists.txt](CMakeLists.txt).
2. Aguarde a configuração do CMake e selecione o alvo `poo_2627`.
3. Clique em **Run** e introduza os comandos na consola.

### No terminal

Com o compilador e o Ninja disponíveis no terminal, execute estes comandos na raiz do projeto.

```sh
cmake -S . -B build -G Ninja
cmake --build build
cd build
./poo_2627
```

No PowerShell, use `.\poo_2627.exe` na última linha. O CMake copia os mapas e o guião de demonstração para a pasta de compilação. O simulador procura os ficheiros com caminhos relativos na pasta de trabalho atual.

## Primeira simulação

Numa sessão nova, introduza na consola do simulador os seguintes comandos, um por linha.

```text
executa demo.txt
fim
```

O [guião de demonstração](demo.txt) carrega o mapa [linha.txt](linha.txt), instala perfuradoras e refinarias e abastece uma oficina com placas de ferro, silício puro e água. A oficina combina estes materiais num kit de habitat, que o lançador pode enviar à Terra.

No final, compare as duas consultas de `estado`. A primeira mostra a fábrica depois de avançar seis instantes. A segunda mostra a fábrica após `recupera teste`, de volta ao instante 37. As gravações ficam em memória durante a sessão e desaparecem ao sair.

## Construir uma linha de produção

Para acompanhar um item de máquina em máquina, inicie outra sessão e execute a sequência abaixo.

```text
carrega linha.txt
compra p ca d
compra t cb d
compra s cc d
melhora ca
melhora ca
melhora ca
melhora ca
avanca 3
lposicao ca
avanca
lposicao cb
avanca
lposicao cc
estado
fim
```

As quatro melhorias reduzem a probabilidade de perda da perfuradora a zero. As três consultas permitem seguir o mesmo minério de ferro. Cada item avança, no máximo, uma posição por instante.

| Instante | Posição | Observação |
| --- | --- | --- |
| 3 | `ca` | A perfuradora extraiu minério de ferro. |
| 4 | `cb` | O transportador recebeu o minério. |
| 5 | `cc` | O silo recebeu o minério e guarda-o por ordem de chegada. |

## Ler o mapa e os comandos

Uma posição tem duas letras minúsculas. A primeira indica a linha e a segunda indica a coluna. Assim, `ca` corresponde à terceira linha e à primeira coluna. A direção de saída pode ser `c` (cima), `b` (baixo), `e` (esquerda) ou `d` (direita).

Nos ficheiros de mapa, a primeira linha indica o número de linhas e de colunas. Cada linha seguinte representa uma linha do terreno. O ficheiro [mapa.txt](mapa.txt) contém um exemplo de 6 × 10 posições.

**Símbolos do terreno** — `.` solo, `#` cratera, `%` ferro, `$` silício e `~` gelo.

| Código de compra | Máquina | Função |
| --- | --- | --- |
| `p` | Perfuradora | Extrai matéria-prima de um depósito. |
| `t` | Transportador | Encaminha itens na direção de saída. |
| `r` | Refinaria | Transforma matéria-prima em materiais para a oficina. |
| `o` | Oficina | Combina os materiais refinados em kits de habitat. |
| `s` | Silo | Armazena itens e entrega primeiro o mais antigo. |
| `l` | Lançador | Envia itens para a Terra em troca de créditos. |

### Referência rápida

Os parâmetros entre `< >` são obrigatórios e os que aparecem entre `[ ]` são opcionais. Para consultar exemplos e condições de utilização, escreva `ajuda` seguido do nome do comando, como em `ajuda compra`.

| Operação | Comandos |
| --- | --- |
| Criar uma fábrica aleatória ou carregar um mapa | `fabrica <linhas> <colunas>` · `carrega <ficheiro>` |
| Instalar e gerir máquinas | `compra <tipo> <lc> <dir>` · `roda <lc> <dir>` · `melhora <lc>` · `vende <lc>` |
| Gerir engenheiros | `contrata <nome>` · `atribui <id> <lc>` · `despede <id>` |
| Avançar e consultar a simulação | `avanca [n]` · `estado` · `lposicao <lc> [raio]` |
| Guardar e repor o estado da sessão | `grava <nome>` · `recupera <nome>` |
| Executar um ficheiro de comandos | `executa <ficheiro>` |
| Consultar a ajuda ou sair | `ajuda [comando]` · `fim` |

## Arquitetura

- [Analisador](Analisador.h) interpreta as linhas do teclado e dos ficheiros. Cada classe derivada de [Comando](Comando.h) valida os seus parâmetros, fornece ajuda e executa a operação.
- [Fabrica](Fabrica.h) gere o terreno, as máquinas, os engenheiros e os créditos. Coordena cada instante e cria cópias independentes do estado da simulação.
- [Terreno](Terreno.h), [Maquina](Maquina.h) e [Item](Item.h) definem as interfaces comuns das respetivas hierarquias. O polimorfismo permite à fábrica acionar máquinas de tipos diferentes através da mesma operação, `atuar()`.
- [Interface](Interface.h) organiza a apresentação na consola. [Ecra](Ecra.h) constrói a representação textual da fábrica e do painel de estado.
- [Settings](Settings.h) reúne os parâmetros da simulação, incluindo custos, durações e probabilidades de perda.

## Autores

Ricardo Santos e Yasmine Pina · Grupo P5-20 · ISEC

[Consultar o relatório final (PDF)](Relatorio_Final.pdf)
