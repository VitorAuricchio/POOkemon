#pragma once
#include "Jogador.h"
#include <string>
#include "Pokemon.h"
#include <set>

class Jogo {
public:
	//fluxo de jogo
	void iniciarNovoJogo();
	void loopPrincipal();
	bool carregarJogo(const std::string& nomeArquivo = "save.txt");
	void setArquivoSave(const string& nomeArquivo);

private:
	Jogador jogador; //para não precisar passar por parâmetro
	string cenaAtualNomeArquivo;
	void introducao();
	void pokemonInicial();
	void inventario();
	bool jogoRodando;
	string nomeArquivoSave;

	set <string> cenasVisitadas;

	void processarCena(); //interpreta arquivo da cena atual
	void iniciarBatalha(const string& conteudoCena);
	Pokemon inimigoCena(const string& conteudoCena);
	void salvarJogo();
	void iniciarCaptura(const string& conteudoCena);
};
