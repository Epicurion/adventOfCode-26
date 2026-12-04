#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool isTrue(char *barcode, int size, int price) {
	if (size == price) return true;
	for(int i = 0; i < price; i++) {
		char value = '?';
		for(int j = i; j < size; j += price) {
			if (barcode[j] == '?') continue;
			if (value == '?') {
				value = barcode[j];
			} else {
				if (barcode[j] != value) return false;
			}
		}
	}
	return true;
}

int printer(char *barcode) {
	int size = 0;
	while(barcode[size] != '\0' && barcode[size] != '\n') size++;
	for(int price = 1; price <= size; price++) {
		if (isTrue(barcode, size, price)) return price;
	}
}

int main() {
	FILE *f = fopen("04-list.txt", "r");
	if (f == NULL) {
		perror("fopen");
		return 1;
	}

	char barcode[10000000];
	int c;
	int index = 0;
	while((c = fgetc(f)) != EOF) {
		if(c != '\n') {
			barcode[index++] = c;
		}
	}
	barcode[index] = '\0';
	int result = printer(barcode);
	printf("%d\n", result);
}
