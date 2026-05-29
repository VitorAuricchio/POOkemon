#pragma once
#include <string>
using namespace std;

class Pokemon {
private:
	string nome;
	char tipo; // F para fogo, A para agua, P para planta
	int habilidade;
	int sorteMaxima;
	int sorteAtual;
	int energiaMaxima;
	int energiaAtual;
	bool fugaPermitida;

public:
	Pokemon(string nome, char tipo, int habilidade, int sorte, int energia, bool permiteFuga = true);

	//Get
	string getNome() const;
	char getTipo() const;
	int getHabilidade() const;
	int getSorte() const; //retorna sorte atual
	int getEnergiaAtual() const;
	int getEnergiaMaxima() const;
	int getSorteMaxima() const;

	void receberDano(int dano);
	bool estaVivo() const;
	void atualizarStats(int novaHabilidade, int novaEnergia, int novaSorte);
	void melhorarAtributos();
	void curar(int qntdCura);
	void gastarSorte(int qntdSorte = 1);
	void reviver();

	void setHabilidade(int valor);
	void setSorteAtual(int valor);
	void setSorteMaxima(int valor);
	void setEnergiaAtual(int valor);
	void setEnergiaMaxima(int valor);

	bool podeFugir() const;
};