#include <stdio.h>

int result(const char *liste) {
	int count = 0; 
	for(int i = 0; liste[i] != '\0' && liste[i] != '\n'; i++) {
		count++;
		printf("%d\n", count);
	}
	count *= 6;
	printf("%d\n", count - 5);
	return count - 5;	
}

int main() {
	FILE *f = fopen("02-list.txt", "r");
	if (f == NULL) {
		perror("fopen");
		return 1;
	}
	char liste[1000];
    fgets(liste, sizeof liste, f);
	fclose(f);
	
	int count = 0;
	char source = 'r';
	result(liste);

}
