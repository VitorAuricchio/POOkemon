#pragma once
#include <string>
using namespace std;

class Cena {
private:
	string nomeArquivo;
	string conteudo;

public:
	Cena(const string& nome); //construtor com o nome do arquivo
	void carregarCena(); //guarda conteúdo do arquivo
	void exibirCena() const;

	string getNomeArquivo() const;
	string getConteudo() const;

};
