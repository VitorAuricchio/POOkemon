#include <iostream>
#include <fstream>
#include <sstream> //concatenar linhar do arquivo
#include "Cena.h"

Cena::Cena(const string& nome) {
	nomeArquivo = nome;
}

void Cena::carregarCena() {
	ifstream arquivo(nomeArquivo);
	if (!arquivo) {
		cout << "Erro ao abrir o arquivo da cena " << nomeArquivo << endl;
		return;
	}

	string linha;
	stringstream buffer;
	while (getline(arquivo, linha)) {
		buffer << linha << '\n'; //concatena cada linha
	}

	conteudo = buffer.str();
	arquivo.close();
}

void Cena::exibirCena() const {
	system("cls");
	cout << conteudo;
}

string Cena::getNomeArquivo() const {
	return nomeArquivo;
}
string Cena::getConteudo() const {
	return conteudo;
}