#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
//upisivat jedan po jedan preko izbornika :)
typedef struct tree {
	int value;
	struct tree* left;
	struct tree* right;
} tree;

tree* inserttree(tree* root, int value) {
	//ako je prvi prazan onda napravi misto i dodaj podatak
	if (root == NULL) {
		 root = (tree*)malloc(sizeof(tree));
		root->value = value;
		root->left = NULL;
		root->right = NULL;
		return root;
	}
	//jeli trenutna vrijednost manja od vrijednosti trenutnog, ajde livo, ako ne aj desno 
	if(value < root->value) {

		root->left = inserttree(root->left, value);
	}
	else {
		root->right = inserttree(root->right, value);
	}

	return root;
}
//a) radi po rekurziji i pozivanju same sebe jedino se printf u svakon pozivu razlikuje 
void inorder(tree* root) {
	if (root != NULL) {
		//idi livo, ispiši trenutnu vrijednost, idi desno
		inorder(root->left);
		printf("%d ", root->value);
		inorder(root->right);
	}
}
//b) ista stvar ka inorder samo se ispise prvo trenutna vrijednost pa liva i onda desna 
void preorder(tree* root) {
	if (root != NULL) {
		//ispiši trenutnu vrijednost, idi livo, idi desno
		printf("%d ", root->value);
		preorder(root->left);
		preorder(root->right);
	}
}

//c) prvo ispise "roditelja" pa onda ostale tj "dicu"
void postorder(tree* root) {
	if (root != NULL) {
		//ode na prvo dite koje je livo, ispise, ode na desno, ispise, onda roditelja od kojeg poticu ta dva
		postorder(root->left);
		postorder(root->right);
		printf("%d ", root->value);
	}
}
//d) ide sa vrha do dna, s live na desnu stranu
int levelorder(tree* root) {
	//ima li uopce tog stabla, ako nema vrati -1
	if (root == NULL)  return -1;
	//polje od 100 pokazivaca na cvorove stabla, tu se spremi adresa cvora, da mozemmo doc do podataka na livoj i desnoj strani dj "dici"
	tree* row[100];
	//first-odakel uzimamo poziciju za ispis, last- iduca slobodna na koju spremamo cvor 
	int first=0, last = 0;
	//stavis korijen u polje
	row[last++] = root;
	//dok god ima neki cvor u polju koji jos nismo ispisali petlja se vrti
	while (first < last) {
		//uzmes cvor iz polja i ispises njegov podatak 
		tree* curr = row[first++];
		printf("%d ", curr->value);
		//spremanje njegove dice
		if (curr->left != NULL) {
			row[last++] = curr->left;
		}
		if (curr->right != NULL) {
			row[last++] = curr->right;
		}
	}
	return 0;
}

tree* min(tree* root) {
	while (root->left != NULL) 
		root = root->left;

	return root;
}
//e)
tree* deltree(tree* root, int x) {
	if (root == NULL) return NULL;
	if (x < root->value) {
		root->left = deltree(root->left, x);

	}
	else if (x > root->value) {
		root->right = deltree(root->right, x);

	}
	else {
		if (root->left == NULL) {
			tree* curr = root->right;
			free(root);
			return curr;
		}

		if (root->right == NULL) {
			tree* curr = root->left;
			free(root);
			return curr;
		}

		tree* curr = min(root->right);
		root->value = curr->value;
		root->right = deltree(root->right, curr->value);
	}

	return root; 

}

tree* find(tree* root, int x) {
	if (root == NULL || root->value == x) {
		return root;
	}
	if (x < root->value)return find(root->left, x);
	else return find(root->right, x);

}

void freem(tree* root) {
	if (root != NULL) {
		freem(root->left);
		freem(root->right);
		free(root);
	}
}
int main() {
	tree* root = NULL;
	int choice, x;

	do {
		printf("1. Unos elementa\n");
		printf("2. Inorder\n");
		printf("3. Preorder\n");
		printf("4. Postorder\n");
		printf("5. Level order\n");
		printf("6. Brisanje elementa\n");
		printf("7. Trazenje elementa\n");
		printf("8. Izlaz\n");
		printf("izaberi: \n");

		scanf_s("%d", &choice);
		switch (choice) {
		case 1:
			printf("Unesi element: ");
			scanf("%d", &x);
			root = inserttree(root, x);
			printf("Element %d nalazi se u stablu.\n", x);
			break;
		case 2:
			inorder(root);
			break;

		case 3:
			preorder(root);
			break;

		case 4:
			postorder(root);
			break;

		case 5:
			levelorder(root);
			break;

		case 6:
			printf("Unesi element za brisanje: ");
			scanf("%d", &x);
			root = deltree(root, x);
			break;

		case 7:
			printf("Unesi element za trazenje: ");
			scanf("%d", &x);

			if (find(root, x) != NULL)
				printf("Element postoji!\n");
			else
				printf("Element ne postoji!\n");

			break;

		case 8:
			printf("Izlaz iz programa.\n");
			break;

		default:
			printf("Pogresan izbor!\n");
			break;

		}

		printf("\n");

	} while (choice != 8);

	freem(root);
	return 0;
	
}