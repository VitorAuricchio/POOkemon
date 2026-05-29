#pragma once
#include "Jogador.h"
#include "Pokemon.h"
using namespace std;

class Batalha {
private:
    Jogador& jogador;
    Pokemon& pokemonDoJogador;
    Pokemon& pokemonInimigo;
    bool batalhaTerminou;
    bool jogadorFugiu;

    void exibirStatus();
    void turnoDoJogador();
    void resolverRodadaCombate();
    void verificarFimDeBatalha();
    int getBonusPorVantagemDeTipo(const Pokemon& atacante, const Pokemon& defensor);

public:
    Batalha(Jogador& jogador, Pokemon& inimigo);

    bool iniciar(); // Retorna 'true' se o jogador vencer, 'false' se perder OU fugir
};