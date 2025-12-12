#include "OBI.h"

int main() {
    ProductList* list = create_list();
    int choice;
    int next_id = 1;
    
    printf("=== МАГАЗИН ОБИ ===\n");
    
    load_from_file(list);
    
    do {
        printf("\nМЕНЮ:\n");
        printf("1. Показать все товары\n");
        printf("2. Добавить товар\n");
        printf("3. Удалить товар\n");
        printf("4. Изменить товар\n");
        printf("5. Сохранить в файл\n");
        printf("6. Загрузить из файла\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 0:
                printf("Выход...\n");
                break;
                
            case 1:
                print_products(list);
                break;
                
            case 2: {
                char name[MAX_NAME];
                float price;
                
                printf("Введите название товара: ");
                getchar();
                fgets(name, MAX_NAME, stdin);
                name[strcspn(name, "\n")] = 0;
                
                printf("Введите цену: ");
                scanf("%f", &price);
                
                add_product(list, next_id, name, price);
                next_id++;
                printf("Товар добавлен (ID: %d)\n", next_id - 1);
                break;
            }
                
            case 3: {
                int id;
                print_products(list);
                printf("Введите ID для удаления: ");
                scanf("%d", &id);
                delete_product(list, id);
                break;
            }
                
            case 4: {
                int id;
                print_products(list);
                printf("Введите ID для изменения: ");
                scanf("%d", &id);
                edit_product(list, id);
                break;
            }
                
            case 5:
                save_to_file(list);
                break;
                
            case 6:
                load_from_file(list);
                break;
                
            default:
                printf("Неверный выбор\n");
        }
        
    } while (choice != 0);
    
    save_to_file(list);
    free_list(list);
    
    return 0;
}
