#include "Menu.h"
#include <cstdlib> //para srand()
#include <ctime> //para time()

int main() {

	// embaralha o gerador de números aleatórios
	srand(time(NULL));

	Menu menu;

	menu.mostrar();
}