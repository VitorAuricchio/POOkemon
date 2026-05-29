#pragma once
#include <string>
#include <vector>
#include <set>
#include "Pokemon.h"
using namespace std;

class Jogador {
private:
	//string pokemonInicial;
	vector<Pokemon>pokemons;

	//atributos irão servir de base para todos seus pokemon's
	int habilidade;
	int energia;
	int sorte;
	//inventario
	bool atributosDistribuidos; //para garantir que aconteça somente 1x
	int provisoes;
	int revives;
	int pokebolas;
	int insignias;

public:
	Jogador();
	void escolherPokemon(int opcao);
	void distribuirAtributos();
	void distribuirAtributosAleatoriamente();
	bool jaDistribuiuAtributos();
	void mostrarInventario();

	//void salvarJogo(const string& nomeArquivo);
	//void carregarJogo(const string& nomeArquivo);

	//Get
	//string getPokemonInicial();
	int getHabilidade();
	int getEnergia();
	int getSorte();
	int getProvisoes() const;
	int getPokebolas() const;
	int getInsignias() const;

	Pokemon& getPokemonAtivo(); //referência
	bool temPokemons() const;

	//gerenciamento de itens
	void gastarPokebola();
	void adicionarInsignia(int qntdInsig);
	void adicionarPokebolas(int qntdPoke);
	void adicionarProvisoes(int qntdCura);
	void usarProvisao();
	int getRevives() const;
	void adicionarRevives(int quantidade);
	void usarRevive();
	bool temPokemonVivo() const; //verificação

	//set
	void setHabilidade(int valor);
	void setEnergia(int valor);
	void setSorte(int valor);
	void setProvisoes(int valor);
	void setRevives(int valor);
	void setInsignias(int valor);

	void adicionarPokemon(const string& nome, char tipo);
	void limparPokemons(); // Para limpar o time antes de carregar um novo
};