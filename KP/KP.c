#include <stdio.h>
#include <locale.h>
#include "calculations.h"

int main() {
	setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");
	char name[256] = "data.txt";
	return run_menu(name);
}