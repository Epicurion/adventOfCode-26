#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool isTrue(char *ligne, int size, int price) {
	if (size == price) return true;
	for(int i = 0; i < price; i++) {
		char value = '?';
		for(int j = i; j < size; j += price) {
			if (ligne[j] == '?') continue;
			if (value == '?') {
				value = ligne[j];
			} else {
				if (ligne[j] != value) return false;
			}
		}
	}
	return true;
}

int printer(char *ligne) {
	int size = 0;
	while(ligne[size] != '\0' && ligne[size] != '\n') size++;
	for(int price = 1; price <= size; price++) {
		if (isTrue(ligne, size, price)) return price;
	}
}

int main() {
	FILE *f = fopen("04-list.txt", "r");
	if (f == NULL) {
		perror("fopen");
		return 1;
	}

	char ligne[15];
	int result = 0;
	while(fgets(ligne, sizeof ligne, f) != NULL) {
		result += printer(ligne);
	}
	printf("%d\n", result);
}
