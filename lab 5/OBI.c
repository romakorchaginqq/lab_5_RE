#include "OBI.h"

ProductList* create_list() {
	ProductList* list = (ProductList*)malloc(sizeof(ProductList));
	list->head = NULL;
    	list->count = 0;
    	return list;
}

void free_list(ProductList* list) {
    	Product* current = list->head;
    	while (current != NULL) {
        	Product* next = current->next;
        	free(current);
        	current = next;
    	}
    	free(list);
}

void add_product(ProductList* list, int id, const char* name, float price) {
    	Product* new_product = (Product*)malloc(sizeof(Product));
    	new_product->id = id;
    	strncpy(new_product->name, name, MAX_NAME - 1);
    	new_product->name[MAX_NAME - 1] = '\0';
    	new_product->price = price;
    	new_product->next = list->head;
    	list->head = new_product;
    	list->count++;
}

void print_products(ProductList* list) {
    	if (list->count == 0) {
        	printf("Нет товаров\n");
        	return;
    	}

    	printf("\n=== ТОВАРЫ ОБИ ===\n");
    	printf("Всего: %d\n\n", list->count);

    	Product* current = list->head;
    	while (current != NULL) {
        	printf("ID: %d\n", current->id);
        	printf("Название: %s\n", current->name);
        	printf("Цена: %.2f руб.\n", current->price);
        	current = current->next;
    	}
}

Product* find_product(ProductList* list, int id) {
    	Product* current = list->head;
    	while (current != NULL) {
        	if (current->id == id) {
            	return current;
        	}
        	current = current->next;
    	}
    	return NULL;
}

void delete_product(ProductList* list, int id) {
    	Product* current = list->head;
    	Product* prev = NULL;

    	while (current != NULL) {
        	if (current->id == id) {
            		if (prev == NULL) {
                		list->head = current->next;
            		}
			else {
                		prev->next = current->next;
            		}
            		free(current);
            		list->count--;
            		printf("Товар удален\n");
            		return;
        	}
        	prev = current;
        	current = current->next;
    	}
    	printf("Товар не найден\n");
}

void edit_product(ProductList* list, int id) {
    	Product* product = find_product(list, id);
    	if (product == NULL) {
        	printf("Товар не найден\n");
        	return;
    	}

    	printf("Текущее название: %s\n", product->name);
    	printf("Введите новое название: ");
    	char new_name[MAX_NAME];
    	scanf(" %[^\n]", new_name);
    	strncpy(product->name, new_name, MAX_NAME - 1);

    	printf("Текущая цена: %.2f\n", product->price);
    	printf("Введите новую цену: ");
    	scanf("%f", &product->price);

    	printf("Товар изменен\n");
}

void save_to_file(ProductList* list) {
    	FILE* file = fopen(FILE_NAME, "w");
    	if (file == NULL) {
        	printf("Ошибка записи файла\n");
        	return;
    	}

    	Product* current = list->head;
    	while (current != NULL) {
        	fprintf(file, "%d|%s|%.2f\n", current->id, current->name, current->price);
        	current = current->next;
    	}

    	fclose(file);
    	printf("Сохранено %d товаров\n", list->count);
}

void load_from_file(ProductList* list) {
    	FILE* file = fopen(FILE_NAME, "r");
    	if (file == NULL) {
        	printf("Файл не найден\n");
        	return;
    	}

    	while (list->head != NULL) {
        	delete_product(list, list->head->id);
    	}

    	char line[100];
    	int loaded = 0;

    	while (fgets(line, sizeof(line), file)) {
        	int id;
        	char name[MAX_NAME];
        	float price;

        	char* token = strtok(line, "|");
        	if (token) id = atoi(token);
        	token = strtok(NULL, "|");
        	if (token) strcpy(name, token);
        	token = strtok(NULL, "|");
        	if (token) price = atof(token);
        	add_product(list, id, name, price);
        	loaded++;
    	}

    	fclose(file);
    	printf("Загружено %d товаров\n", loaded);
}
