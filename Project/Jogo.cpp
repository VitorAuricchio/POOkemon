#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <cstdlib> //rand()
#include "Jogo.h"
#include "Jogador.h"
#include "Cena.h"
#include "Pokemon.h"
#include "Batalha.h"

void Jogo::iniciarNovoJogo() {
	//SETUP inicial (roda 1x)
	introducao();
	pokemonInicial();

	system("cls");
	cout << "Atributos distribuidos! Seu status inicial e o seguinte:" << endl;
	inventario();

	cout << "\nSua jornada esta prestes a comecar. Pressione Enter para continuar.";

	//Correção
	cin.ignore(numeric_limits<streamsize>::max(), '\n'); //limpa tudo menos Enter
	cin.get(); //pega um caractere (o Enter que sobrou)

	//LOOP PRINCIPAL
	cenaAtualNomeArquivo = "1.txt";
	//jogoRodando = true;
}

void Jogo::loopPrincipal(){

	jogoRodando = true;
	while (jogoRodando) {
		processarCena();
	}
	cout << "\nFim de jogo. Obrigado por jogar!" << endl;
}

//PROCESSAR CENA
//gerencia o jogo inteiro
void Jogo::processarCena() {
	//auto-save
	cenasVisitadas.insert(cenaAtualNomeArquivo); //adiciona a cena atual à lista de visitadas
	salvarJogo(); //salva o estado atual do jogo no arquivo "save.txt"

	Cena cena(cenaAtualNomeArquivo);
	cena.carregarCena();
	string conteudoLido = cena.getConteudo();

	if (conteudoLido.empty()) {
		cout << "Erro: Não foi possível carregar a cena." << endl;
		jogoRodando = false;
		return;
	}

	stringstream sscena_itens(conteudoLido);
	string linha_item;
	stringstream conteudoSemItens;

	if (conteudoLido.rfind("[BATALHA]", 0) == 0) {
		iniciarBatalha(conteudoLido);
	}
	//verifica se jogador tem pokebola
	else if (conteudoLido.rfind("[CAPTURA]", 0) == 0 && jogador.getPokebolas() <= 0) {
		system("cls");
		cout << "Voce precisa de pelo menos uma pokebola para tentar a captura. O POOkemon fugiu e voce deve seguir sua jornada." << endl;

		string cenaFalha = ""; //vazio
		stringstream sscena(conteudoLido);
		string linha;
		while (getline(sscena, linha)) {
			if (linha.rfind(';') != string::npos) {
				size_t pos = linha.find(';');
				cenaFalha = linha.substr(pos + 1) + ".txt"; //arquivo da proxima cena
				break; //achou linha
			}
		}
		//encontrou cena de falha, vira próxima cena
		if (!cenaFalha.empty()) {
			cenaAtualNomeArquivo = cenaFalha;
		}
		//se não o jogo termina para não ficar em loop
		else {
			jogoRodando = false;
		}

		cout << "\nPressione Enter para continuar..." << endl;
		cin.get();

		return;
	}
	else if (conteudoLido.rfind("[CAPTURA]", 0) == 0) {
		iniciarCaptura(conteudoLido);
	}
	else {

		//ler texto, opções e ITENS do arquivo txt
		stringstream sscena(conteudoLido); //cria fluxo de dados
		string linha; //ler uma linha por vez
		vector<string> linhasTexto, linhasOpcoes; //vector para guardar
		vector<string> opcoesValidas;

		while (getline(sscena, linha)) { //função getline puxa para próxima linha
			if (!linha.empty()) { //garante que não vamos processar linhas em branco
				//verifica tag #
				if (linha.rfind("#", 0) == 0) { //linha começa com #?
					linhasOpcoes.push_back(linha);
					size_t doisPontos = linha.find(":");
					if (doisPontos != string::npos) {
						//substr recorta o que está entre ( ) -> resulatdo vira somente o número
						opcoesValidas.push_back(linha.substr(1, doisPontos - 1));
					} //push_back adiciona o valor ao final de uma lista (vector)
				}
				//verifica tag [ITEM]
				else if (linha.rfind("[ITEM]", 0) == 0) {

					size_t pos_dois_pontos = linha.find(':'); //procura : (separa item da sua quantidade)
					if (pos_dois_pontos != string::npos) {
						//começa a recortar a partir da 6 posição ([ITEM]
						//Depois recorta a palavra REVIVE
						string nomeItem = linha.substr(6, pos_dois_pontos - 6);
						//as duas linhas abaixo retiram qualquer espaço em branco que existe antes e após o nome
						nomeItem.erase(0, nomeItem.find_first_not_of(" \t"));
						nomeItem.erase(nomeItem.find_last_not_of(" \t") + 1);
						//recorta o valor do item, que vem após os :
						//REVIVE: 1 -> resulta na string "1"
						string valor_str = linha.substr(pos_dois_pontos + 1);
						valor_str.erase(0, valor_str.find_first_not_of(" \t")); //procura primeiro caractere que não é um espaço
						valor_str.erase(valor_str.find_last_not_of(" \t\r\n") + 1); //procura último caractere que não é um espaço
						//assim " 1 " se torna "1"

						//caso nome coincidir com alguma TAG existente e configurada, transforma para int
						if (nomeItem == "REVIVE") jogador.adicionarRevives(stoi(valor_str));
						else if (nomeItem == "POKEBOLA") jogador.adicionarPokebolas(stoi(valor_str));
						else if (nomeItem == "INSIGNIA") jogador.adicionarInsignia(stoi(valor_str));
					}
				}
				//então é texto normal
				else {
					linhasTexto.push_back(linha);
				}
			}
		}

		//exibe a cena
		system("cls");
		for (const auto& texto : linhasTexto) cout << texto << endl;
		cout << endl;

		// Se não houver opções, o caminho do jogo termina
		if (linhasOpcoes.empty()) {
			cout << "Voce chegou ao fim de um caminho." << endl;
			jogoRodando = false;
			return;
		}

		// Mostra as opções e espera a entrada do jogador
		//Inventário
		for (const auto& opcao : linhasOpcoes) cout << opcao << endl;

		while (true) {
			string escolha;
			cout << "\n(Digite o numero da opcao, 'E' para o inventario, 'P' para provisao ou 'R' para Reviver)\nSua escolha: ";
			cin >> escolha;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			if (escolha == "E" || escolha == "e") {
				inventario();
				cout << "\nPressione 'Enter' para voltar ao jogo...";
				//cin.ignore();
				cin.get();
				processarCena(); //mostra opcoes novamente
				return;
			}

			else if (escolha == "P" || escolha == "p") {
				jogador.usarProvisao();
				cout << "\nPressione 'Enter' para voltar...";
				//cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cin.get();
				processarCena(); // Volta para cena
				return;
			}
			else if (escolha == "R" || escolha == "r") {
				system("cls");
				jogador.usarRevive();
				cout << "\nPressione  'Enter' para voltar...";
				//cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cin.get();
				processarCena(); // Volta para cena
				return;
			}

			auto it = std::find(opcoesValidas.begin(), opcoesValidas.end(), escolha);
			if (it != opcoesValidas.end()) {
				//escolha valida
				//"espia" proxima cena porem nao carrega
				//senao buga quando o pokemon esta desmaiado
				string proximaCenaNome = escolha + ".txt";

				Cena cenaTeste(proximaCenaNome);
				cenaTeste.carregarCena();
				string conteudoTeste = cenaTeste.getConteudo();

				//[batalha] e jogador nao pode lutar
				if (conteudoTeste.rfind("[BATALHA]", 0) == 0 && !jogador.temPokemonVivo()) {
					// Se for, SOMENTE AVISA
					system("cls");
					cout << "Seu POOkemon esta desmaiado e nao pode batalhar!" << endl;
					if (jogador.getRevives() > 0) {
						cout << "Use um item 'Revive' para recupera-lo." << endl;
					}
					else {
						cout << "Voce nao tem itens 'Revive' para recuperar seu POOkemon." << endl;
						cout << "\nPressione Enter para voltar as opcoes..." << endl;
						cin.get();
					}
				}
				else if (conteudoTeste.rfind("[CAPTURA]", 0) == 0 && jogador.getPokebolas() <= 0) {
					cout << "---------------------------------------------------" << endl;
					cout << "\nVoce precisa de pelo menos uma Pokebola para tentar a captura.\n";
					cout << "\nPressione Enter para voltar as opcoes...\n";
					cout << "\n---------------------------------------------------" << endl;
					cin.get();
				}
				else { //tudo ok
					// Avança para cena solicitada
					cenaAtualNomeArquivo = proximaCenaNome;
					break;
				}
				}
				else {
					cout << "Opcao invalida." << endl;
				}
			}
		}
	}
void Jogo::introducao() {
	system("cls");
	cout << "=======================================\n";
	cout << "      Bem-vindo ao mundo POOkemon!     \n";
	cout << "=======================================\n\n";
	cout << "Voce esta prestes a iniciar uma nova jornada nesse universo!\n";
}
void Jogo::pokemonInicial() {
	cout << "Para iniciar, escolha seu POOkemon inicial:\n";
	cout << "1- Charmander (Fogo)\n";
	cout << "2- Squirtle (Agua)\n";
	cout << "3- Bulbassauro (Planta)\n";
	cout << "Escolha seu POOkemon inicial: ";

	int inicial;
	cin >> inicial;

	jogador.escolherPokemon(inicial);

	//ESCOLHER MODO
	system("cls");
	cout << "=======================================\n";
	cout << "    Como deseja definir seus atributos?    \n";
	cout << "=======================================\n";
	cout << "1. Manual\n";
	cout << "2. Aleatorio\n";
	cout << "=======================================\n";
	cout << "Escolha uma opcao: ";

	int modo;
	cin >> modo;

	if (modo == 2) {
		jogador.distribuirAtributosAleatoriamente();
	}
	else {
		//normal
		jogador.distribuirAtributos();
	}
}
void Jogo::inventario(){
	system("cls");
	jogador.mostrarInventario();
}

Pokemon Jogo::inimigoCena(const string& conteudoCena) {
	stringstream sscena(conteudoCena);
	string linha;

	//inicializar atributos para depois definir conforme cada pokemon inimigo
	string nome = "Pokemon desconhecido";
	char tipo = ' ';
	int habilidade = 1, sorte = 1, energia = 1;
	bool permiteFuga = true;

	while (getline(sscena, linha)) { //lê o .txt uma linha de cada vez
		if (linha.rfind("N: ", 0) == 0) { //procura o 'N' na linha 
			nome = linha.substr(3); //remove os três primeiros caracteres da linha (exemplo: N: 10 - >10, pois remove 'N', ':' e ' ')
		}
		else if (linha.rfind("F: ", 0) == 0) {
			tipo = linha[3];
		}
		else if (linha.rfind("H: ", 0) == 0) {
			habilidade = stoi(linha.substr(3)); // stoi = string to integer -> apesar de ser um número, aidna é texto. o stoi faz a conversão
		}
		else if (linha.rfind("S: ", 0) == 0) {
			sorte = stoi(linha.substr(3)); //stoi faz ser possível usar esse número em futuras situações do jogo
		}
		else if (linha.rfind("E: ", 0) == 0) {
			energia = stoi(linha.substr(3));
		}
		//para fugir
		else if (linha.rfind("FUGA: ", 0) == 0) {
			permiteFuga = (stoi(linha.substr(6)) == 1); // Se for 1 é true, se for 0 é false
		}
	}

	return Pokemon(nome, tipo, habilidade, sorte, energia, permiteFuga);
}

//cena de batalha é identificada
void Jogo::iniciarBatalha(const std::string& conteudoCena) {
	if (!jogador.temPokemonVivo()) { //pokemon desmaiado
		system("cls");
		cout << "Seu POOkemon esta desmaiado e nao pode batalhar!" << endl;
		if (jogador.getRevives() > 0) {
			cout << "Use um item 'Revive' para recupera-lo." << endl;
			cout << "\nPressione Enter para voltar..." << endl;
			cin.get();
			return;
		}
		else {
			cout << "Voce nao tem itens 'Revive' para recuperar seu POOkemon." << endl;
			cout << "\nSua jornada termina aqui." << endl;
			cout << "\nGAME OVER" << endl;
			cout << "\nPressione Enter para fechar o jogo..." << endl;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin.get();
			jogoRodando = false; //jogo encerra
			return;
		}
	}
	else {

		//só acontece se o pokemon esta vivo
		system("cls");
		//cria inimigo
		Pokemon inimigo = inimigoCena(conteudoCena);
		Batalha batalha(jogador, inimigo);

		bool jogadorVenceu = batalha.iniciar();

		//Procurar linha que diz qual é a cena que deve ser carreagda após a batalha
		string cenaVitoria, cenaDerrota;
		int provisoesRecompensa = 0; // Começa com 0 por segurança
		stringstream sscena(conteudoCena);
		string linha;

		while (getline(sscena, linha)) {
			//encontra a linha de provisões (P:)
			if (linha.rfind("P: ", 0) == 0) {
				provisoesRecompensa = stoi(linha.substr(3));
			}
			else if (linha.find(';') != string::npos) {
				size_t pos = linha.find(';');
				cenaVitoria = linha.substr(0, pos) + ".txt";
				cenaDerrota = linha.substr(pos + 1) + ".txt";
				break; //achou a linha
			}
		}

		system("cls");
		if (jogadorVenceu) {
			cout << "----------------------------" << endl;
			cout << "Voce venceu a batalha!" << endl;
			cout << "----------------------------" << endl;

			//Melhora os atributos do Pokémon ativo
			jogador.getPokemonAtivo().melhorarAtributos();

			//Adiciona as provisões
			if (provisoesRecompensa > 0) {
				jogador.adicionarProvisoes(provisoesRecompensa);
			}
			cenaAtualNomeArquivo = cenaVitoria;
		}
		else {
			cout << "----------------------------" << endl;
			cout << "Voce nao superou o desafio." << endl;
			cout << "----------------------------" << endl;

			//GAME OVER?
			//situação sem saída
			if (!jogador.temPokemonVivo() && jogador.getRevives() <=0 && jogador.getProvisoes() <=0){
				cout << "\nSeu POOkemon desmaiou e voce nao tem itens para recupera-lo." << endl;
				cout << "Sua jornada termina aqui." << endl;
				cout << "\nGAME OVER" << endl;

				cout << "\nPressione Enter para fechar o jogo..." << endl;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cin.get();

				jogoRodando = false;
				return;
			}
			//caso nao seja game over, apenas continua a cena
			cenaAtualNomeArquivo = cenaDerrota;
		}
		//pausa -> limpa o buffer e espera
		cout << "\nPressione Enter para continuar sua jornada..." << endl;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cin.get();
	}
}

void Jogo::salvarJogo() {
	//se vazio, não faz nad
	if (nomeArquivoSave.empty()) {
		return;
	}
	ofstream arquivo(nomeArquivoSave);
	//salva estado do jogo
	arquivo << "cenaAtual:" << cenaAtualNomeArquivo << endl;

	//salva atributos do jogador
	arquivo << "jogadorHabilidade:" << jogador.getHabilidade() << endl;
	arquivo << "jogadorEnergia:" << jogador.getEnergia() << endl;
	arquivo << "jogadorSorte:" << jogador.getSorte() << endl;
	arquivo << "jogadorProvisoes:" << jogador.getProvisoes() << endl;
	arquivo << "jogadorRevives:" << jogador.getRevives() << endl;
	arquivo << "jogadorInsignias:" << jogador.getInsignias() << endl;

	//salva atributos pokemon
	if (jogador.temPokemons()) {
		Pokemon& p = jogador.getPokemonAtivo();
		arquivo << "pokemon_begin" << endl;
		arquivo << "nome:" << p.getNome() << endl;
		arquivo << "tipo:" << p.getTipo() << endl;
		arquivo << "habilidade:" << p.getHabilidade() << endl;
		arquivo << "sorteAtual:" << p.getSorte() << endl;
		arquivo << "sorteMaxima:" << p.getSorteMaxima() << endl;
		arquivo << "energiaAtual:" << p.getEnergiaAtual() << endl;
		arquivo << "energiaMaxima:" << p.getEnergiaMaxima() << endl;
		arquivo << "pokemon_end" << endl;
	}

	//salva cenas
	arquivo << "cenasVisitadas_begin" << endl;
	for (const auto& cena : cenasVisitadas) {
		arquivo << cena << endl;
	}
	arquivo << "cenasVisitadas_end" << endl;

	arquivo.close();
}

//inverso de salvarJogo
bool Jogo::carregarJogo(const string& nomeArquivo) {
	ifstream arquivo(nomeArquivo);
	if (!arquivo.is_open()) {
		cout << "Arquivo de save nao encontrado!" << endl;
		return false; //falha
	}

	this->nomeArquivoSave = nomeArquivo;

	string linha;
	while (getline(arquivo, linha)) {
		size_t pos = linha.find(':');
		if (pos == string::npos) continue; // Pula linha mal formatada: anti-bug

		string chave = linha.substr(0, pos);
		string valor_str = linha.substr(pos + 1);
		int valor_int = 0;
		if (!valor_str.empty()) {
			// Tenta converter para int, se falhar, continua como 0
			try { valor_int = stoi(valor_str); }
			catch (...) {}
		}

		//ATUALIZA ESTADO DE JOGO
		if (chave == "cenaAtual") cenaAtualNomeArquivo = valor_str;
		else if (chave == "jogadorHabilidade") jogador.setHabilidade(valor_int);
		else if (chave == "jogadorEnergia") jogador.setEnergia(valor_int);
		else if (chave == "jogadorSorte") jogador.setSorte(valor_int);
		else if (chave == "jogadorProvisoes") jogador.setProvisoes(valor_int);
		else if (chave == "jogadorRevives") jogador.setRevives(valor_int);
		else if (chave == "jogadorInsignias") jogador.setInsignias(valor_int);

		//CARREGA POKEMON
		else if (chave == "pokemon_begin") {
			jogador.limparPokemons(); // limpa o time antes de adicionar o salvo
			string p_nome; char p_tipo = ' '; int p_hab = 0, p_sA = 0, p_sM = 0, p_eA = 0, p_eM = 0;

			while (getline(arquivo, linha) && linha != "pokemon_end") {
				pos = linha.find(':');
				if (pos == string::npos) continue;
				chave = linha.substr(0, pos);
				valor_str = linha.substr(pos + 1);
				try { valor_int = stoi(valor_str); }
				catch (...) {}

				if (chave == "nome") p_nome = valor_str;
				else if (chave == "tipo") p_tipo = valor_str[0];
				else if (chave == "habilidade") p_hab = valor_int;
				else if (chave == "sorteAtual") p_sA = valor_int;
				else if (chave == "sorteMaxima") p_sM = valor_int;
				else if (chave == "energiaAtual") p_eA = valor_int;
				else if (chave == "energiaMaxima") p_eM = valor_int;
			}
			// Adiciona o pokemon lido ao time
			jogador.adicionarPokemon(p_nome, p_tipo);
			Pokemon& p = jogador.getPokemonAtivo();
			// Ajusta os stats para os valores salvos
			p.setHabilidade(p_hab); p.setSorteAtual(p_sA); p.setSorteMaxima(p_sM);
			p.setEnergiaAtual(p_eA); p.setEnergiaMaxima(p_eM);
		}

		//CARREGA CENAS
		else if (chave == "cenasVisitadas_begin") {
			cenasVisitadas.clear();
			while (getline(arquivo, linha) && linha != "cenasVisitadas_end") {
				cenasVisitadas.insert(linha);
			}
		}
	}
	arquivo.close();
	cout << "Jogo carregado com sucesso!" << endl;
	return true; // Sucesso!
}

void Jogo::iniciarCaptura(const string& conteudoCena) {
	//lê dados da cena
	stringstream sscena(conteudoCena);
	string linha;
	string nomePokemon, cenaSucesso, cenaFalha;
	char tipoPokemon = ' ';
	int sortePokemon = 0;

	string linhaDescritiva;
	getline(sscena, linhaDescritiva); //descarta [CAPTURA]
	getline(sscena, linhaDescritiva); //pega a descrição

	while (getline(sscena, linha)) {
		if (linha.rfind("N: ", 0) == 0) nomePokemon = linha.substr(3);
		else if (linha.rfind("F: ", 0) == 0) tipoPokemon = linha[3];
		else if (linha.rfind("S: ", 0) == 0) sortePokemon = stoi(linha.substr(3));
		else if (linha.find(';') != string::npos) {
			size_t pos = linha.find(';');
			cenaSucesso = linha.substr(0, pos) + ".txt";
			cenaFalha = linha.substr(pos + 1) + ".txt";
		}
	}
	system("cls");
	//apresenatr cena
	cout << "--- TENTATIVA DE CAPTURA ---" << endl;
	cout << linhaDescritiva << endl << endl;
	cout << "Alvo: " << nomePokemon << " | Resistencia (Sorte): " << sortePokemon << endl;
	cout << "Sua Sorte de Treinador: " << jogador.getSorte() << endl;
	cout << "----------------------------" << endl;

	jogador.gastarPokebola();
	cout << "Voce usou uma Pokebola! Restam: " << jogador.getPokebolas() << endl;
	cout << "Pressione Enter para ver o resultado..." << endl;
	cin.get();

	int rolagemJogador = (rand() % 10) + jogador.getSorte();
	int rolagemPokemon = (rand() % 10) + sortePokemon;

	cout << "\nSua sorte: " << rolagemJogador << endl;
	cout << "Resistencia de " << nomePokemon << ": " << rolagemPokemon << endl;

	bool capturou = rolagemJogador > rolagemPokemon;

	if (capturou) {
		cout << "\nSUCESSO! Voce capturou " << nomePokemon << "!" << endl;
		// ADICIONA O POKEMON AO TIME COM OS ATRIBUTOS BASE DO JOGADOR
		jogador.adicionarPokemon(nomePokemon, tipoPokemon);
		cenaAtualNomeArquivo = cenaSucesso;
	}
	else {
		cout << "\nFALHA! O POOkemon escapou e voce perdeu a chance..." << endl;
		cenaAtualNomeArquivo = cenaFalha;
	}

	cout << "\nPressione Enter para continuar..." << endl;
	cin.get();
}

void Jogo::setArquivoSave(const string& nomeArquivo) {
	this->nomeArquivoSave = nomeArquivo;
}