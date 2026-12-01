#include <stdio.h>
#include <string.h>

int main() {
	FILE *f = fopen("01-list.txt", "r");
	if (f == NULL) {
    	perror("fopen");
    	return 1;
	}
	char ligne[256];
	while(fgets(ligne, sizeof ligne, f) != NULL) {
		printf("%s", ligne);
	}

}
