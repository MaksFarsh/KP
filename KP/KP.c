#include <stdio.h>
#include <locale.h>
#include "menu.h"

int main() {
	setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");
	return run_menu();
}