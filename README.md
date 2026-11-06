# POO 2026/2027 - Meta 1

Ricardo Santos - 2024117073
Yasmine Pina - 2024153072

Simulador de fábrica em Marte, limitado ao checkpoint 1. Implementa o ecrã
virtual, criação de terreno aleatório ou por mapa, apresentação da fábrica e
painel, consulta do terreno e saída limpa.

## Compilar e executar

No CLion, abrir esta pasta como projeto CMake, escolher a toolchain MinGW e
executar o alvo **poo_2627** (CMake Application). Não executar main.cpp isoladamente.
O projeto está configurado para C++20. O programa só utiliza a biblioteca standard.

Com CMake disponível no PATH:

```text
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Os testes também podem ser executados pelos alvos `teste_ecra` e `teste_meta1`.
CMake copia `exemplos` para a pasta de compilação, permitindo usar os mapas a
partir da raiz do projeto ou dessa pasta.

## Demonstração da Meta 1

A demonstração recebe o nome da operação e todos os parâmetros na mesma linha:

| Entrada | Resultado |
| --- | --- |
| `fabrica 12 20` | Cria uma fábrica aleatória de 12 linhas e 20 colunas. |
| `carrega exemplos/mapa1.txt` | Cria a fábrica a partir do mapa fornecido. |
| `carrega "pasta com espacos/mapa.txt"` | Aceita caminhos com espaços entre aspas. |
| `lposicao ac` | Consulta apenas o terreno de ac. |
| `lposicao aa 1` | Consulta um quadrado de raio 1, recortado nos limites. |
| `fim` | Termina e liberta os recursos. |

Escolher **uma** das formas de criação em cada execução. A fábrica não pode ser
substituída ou redimensionada. Um erro permite tentar de novo. O fim da entrada
(EOF) também termina o programa.

Exemplo completo:

```text
carrega exemplos/mapa1.txt
lposicao ac
lposicao aa 1
fim
```

Este menu demonstra as funcionalidades da Meta 1. A hierarquia polimórfica
`Comando`, os comandos textuais completos, `ajuda`, `executa`, máquinas e tempo
ficam apenas planeados: pertencem às etapas seguintes do enunciado.

## Mapas e configuração

A primeira linha contém dois inteiros positivos, linhas e colunas. Seguem-se
exatamente tantas linhas quantas as indicadas, cada uma com o número exato de
colunas. Símbolos: `.` solo, `#` cratera, `%` ferro, `$` silício e `~` gelo.
São aceites finais de linha LF/CRLF e a última linha pode terminar sem newline.
Espaços no terreno, símbolos desconhecidos e linhas adicionais são erros.

Limites, contagens, créditos e quantidades dos depósitos vêm de `Settings.h`.
Uma área aleatória que não comporte as crateras e depósitos é rejeitada sem
reduzir as quantidades. Com os valores fornecidos, são necessárias 25 posições.
Um mapa pode ser menor: `exemplos/mapa_minimo.txt` demonstra 1x1. As quantidades
dos depósitos de ambos os modos são aleatórias no intervalo inclusivo configurado.
No ecrã, o solo é um espaço. O painel mostra os créditos iniciais e zero instantes,
máquinas e engenheiros: informação parcial, sem simulação nesta meta.

## Documentação e entrega

- `docs/PLANEAMENTO.md`: classes atuais e futuras, relações e decisões.
- `docs/VALIDACAO.md`: verificações e roteiro de defesa.
- `Relatorio_Meta1.pdf`: relatório, capa e quatro páginas de conteúdo.
- `entrega/`: ZIP com projeto e relatório, sem executáveis ou ficheiros de build.

Os valores de Settings foram preservados; só a decoração dos comentários foi
simplificada. O trabalho do ano passado não faz parte deste projeto.

Plano: https://app.notion.com/p/40d048971f7d8199a4f7f97d2b908c8a

## Integração da versão da Yasmine

Foram aproveitados os nomes descritivos das operações e a leitura por streams.
A conversão valida o parâmetro inteiro completo e rejeita overflow; caminhos
com espaços são lidos entre aspas, preservando barras invertidas. Coordenadas
e raio são validados antes da consulta.

Mantêm-se as seis classes, o Settings fornecido, os mapas, o raio, o tamanho
adaptável do ecrã e a geração sem sobreposições nem ciclos de procura de espaço.
Os nomes são entradas da demonstração da Meta 1; a hierarquia de comandos
continua planeada para a Meta 2.
