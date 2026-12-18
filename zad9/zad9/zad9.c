#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>



typedef struct tree {
	int value;
	struct tree* left;
	struct tree* right;
} tree; 

tree* new(int x)
{
	tree * p = (tree*)malloc(sizeof(tree));
	p->value = x;
	p->left = NULL;
	p->right = NULL;
	return p;
}

//insert za dodavanje u stablo po razinama 

void insert(tree** root, int x)
{
	tree* p, * newnode;
	tree** row[1000];
	int first = 0, last = 0;
	newnode = new(x);
	if (*root == NULL)
	{
		*root = newnode;
		return;
	}

	row[last++] = root;
	while (first < last) {
		p = *row[first++];
		if (p->left == NULL)
		{
			p->left = newnode;
			return;
		}
		
		
		if (p->right == NULL)
		{
			p->right = newnode;
			return;
		}
			row[last++] = &p->left;
			row[last++] = &p->right;
	}


}

//inorder za ispis stabla
void inorder(tree* root)
{
	if (root == NULL)
		return;
	inorder(root->left);
	printf("%d ", root->value);
	inorder(root->right);
}

//preorder
void preorder(tree* root)
{
	if (root == NULL)
		return;
	printf("%d ", root->value);
	preorder(root->left);
	preorder(root->right);
}

//postorder
void postorder(tree* root)
{
	if (root == NULL)
		return;
	postorder(root->left);
	postorder(root->right);
	printf("%d ", root->value);
}
//replace- suma svih potomaka 

int replace(tree* root) {
	int old, l, r;

	if (root == NULL) return 0;

	old = root->value;
	l = replace(root->left);
	r = replace(root->right);
	root->value = l + r;

	return old + l + r;
}

//oslobadanje memorije

void freetree(tree* root) {
	if (root == NULL) return;
	freetree(root->left);
	freetree(root->right);
	free(root);
}


int main() {
	tree* tree = NULL;

	int n[] = { 2,5,7,8,11,1,4,2,3,7 };

	int num =sizeof(n) / sizeof(n[0]);

	int i;




	//izgradnja stabla
	for (i = 0; i < num; i++)
	{
		insert(&tree, n[i]);
	}

	printf("Inorder: ");
	inorder(tree);
	printf("\n");

	printf("Preorder: ");
	preorder(tree);
	printf("\n");

	printf("Postorder: ");
	postorder(tree);
	printf("\n");

	printf("replaced: %d\n", replace(tree));
	inorder(tree);

	freetree(tree);
	tree = NULL;
	printf("\n\n");
	printf("Random numbers:\n");

	//sluc brojevi umisto zadanih
	for (i = 0; i < num;i++)
	{
		n[i] = rand() % 80 + 10;


	}


	//izgradnja stabla
	for (i = 0; i < num; i++)
	{
		insert(&tree, n[i]);
	}

	printf("Inorder: ");
	inorder(tree);
	printf("\n");

	printf("Preorder: ");
	preorder(tree);
	printf("\n");

	printf("Postorder: ");
	postorder(tree);
	printf("\n");

	printf("replaced: %d\n", replace(tree));
	inorder(tree);

	freetree(tree);
	tree = NULL;
}

