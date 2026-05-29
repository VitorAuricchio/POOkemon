#include <iostream>
#include <cstdlib>
#include <fstream>
#include "Menu.h"
#include "Jogo.h"

void Menu::mostrar() {
	int opcao; //variável local

	while (true) {
		system("cls");
		cout << "=================\n";
		cout << "     POOkemon    \n";
		cout << "=================\n";
		cout << "1- Novo jogo\n";
		cout << "2- Carregar jogo\n";
		cout << "3- Creditos\n";
		cout << "4- Sair\n";
		cout << "=================\n\n";
		cout << "Escolha uma opcao: ";

		cin >> opcao;
		if (opcao == 1) {
			const int numOpcoes = 3;
			string nomeArquivoNewGame = "";
			int opcaoEscolhida = -1;

			//procura opcao vazia
			for (int i = 1; i <= numOpcoes; i++) {
				string nomeArquivoTeste = "save" + to_string(i) + ".txt";
				ifstream arquivo(nomeArquivoTeste);
				if (!arquivo) { // nao existe = vazio
					nomeArquivoNewGame = nomeArquivoTeste;
					opcaoEscolhida = i;
					break;
				}
			}
			system("cls");
			if (opcaoEscolhida == -1) {
				nomeArquivoNewGame = "save" + to_string(opcaoEscolhida) + ".txt";
			
			}

			Jogo jogo;
			jogo.setArquivoSave(nomeArquivoNewGame); //diz ao jogo onde salvar
			jogo.iniciarNovoJogo();//prepara novo jogo
			jogo.loopPrincipal();//inicia loop principal
			return;
		}
		else if (opcao == 2) {
			const int numOpcoes = 3;
			bool temAlgumSave = false;

			for (int i = 1; i <= numOpcoes; ++i) {
				string nomeArquivo = "save" + to_string(i) + ".txt";
				ifstream arquivo(nomeArquivo);
				if (arquivo.is_open()) {
					cout << i << "- Jogo Salvo" << endl;
					temAlgumSave = true;
				}
				else {
					cout << i << "- Vazio" << endl;
				}
			}

			if (!temAlgumSave) {
				cout << "Nenhum jogo salvo encontrado." << endl;
				cout << "\nPressione Enter para voltar ao menu...";
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cin.get();
			}
			else {
				cout << "Escolha uma opcao para carregar: ";
				int opcao;
				cin >> opcao;

				if (opcao >= 1 && opcao <= numOpcoes) {
					string nomeArquivo = "save" + to_string(opcao) + ".txt";
					Jogo jogo;

					// Tenta carregar o jogo do slot escolhido
					if (jogo.carregarJogo(nomeArquivo)) {
						cout << "\nPressione Enter para continuar sua jornada...";
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
						cin.get();
						jogo.loopPrincipal();
						return; // Termina o programa após o fim do jogo
					}
					else {
						// A função carregarJogo já mostra "Arquivo de save nao encontrado!"
						cout << "\nEste slot esta vazio ou corrompido." << endl;
						cout << "Pressione Enter para voltar ao menu...";
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
						cin.get();
					}
				}
			}
		}
		else if (opcao == 3) {
			exibirCreditos();
			cout << "\nPressione Enter para voltar ao menu...";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cin.get();
		}
		else if (opcao == 4) {
			cout << "Obrigado por jogar!" << endl;
			break; //encerra o programa (sai do loop)
		}
	}
}
void Menu::exibirCreditos() {
		system("cls"); //limpa tela
		cout << "=======================================\n";
		cout << "                Creditos               \n";
		cout << "=======================================\n";
		cout << "Game Design & Programacao: Vitor Auricchio\n";
		cout << "Roteiro & Narrativa: Vitor Auricchio\n\n";
		cout << "Obrigado por jogar!\n";
		cout << "=======================================\n";
	}

void exibirOpcoesSave() {
	cout << "--- Opcoes de Jogo ---\n";
	for (int i = 1; i <= 3; i++) {
		string nomeArquivo = "save" + to_string(i) + ".txt";
		ifstream arquivo(nomeArquivo);
		if (arquivo.is_open()) {
			cout << i << "- Jogo Salvo" << endl;
			arquivo.close();
		}
		else {
			cout << i << "- Vazio" << endl;
		}
	}
}