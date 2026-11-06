# Validação e roteiro de defesa

## Testes automáticos

Compilar com -Wall -Wextra -Wpedantic -Werror (MinGW/GCC) ou /W4 /WX (MSVC).
Executar CTest: ecra e meta1. Validado nesta entrega com GCC 13.1.0; MSVC não foi
executado.

| Requisito | Verificação |
| --- | --- |
| Ecra | Limpeza, cursor, newline, texto/caracteres, molduras normais/recortadas, dimensões mínimas/máximas e coordenadas extremas. |
| Aleatório | 40 sementes, contagens exatas, ausência de sobreposição, quantidades no intervalo, área insuficiente e exatamente suficiente. |
| Mapas | LF/CRLF, sem newline final, símbolos, dimensões, cabeçalho extra, linhas em falta/excesso, larguras erradas, overflow, ficheiro inexistente. |
| Estado | Erros não criam fábrica, nova tentativa válida funciona, segunda criação não altera o terreno. |
| Consulta | Letras, posição exterior, raio 0/1, canto, centro, negativo e INT_MAX; descrição e quantidade. |
| Apresentação | Régua, símbolos e créditos; fábrica 26x26 em ecrã 29x66. |
| Saída | Comando fim, EOF, parâmetros extra; nenhuma linha processada depois da saída. |
| Âmbito | Comandos de metas posteriores rejeitados. |

O ZIP é extraído para uma pasta nova e compilado com os mesmos testes antes da
entrega. As constantes de Settings são comparadas com a versão inicial;
alterações de comentários não alteram a configuração.

## Demonstração em aula

1. Abrir a pasta com CMakeLists.txt, compilar e executar poo_2627.
2. Introduzir `lposicao aa`: ainda não existe fábrica.
3. Introduzir `fabrica 1 1`: as 25 posições especiais não cabem.
4. Introduzir `fabrica 12 20`: identificar crateras, depósitos, régua e painel.
5. Consultar `lposicao aa 1`; escolher um depósito visível e consultar a quantidade.
6. Tentar criar novamente: o estado permanece igual.
7. Terminar com `fim`, executar novamente e carregar `carrega exemplos/mapa1.txt`.
8. Consultar `lposicao ac`: ferro. `lposicao aa 1` lista quatro posições.
9. Terminar, executar de novo e carregar `carrega exemplos/mapa_minimo.txt`.
10. Explicar o array de Ecra, publicação só após validação, geração sem
    sobreposição, recorte do raio e libertação automática dos objetos.

## Limites desta entrega

Máquinas, itens, engenheiros, tempo, melhorias, cópias e comandos polimórficos
estão apenas planeados. O menu demonstra as funcionalidades pedidas na Meta 1;
não executa ajuda nem executa. Não há dependências externas no programa.

Ambos os elementos têm de compreender o código e comparecer à defesa.
Um elemento faz a submissão e associa o colega, conforme o enunciado.

## Resultado final das verificações

- Compilação limpa com GCC 13.1.0: sem warnings; CTest 2/2 aprovado.
- Caminho Windows absoluto com espaços e barras invertidas entre aspas: aprovado.
- Cenário 10x10, consulta ge com raio 4: exatamente 72 posições, de ca a ji.
- Todas as constantes de Settings iguais às da versão inicial do projeto.
- Cópia isolada com outros Settings: limites 12x14, ecrã 30x70, 777 créditos,
  contagens 1/2/3/4 e quantidades fixas de 7 respeitados; original não alterado.

## Validação da integração

Testes em C++20 para comandos textuais e rejeição de opções numéricas, tokens incompletos,
overflow, parâmetros adicionais, coordenadas inválidas, raio negativo,
consulta ge/4 com 72 posições, recuperação após erros, caminhos Windows
com espaços, aspas por fechar, área insuficiente e EOF depois de criar.
O ecrã máximo e as 40 sementes continuam cobertos pelos testes existentes.
