#include <stdio.h>

int goTo(char target, char source) {
	char seq[] = "roygbv";
	int isource = 0;
	int itarget = 0;
	for(int i = 0; i < 6; i++) {
		if (seq[i] == source) isource = i;
		if (seq[i] == target) itarget = i;
	}
	int result = isource < itarget ? itarget - isource : 6 + itarget - isource;
	return result;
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
	for(int i = 0; liste[i] != '\0' && liste[i] != '\n'; i++) {
		count += goTo(liste[i], source);
		source = liste[i];
	}

	printf("%d\n", count);

}
