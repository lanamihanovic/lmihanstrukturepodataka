#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct directory {
	char name[50];
	struct directory* parent;
	struct directory* children;
	struct directory* next;
	int subdirectory_count;
} directory;

directory* newdirectory(char name[50], directory* parent) {
	directory* newdir = malloc(sizeof(directory));
	if (newdir == NULL) {
		return 0;
	}

	strcpy(newdir->name, name);
	newdir->parent = parent;
	newdir->children = NULL;
	newdir->next = NULL;

	return newdir;


}

int main() {
	directory* root = newdirectory("ROOT", NULL);
	directory* curr = root;
	directory* p, * new; 

	int choice;
	char name[50];

	do {
		printf("trenutni direktorij: %s\n", curr->name);
		printf("1-md\n");//stvori
		printf("2-cd dir\n");//udi u dir
		printf("3-cd..\n");//izadi iz dir
		printf("4-dir\n");//provjera u kojem si dir-u
		printf("5-izlaz\n");
		scanf("%d", &choice);

		switch (choice) {
		case 1:
			printf("unesi ime novog dir:");
			scanf("%s", name);
			new = newdirectory(name, curr);
			new->next = curr->children;
			curr->children = new;
			break;

		case 2:
			printf("unesi ime dir: ");
			scanf("%49s", name);
			p = curr->children;
			while (p != NULL && strcmp(p->name, name) != 0) {
				p = p->next;
			}

			if (p != NULL) {
				curr = p;
			}
			else printf("direktorij ne postoji\n");
			
			break;

		case 3:
			if (curr->parent != NULL) {
				curr = curr->parent;
			}
			else printf("vec si u root direktoriju\n");
			break;

		case 4:
			p = curr->children;
			if (p == NULL) printf("dir je prazan\n");
			while (p != NULL) {
				printf("%s\n", p->name);
				p = p->next;
			}
			break;
		case 5:
			printf("izlaz iz programa\n");
			break;

		default:

			printf("neispravan unos\n");
			break;

		}
	} while (choice != 5);

	return 0;
}