# Planeamento de classes

## Implementadas na Meta 1

Cada classe implementada tem o seu par .h/.cpp. Settings permanece no cabeçalho
fornecido, com constantes inline de C++17.

| Classe | Responsabilidade e funções principais | Relações |
| --- | --- | --- |
| Ecra | Buffer de caracteres; limpar, posicionarCursor, escrever, moldura, mostra, linhas, colunas. | Usa Settings; desconhece o domínio. |
| Posicao | Guarda linha/coluna desde zero; deTexto, formatoValido e texto. | Valor usado por Fabrica e Interface. |
| Terreno | Encapsula TipoTerreno e quantidade; tipo, quantidade, deposito, simbolo, descricao, tipoDoMapa e simboloMapaValido. | Valores pertencem à Fabrica. |
| Fabrica | Dimensões, créditos e terrenos; criarAleatoria, carregar, carregarFicheiro, contem, terreno, posicoesNaArea e consultas de estado. | Compõe vector<Terreno>; usa Posicao, Settings e gerador aleatório. |
| Interface | mostrarFabrica, listarTerreno, mostrarMenu. | Consulta Fabrica por referência constante; preenche Ecra. |
| Aplicacao | executar e processarLinha coordenam a demonstração. | Possui Fabrica e Interface; recebe fluxos de entrada e saída. |
| Settings | Valores configuráveis fornecidos pelos docentes. | Usada pelo ecrã e pela fábrica; futuramente pelo restante domínio. |

```text
main -> Aplicacao
          possui Fabrica -> possui Terreno (linhas*colunas após criação)
          possui Interface -> usa Ecra para desenhar Fabrica
Fabrica e Interface usam Posicao
Ecra e Fabrica consultam Settings
```

## Opções tomadas

- Entradas textuais apenas para demonstrar a Meta 1. A hierarquia de comandos fica planeada.
- Terrenos por valor num vector linear, índice linha*colunas+coluna. A proibição
  de coleções aplica-se a Ecra e ao futuro Silo, não ao terreno da fábrica.
- A criação publica dimensões e terreno só após validação completa. Depois
  não existe operação pública para redimensionar ou substituir a fábrica.
- A geração baralha os índices e ocupa os primeiros, sem sobreposição e sem
  tentativas repetidas à procura de uma posição livre.
- Contagens e intervalo inclusivo dos depósitos vêm de Settings. Uma área
  aleatória insuficiente é rejeitada. Esta decisão resolve uma omissão do
  enunciado sem eliminar terrenos para caber. Mapas pequenos são permitidos.
- Mapas estritos: dimensões, número e comprimento exatos das linhas, cinco
  símbolos permitidos e nenhuma linha extra. LF e CRLF aceites; newline final
  opcional. O ponto representa solo apenas no ficheiro.
- Raio não negativo; zero consulta o centro. O quadrado é intersectado com a
  fábrica. Raios grandes são limitados antes da soma, evitando overflow.
- Ecra possui um array char bidimensional, sem coleções. Escrita com recorte
  horizontal; newline muda de linha e repõe coluna. limpar repõe cursor;
  moldura preserva-o. mostra envia todas as linhas numa única escrita através
  de um array local. Só mostra produz saída.
- A apresentação ocupa apenas o espaço necessário: colunas + régua/moldura,
  duas colunas de separação e painel de largura 34. A fábrica 26x26 ocupa 29x66,
  dentro do limite 40x80. São escolhas de disposição, não valores do simulador.
- Erros de entrada mantêm o ciclo ativo. Erros fatais são tratados em main,
  com mensagem e código não zero. Objetos e ficheiros são libertados ao sair
  do âmbito (RAII). Não existem ponteiros proprietários nesta fase.
- Nomes de ficheiros não são convertidos para minúsculas. Aspas permitem espaços.
  Conversões numéricas verificam overflow e consumo integral do parâmetro.

## Planeadas para as etapas seguintes (não implementadas)

### Comandos

Comando será base abstrata com destrutor virtual e métodos polimórficos validar,
executa e ajuda. Cada classe concreta guarda e valida os seus parâmetros, verifica
as condições de execução e gera a sua ajuda. Analisador identifica a primeira
palavra e constrói a classe adequada, sem concentrar as regras de todos os
comandos. Aplicacao usa o mesmo processamento para teclado e ficheiros.

| Classes concretas planeadas | Objetivo de executa |
| --- | --- |
| ComandoFabrica, ComandoCarrega | Reutilizar criação aleatória e leitura de mapa. |
| ComandoLposicao, ComandoFim | Reutilizar consulta, incluindo máquinas no futuro; terminar. |
| ComandoCompra, ComandoVende, ComandoRoda | Comprar, vender e orientar máquinas. |
| ComandoAvanca, ComandoEstado | Avançar instantes e listar o estado completo. |
| ComandoMelhora | Pedir a melhoria à máquina e cobrar o custo. |
| ComandoContrata, ComandoAtribui, ComandoDespede | Gerir engenheiros e associações. |
| ComandoGrava, ComandoRecupera | Guardar e recuperar cópias independentes. |
| ComandoExecuta, ComandoAjuda | Ler linhas de ficheiro e mostrar ajuda geral/específica. |

### Máquinas e itens

Maquina será base abstrata com posição, direção e itens possuídos. Métodos:
aceita, recebe, atua, melhora, simbolo, descricao, clonar e destrutor virtual.
Fabrica possuirá as máquinas e impedirá ocupação repetida ou colocação em crateras.
A direção identifica uma vizinha ortogonal.

| Subclasse de Maquina | Responsabilidade |
| --- | --- |
| Perfuradora | Extrair do depósito, gerir período/capacidade/perda; rejeitar entradas. |
| Transportador | Guardar um item e tentar entregá-lo; símbolo do item ou seta. |
| Refinaria | Aceitar matéria-prima, contar duração e pedir-lhe o produto transformado. |
| Oficina | Comparar ingredientes com Receita, produzir kits e gerir melhoria. |
| Silo | Lista encadeada própria, sem coleções standard; FIFO e perda. |
| Lancador | Recarga, lançamento, perda e créditos dos envios com sucesso. |

Item será base com nome, simbolo, valor e clonar. MateriaPrima acrescenta
transformar: MinerioFerro, SilicioBruto e Gelo produzem PlacaFerro, SilicioPuro e
Agua, respetivamente. Estes produtos e KitHabitat são itens; o kit resulta da
Oficina. Valores e receitas usam Settings. Receita descreve ingredientes e
quantidades; aceitaIngrediente e completa verificam a receita. Silo possui nós
e itens, alocando apenas os nós necessários e libertando-os na remoção/destruição.

### Engenheiros, tempo e cópias

Engenheiro representa ID, nome e associação opcional a uma máquina. atribuir e
libertar alteram essa associação não proprietária. Fabrica possui engenheiros,
gera IDs desde 1, cobra contratação/salários e liberta associações ao vender
máquinas. Durações nunca inferiores ao mínimo de Settings; todos abandonam a
fábrica se os créditos forem <= 0.

Fabrica terá avancar: planeamento a partir do início do instante e aplicação
controlada de transferências, para cada item avançar no máximo uma posição por
instante e só sair no instante seguinte à produção. Conflitos de entradas exigem
uma ordem determinística documentada. ResumoInstante reúne eventos para Interface.

EstadoGuardado possui cópia profunda, usando clonar nos objetos polimórficos.
GestorCopias associa nomes a estados e substitui cópias anteriores. gravar e
recuperar preservam terreno, máquinas, itens, créditos, instante e engenheiros;
as associações não são copiadas e os engenheiros ficam livres. Recuperar não
elimina a cópia.

## Referências

POO - Enunciado 2627.pdf, pp. 1-3 (ecrã e terreno), 5-8 (interação, comandos,
mapas, Settings e restrições), 8-9 (Meta 1). Settings.h fornecido. O exemplo de
2025/2026 foi consultado; as regras do jardim e o analisador centralizado não
foram reutilizados.

## Integração de 6 de novembro

A demonstração aceita apenas fabrica, carrega, lposicao e fim. A proposta da Yasmine motivou estes nomes e a leitura
numérica com istringstream. O domínio e a apresentação continuam separados.
Cada inteiro deve ocupar um token completo e caber num int. A leitura de
caminhos usa streams e delimitadores, sem alterar barras invertidas.
Formato de coordenadas, limites da fábrica e raio são validados em Aplicacao;
as classes de domínio mantêm exceções para proteger os seus invariantes.
O projeto usa C++20. A geração de terreno mantém <random> e shuffle: a
confirmação destas ferramentas com o professor continua pendente.
