#ifndef OBI_H
#define OBI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define FILE_NAME "obi.txt"

typedef struct Product {
	int id;
	char name[MAX_NAME];
	float price;
	struct Product* next;
} Product;

typedef struct {
	Product* head;
	int count;
} ProductList;

ProductList* create_list();
void free_list(ProductList* list);
void add_product(ProductList* list, int id, const char* name, float price);
void print_products(ProductList* list);
void delete_product(ProductList* list, int id);
void edit_product(ProductList* list, int id);
Product* find_product(ProductList* list, int id);
void save_to_file(ProductList* list);
void load_from_file(ProductList* list);

#endif
