# POO 2026/2027 — Meta 1

Estado: início da implementação. `Ecra` implementado; criação da fábrica,
leitura de mapas, consultas de terreno e relatório ainda por implementar.
O executável atual demonstra apenas o ecrã; não constitui a entrega da Meta 1.

Abrir o CMakeLists.txt da raiz no CLion, com C++17 e toolchain MinGW.
Compilar e executar o alvo `poo_2627`. O alvo `teste_ecra` verifica o utilitário.
Também é possível usar CMake e CTest:

```text
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Ecra usa coordenadas internas desde zero, dimensões limitadas a 1..máximo
de Settings, recorte horizontal e mudança de linha explícita com `\n`.
As escritas posicionadas atualizam o cursor; moldura preserva-o; limpar repõe-o.
Apenas mostra envia o conteúdo para o fluxo de saída fornecido.
O buffer é um array bidimensional, sem coleções standard.

Settings.h é o ficheiro original fornecido. O código do ano passado serve
apenas de referência e não faz parte dos alvos deste projeto.
Não incluir essa pasta nem executáveis/builds no ZIP de entrega.

Plano: https://app.notion.com/p/40d048971f7d8199a4f7f97d2b908c8a
