# POOkemon - Um RPG de Texto em C++ (POO)  

## Sobre o Projeto

Este é o `POOkemon`, um RPG de aventura em modo texto (text-based adventure) desenvolvido inteiramente em C++ com foco total no aprendizado e na aplicação correta dos princípios da **Programação Orientada a Objetos (POO)**.

O jogo funciona como um "livro-jogo" (gamebook), onde um motor central interpreta arquivos `.txt` (as "cenas") para construir a narrativa, apresentar escolhas, iniciar batalhas e dar recompensas. O projeto foi construído para ser modular, flexível e fácil de expandir, com cada classe tendo uma responsabilidade clara e única.

## Funcionalidades Principais

* **Motor de Jogo Baseado em Cenas:** O fluxo do jogo é 100% controlado por arquivos `.txt` externos, permitindo que a história seja alterada ou expandida sem recompilar o código.
* **Interpretador de Tags:** O motor do jogo sabe ler e interpretar "tags" especiais dentro dos arquivos `.txt` para acionar eventos:
    * `[BATALHA]`: Inicia um combate.
    * `[CAPTURA]`: Inicia um evento de captura.
    * `[ITEM] NOME: QTD`: Entrega um item (Revive, Pokebola, Insígnia) ao jogador e esconde a tag da história.
    * `#numero: Texto`: Apresenta uma opção de escolha ao jogador.
* **Sistema de Combate por Turnos:** Batalhas com regras claras (Força de Ataque = `d10 + Habilidade`), dano fixo (2 PV) e lógica de vantagem de tipo (`Água > Fogo > Planta > Água`).
* **Sistema de Atributos:** O jogador e os Pokémon possuem atributos (Habilidade, Energia, Sorte) que impactam diretamente o jogo, desde o combate até a captura.
* **Mecânica de Sorte Consumível:** A Sorte é um recurso que pode ser gasto para tentar um "Golpe de Sorte" (dano crítico), adicionando uma camada tática ao combate.
* **Inventário Completo:** O jogador gerencia Provisões (cura), Revives (reviver Pokémon desmaiado), Pokébolas e Insígnias (itens-chave).
* **Sistema de Captura:** Mecânica de captura baseada em uma disputa de Sorte entre o jogador e o Pokémon alvo. Pokémon capturados herdam os atributos base do treinador.
* **Lógica de Game Over:** O jogo implementa condições de "morte" (derrota em batalha sem itens) e "bloqueio" (não poder entrar em cenas de captura/batalha sem os pré-requisitos).
* **Criação de Personagem Dupla:** O jogador pode escolher distribuir seus pontos de atributo manualmente ou deixá-los serem sorteados aleatoriamente.
* **Salvamento Automático em Múltiplos Slots:** O jogo salva o progresso automaticamente em um slot de save disponível (`save1.txt`, `save2.txt`, etc.) a cada nova cena carregada, permitindo múltiplas partidas.
* **Carregamento de Jogo:** O menu principal permite carregar um jogo salvo, restaurando o estado completo do jogador, inventário e cena atual.

## A Estrutura POO

O foco do projeto foi o aprendizado de POO. Para isso, a arquitetura foi dividida de forma que cada classe tenha uma responsabilidade única:

* **`Jogo`:** O "motor" e "gerente" do jogo. Responsável pelo loop principal, por ler e interpretar as cenas (`processarCena`), e por delegar tarefas para os especialistas (como `Batalha` ou `Captura`).
* **`Jogador`:** A "mochila". Guarda o estado do jogador, o inventário completo (itens, provisões) e a sua equipe de Pokémon (`std::vector<Pokemon>`).
* **`Pokemon`:** A classe-modelo para todos os Pookemons (aliados ou inimigos). Guarda seus próprios atributos (Habilidade, Sorte, Energia) e métodos de ação (`receberDano`, `gastarSorte`, `reviver`).
* **`Batalha`:** O "especialista" do combate. Uma classe criada temporariamente para gerenciar uma única batalha do início ao fim, aplicando as regras de combate e retornando o resultado (vitória ou derrota).
* **`Cena`:** Uma classe simples responsável por uma única tarefa: carregar o conteúdo de um arquivo `.txt` para a memória.
* **`Menu`:** Controla a interface inicial do jogo, gerenciando a seleção de "Novo Jogo" (com busca automática de slot) e "Carregar Jogo".
