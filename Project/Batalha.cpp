#include "Batalha.h"
#include <iostream>
#include <cstdlib> // Para rand()
#include <ctime>   // Para time()
#include <limits>

using namespace std;

Batalha::Batalha(Jogador& jog, Pokemon& inimigo)
    : jogador(jog),
    pokemonDoJogador(jog.getPokemonAtivo()),
    pokemonInimigo(inimigo),
    batalhaTerminou(false),
    jogadorFugiu(false)
{}

//loop principal da batalha.
bool Batalha::iniciar() {

    while (!batalhaTerminou) {
        system("cls");
        exibirStatus();
        turnoDoJogador(); //pede a ação do jogador
        verificarFimDeBatalha();

        if (!batalhaTerminou) {
            cout << "\n(Fim da rodada). Pressione Enter para continuar..." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpa qualquer 'Enter' que sobrou da escolha do jogador
            cin.get(); //cin.get() é forçado a esperar por um novo Enter.
        }
    }

    if (jogadorFugiu) {
        return false; // Se o jogador fugiu, o resultado é "não vitória"
    }

    //verificar quem venceu.
    return pokemonDoJogador.estaVivo(); // Se o pokemon do jogador está vivo, ele venceu.
}

void Batalha::exibirStatus() {
    cout << "================== BATALHA ==================" << endl;
    cout << pokemonDoJogador.getNome() << " (Seu)" << endl;
    cout << "- Energia: " << pokemonDoJogador.getEnergiaAtual() << "/" << pokemonDoJogador.getEnergiaMaxima()
        << "\nHabilidade: " << pokemonDoJogador.getHabilidade()
        << "\nSorte: " << pokemonDoJogador.getSorte()
        << "\nTipo: " << pokemonDoJogador.getTipo() << endl;

    cout << "----------------------------------------------" << endl;

    cout << pokemonInimigo.getNome() << " (Inimigo)" << endl;
    cout << "- Energia: " << pokemonInimigo.getEnergiaAtual() << "/" << pokemonInimigo.getEnergiaMaxima()
        << "\nHabilidade: " << pokemonInimigo.getHabilidade()
        << "\nSorte: " << pokemonInimigo.getSorte()
        << "\nTipo: " << pokemonInimigo.getTipo() << endl;
    cout << "===========================================" << endl << endl;
}

void Batalha::turnoDoJogador() {
    cout << "Sua vez! O que fazer?" << endl;
    cout << "1. Atacar" << endl;
    cout << "2. Fugir" << endl;
    cout << "Escolha: ";

    char escolha;
    cin >> escolha;

    if (escolha == '1') {
        resolverRodadaCombate();
    }
    else if (escolha == '2') {
        if (pokemonInimigo.podeFugir()) { //caso pode fugir
            cout << "\nVoce fugiu da batalha!" << endl;
            batalhaTerminou = true;
            jogadorFugiu = true;
        }
        else {
            cout << "-----------------------------" << endl;
            cout << "\nVoce nao consegue fugir desse pokemon!" << endl;
        }
    }
    else {
        cout << "\nOpcao invalida." << endl;
    }
}

void Batalha::resolverRodadaCombate() {
    cout << "\n--- Rodada de Combate ---" << endl;

    // Rola os dados (1 a 10)
    int rolagemJogador = (rand() % 10) + 1;
    int rolagemInimigo = (rand() % 10) + 1;

    // Calcula a Força de Ataque (FA)
    int forcaAtaqueJogador = rolagemJogador + pokemonDoJogador.getHabilidade();
    int forcaAtaqueInimigo = rolagemInimigo + pokemonInimigo.getHabilidade();

    cout << "Voce rolou " << rolagemJogador << " + " << pokemonDoJogador.getHabilidade() << " -> FA = " << forcaAtaqueJogador << endl;
    cout << "Inimigo rolou " << rolagemInimigo << " + " << pokemonInimigo.getHabilidade() << " -> FA = " << forcaAtaqueInimigo << endl;

    // Compara a Força de Ataque e aplica o dano
    if (forcaAtaqueJogador > forcaAtaqueInimigo) {
        cout << "Voce venceu a rodada!" << endl;
        Pokemon& vencedor = pokemonDoJogador;
        Pokemon& perdedor = pokemonInimigo;
        int dano = 2;

        // Verifica vantagem de tipo
        if (getBonusPorVantagemDeTipo(pokemonDoJogador, pokemonInimigo) == 1) {
            cout << "E super efetivo! ";
            dano += 1;
        }
        // Sorte para um golpe crítico
        if (vencedor.getSorte() > 0) {
            if ((rand() % 100) < pokemonDoJogador.getSorte() * 5) { // Sorte * 5% de chance
                cout << "Golpe de Sorte! ";
                dano += 1;
                vencedor.gastarSorte();
            }
        }
        cout << "O inimigo perde " << dano << " de energia." << endl;
        perdedor.receberDano(dano);
    }
    else if (forcaAtaqueInimigo > forcaAtaqueJogador) {
        cout << "Voce perdeu a rodada." << endl;
        Pokemon& vencedor = pokemonInimigo;
        Pokemon& perdedor = pokemonDoJogador;
        int dano = 2;

        // Verifica vantagem de tipo do inimigo
        if (getBonusPorVantagemDeTipo(pokemonInimigo, pokemonDoJogador) == 1) {
            cout << "E super efetivo! ";
            dano += 1;
        }
        // Testa a Sorte do inimigo
        if (vencedor.getSorte() > 0) {
            if ((rand() % 100) < pokemonInimigo.getSorte() * 5) {
                cout << "Golpe de Sorte! ";
                dano += 1;
                vencedor.gastarSorte(); // Gasta a sorte do inimigo
            }
        }
        cout << "Seu Pokemon perde " << dano << " de energia." << endl;
        perdedor.receberDano(dano);

    }
    else {
        cout << "Empate! Ninguem se feriu." << endl;
    }
}

void Batalha::verificarFimDeBatalha() {
    if (!pokemonDoJogador.estaVivo() || !pokemonInimigo.estaVivo()) {
        batalhaTerminou = true;
    }
}

int Batalha::getBonusPorVantagemDeTipo(const Pokemon& atacante, const Pokemon& defensor) {
    char tipoAtacante = atacante.getTipo();
    char tipoDefensor = defensor.getTipo();

    if ((tipoAtacante == 'A' && tipoDefensor == 'F') || // Agua > Fogo
        (tipoAtacante == 'F' && tipoDefensor == 'P') || // Fogo > Planta
        (tipoAtacante == 'P' && tipoDefensor == 'A'))   // Planta > Agua
    {
        return 1; // Vantagem
    }
    if ((tipoAtacante == 'F' && tipoDefensor == 'A') || // Fogo < Agua
        (tipoAtacante == 'P' && tipoDefensor == 'F') || // Planta < Fogo
        (tipoAtacante == 'A' && tipoDefensor == 'P'))   // Agua < Planta
    {
        return -1; // Desvantagem
    }

    return 0; // Neutro
}