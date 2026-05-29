#include "Pokemon.h"
#include <iostream>

Pokemon::Pokemon(string nome, char tipo, int habilidade, int sorte, int energia, bool permiteFuga)
	: nome(nome),
	tipo(tipo),
	habilidade(habilidade),
	sorteMaxima(sorte),
	sorteAtual(sorte), //é criado com atual = maxima
	energiaMaxima(energia),
	energiaAtual(energia), //é criado com atual = maxima
	fugaPermitida(permiteFuga)
{}

string Pokemon::getNome() const {
	return nome;
}
char Pokemon::getTipo() const {
	return tipo;
}
int Pokemon::getHabilidade() const {
	return habilidade;
}
int Pokemon::getSorte() const {
	return sorteAtual;
}
int Pokemon::getEnergiaAtual() const {
	return energiaAtual;
}
int Pokemon::getEnergiaMaxima() const {
	return energiaMaxima;
}
void Pokemon::gastarSorte(int qntdSorte) {
	sorteAtual -= qntdSorte;
	if (sorteAtual < 0) {
		sorteAtual = 0;
	}
}
void Pokemon::receberDano(int dano) {
	energiaAtual -= dano;
	if (energiaAtual < 0) {
		energiaAtual = 0;
	}
}
bool Pokemon::estaVivo() const {
	return energiaAtual > 0;
}
//sincronizar com atributos do treinador
void Pokemon::atualizarStats(int novaHabilidade, int novaEnergia, int novaSorte) {
	//guarda a porcentagem de vida atual
	double porcentagemVida = (double)energiaAtual / energiaMaxima;

	this->habilidade = novaHabilidade; //aponta para si mesmo
	this->energiaMaxima = novaEnergia; //energia base se torna a energia máxima
	this->sorteMaxima = novaSorte; //sorte base se torna a energia máxima
	this->sorteAtual = novaSorte; // também reseta a sorte atual para o novo máximo

	//vida atual para a nova vida máxima
	this->energiaAtual = (int)(energiaMaxima * porcentagemVida);
}
void Pokemon::melhorarAtributos() {
	cout << nome << " ficou mais forte com a vitoria!" << endl;

	//aumenta atributos
	habilidade += 2;
	int ganhoDeEnergia = 2;
	sorteMaxima += 1;
	sorteAtual += 1;

	energiaMaxima += ganhoDeEnergia;
}
void Pokemon::curar(int qntdCura) {
	energiaAtual += qntdCura;

	//garante que não ultrapasse a energiaMaxima
	if (energiaAtual > energiaMaxima) {
		energiaAtual = energiaMaxima;
	}
	cout << nome << " recuperou " << qntdCura << " pontos de energia!" << endl;
}

void Pokemon::reviver() {
	if (estaVivo()) {
		cout << getNome() << " nao esta desmaiado!" << endl;
		return;
	}

	//restaura 100%
	energiaAtual = energiaMaxima;
	cout << getNome() << " foi revivido e esta com energia total!" << endl;
}

int Pokemon::getSorteMaxima() const {
	return sorteMaxima;
}

void Pokemon::setHabilidade(int valor) { habilidade = valor; }
void Pokemon::setSorteAtual(int valor) { sorteAtual = valor; }
void Pokemon::setSorteMaxima(int valor) { sorteMaxima = valor; }
void Pokemon::setEnergiaAtual(int valor) { energiaAtual = valor; }
void Pokemon::setEnergiaMaxima(int valor) { energiaMaxima = valor; }

bool Pokemon::podeFugir() const {
	return fugaPermitida;
}