#include <iostream>
#include <cstdlib>
#include <fstream> //salvar&carregar
#include <cassert> //para metodo getPokemonAtivo
#include "Jogador.h"


Jogador::Jogador() {
	//valores base
	habilidade = 6;
	energia = 12;
	sorte = 6;
	//pokemonInicial = "Nenhum";
	//VECTOR começa vazio

	atributosDistribuidos = false;
	provisoes = 0;
	revives = 1;
	pokebolas = 1;
	insignias = 0;
}

//criar novo pokemon usando os atributos iguais do jogador (como base)
void Jogador::adicionarPokemon(const string& nome, char tipo) {
	Pokemon novoPokemon(nome, tipo, this->habilidade, this->energia, this->sorte);
	pokemons.push_back(novoPokemon);
	cout << nome << " foi adicionado a sua equipe!" << endl;
}

void Jogador::escolherPokemon(int opcao) {
	string nome;
	char tipo;

	if (opcao == 1) {
		nome = "Charmander";
		tipo = 'F';
	}
	else if (opcao == 2) {
		nome = "Squirtle";
		tipo = 'A';
	}
	else {
		nome = "Bulbassauro";
		tipo = 'P';
	}

	cout << "Voce escolheu: " << nome << "\n\n";

	adicionarPokemon(nome, tipo);
}

void Jogador::distribuirAtributos() {
	if (atributosDistribuidos) return; //impede redistribuição
	int pontos = 12;
	int extrah, extrae, extras;

	system("cls");
	cout << "=======================================\n";
	cout << "        Potencial de Treiandor        \n";
	cout << "=======================================\n";
	cout << "Os seus atributos de treinador definem a forca base de TODOS os seus POOkemons.\n";
	cout << "Pense com cuidado, esta e sua unica chance de ajusta-los!\n";
	cout << " - HABILIDADE: Aumenta a forca dos ataques.\n";
	cout << " - ENERGIA: Define os pontos de vida.\n";
	cout << " - SORTE: Aumenta a chance de dar golpes criticos.\n\n";
	cout << "Voce tem 12 pontos extras para distribuir.\n";
	cout << "=======================================\n";
	cout << "Habilidade (maximo: 12): " << habilidade << endl;
	cout << "Energia (maximo: 24): " << energia << endl;
	cout << "Sorte (maximo: 12): " << sorte << endl;
	cout << "=======================================\n";

		do {
			cout << "Quantos pontos voce deseja atribuir a habilidade? ";
			cin >> extrah;
			cout << "Quantos pontos voce deseja atribuir a energia? ";
			cin >> extrae;
			cout << "Quantos pontos voce deseja atribuir a sorte? ";
			cin >> extras;

			if (extrah + extrae + extras > 12 || habilidade + extrah > 12 || energia + extrae > 24 || sorte + extras > 12) {
				system("cls");
				cout << "Voce descumpriu alguma das regras:\n\n";
				cout << "- O total de pontos nao pode passar de 12 (voce usou " << extrah + extrae + extras << ").\n";
				cout << "- Habilidade nao pode passar de 12 (Base " << habilidade << " + " << extrah << " = " << habilidade + extrah << ").\n";
				cout << "- Energia nao pode passar de 24 (Base " << energia << " + " << extrae << " = " << energia + extrae << ").\n";
				cout << "- Sorte nao pode passar de 12 (Base " << sorte << " + " << extras << " = " << sorte + extras << ").\n\n";
				cout << "Tente novamente:\n";
			}
		} while (extrah + extrae + extras > 12 ||
			habilidade + extrah > 12||
			energia + extrae > 24 ||
			sorte + extras > 12);

		habilidade += extrah;
		energia += extrae;
		sorte += extras;

		atributosDistribuidos = true;

		if (temPokemons()) {
			getPokemonAtivo().atualizarStats(habilidade, energia, sorte);
		}
	}

void Jogador::distribuirAtributosAleatoriamente() {
	if (atributosDistribuidos) return;

	int pontosParaDistribuir = 12;

	while (pontosParaDistribuir > 0) {
		int atributoEscolhido = rand() % 3; //sorteia entre habilidade, sorte e energia

		if (atributoEscolhido == 0 && habilidade < 12) {
			habilidade++;
			pontosParaDistribuir--;
		}
		else if (atributoEscolhido == 1 && energia < 24) {
			energia++;
			pontosParaDistribuir--;
		}
		else if (atributoEscolhido == 2 && sorte < 12) {
			sorte++;
			pontosParaDistribuir--;
		}
	}
	atributosDistribuidos = true;

	if (temPokemons()) {
		getPokemonAtivo().atualizarStats(habilidade, energia, sorte);
	}
}

bool Jogador::jaDistribuiuAtributos() {
	return atributosDistribuidos;
}

void Jogador::mostrarInventario() {
	cout << "=======================================\n";
	cout << "            Inventario                  \n";
	cout << "=======================================\n";
	cout << "--- Atributos do Treinador ---\n";
	cout << "Habilidade Base: " << habilidade << endl;
	cout << "Energia Base: " << energia << endl;
	cout << "Sorte Base: " << sorte << endl;
	cout << "Provisoes: " << provisoes << endl;
	cout << "Revives: " << revives << endl;
	cout << "Pokebolas: " << pokebolas << endl;

	//Mostrar POOkemons no inventário
	cout << "\n--- Equipe POOkemon ---\n";
	if (pokemons.empty()) {
		cout << "Nenhum POOkemon na sua equipe.\n";
	}
	else {
		for (const auto& p : pokemons) {
			cout << "Nome: " << p.getNome() << " (" << p.getTipo() << ")\n";
			cout << "  - Habilidade: " << p.getHabilidade() << "\n";
			cout << "  - Energia: " << p.getEnergiaAtual() << "/" << p.getEnergiaMaxima() << "\n";
			cout << "  - Sorte: " << p.getSorte() << "\n";
		}
	}
	cout << "=======================================\n";
}
	//Get
	//string Jogador::getPokemonInicial() { return pokemonInicial; }
	int Jogador::getHabilidade() { return habilidade; }
	int Jogador::getEnergia() { return energia; }
	int Jogador::getSorte() { return sorte; }

	bool Jogador::temPokemons() const {
		return !pokemons.empty();
	}

	//para pedir qual pokemon será enviado para as batalhas
	Pokemon& Jogador::getPokemonAtivo() {
		//sempre o primeiro da lista
		//assert para jogo não deixar pegar um pokemon que nao existe
		assert(temPokemons() && "Tentou pegar um Pokemon ativo quando o jogador nao tem nenhum");
		return pokemons[0];
	}

	void Jogador::adicionarProvisoes(int qntdCura) {
		provisoes += qntdCura;
		cout << "Voce recebeu " << qntdCura << " provisoes!" << endl;
	}

	void Jogador::usarProvisao() {
		if (provisoes <= 0) {
			system("cls");
			cout << "Voce nao tem provisoes para usar." << endl;
			return;
		}
		if (!temPokemons()) {
			system("cls");
			cout << "Voce nao tem POOkemon para curar." << endl;
			return;
	}
		Pokemon& pokemonParaCurar = getPokemonAtivo();

		provisoes--;
		system("cls");
		cout << "Voce usou uma provisao. Restam: " << provisoes << endl;
		pokemonParaCurar.curar(4); //Cura 4 pontos de vida
	}

	//ITEM REVIVE
	int Jogador::getRevives() const {
		return revives;
	}
	void Jogador::adicionarRevives(int qntdRevive) {
		revives += qntdRevive;
		cout << "Voce recebeu " << qntdRevive << " Revive!" << endl;
	}
	//verificar se tem pokemon vivo no
	bool Jogador::temPokemonVivo() const {
		for (const auto& p : pokemons) {
			if (p.estaVivo()) {
				return true;
			}
		}
		return false;
	}
	void Jogador::usarRevive() {
		if (revives <= 0) {
			cout << "Voce nao tem Revives!" << endl;
			return;
		}

		//revive o 1o pokemon
		if (temPokemons() && !getPokemonAtivo().estaVivo()) {
			revives--;
			cout << "Voce usou um Revive. Restam: " << revives << endl;
			getPokemonAtivo().reviver();
		}
		else {
			cout << "Nenhum de seus POOkemons precisa ser revivido." << endl;
		}
	}

	int Jogador::getProvisoes() const{
		return provisoes;
	}

	void Jogador::setHabilidade(int valor) { habilidade = valor; }
	void Jogador::setEnergia(int valor) { energia = valor; }
	void Jogador::setSorte(int valor) { sorte = valor; }
	void Jogador::setProvisoes(int valor) { provisoes = valor; }
	void Jogador::setRevives(int valor) { revives = valor; }

	void Jogador::limparPokemons() { 
		pokemons.clear(); 
	}

	int Jogador::getPokebolas() const {
		return pokebolas;
	}

	void Jogador::adicionarPokebolas(int qntdPoke) {
		pokebolas += qntdPoke;
		cout << "Voce recebeu " << qntdPoke << " Pokebola(s)!" << endl;
	}

	void Jogador::adicionarInsignia(int qntdInsig) {
		insignias += qntdInsig;
		cout << "Voce conquistou " << qntdInsig << " Insignia(s)! Total: " << insignias << endl;
	}

	int Jogador::getInsignias() const {
		return insignias;
	}

	void Jogador::setInsignias(int valor) {
		insignias = valor;
	}

	void Jogador::gastarPokebola() {
		if (pokebolas > 0) {
			pokebolas--;
		}
	}