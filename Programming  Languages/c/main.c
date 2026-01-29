#include <stdio.h>
#include <stdlib.h>

typedef struct LinkedList LinkedList;
LinkedList* list_create();
void list_destroy(LinkedList* list);
void list_insert_front(LinkedList* list, int data);
void list_insert_back(LinkedList* list, int data);
int list_remove_front(LinkedList* list, int* data);
int list_is_empty(LinkedList* list);
int list_size(LinkedList* list);
void list_display(LinkedList* list);
typedef struct Node {
    int data;
    struct Node* next;
} Node;
struct LinkedList {
    Node* head;
    int size;
};

LinkedList* list_create() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    if (list != NULL) {
        list->head = NULL;
        list->size = 0;
    }
    return list;
}

void list_destroy(LinkedList* list) {
    if (list == NULL) return;
    
    Node* current = list->head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}

void list_insert_front(LinkedList* list, int data) {
    if (list == NULL) return;
    
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) return;
    
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
    list->size++;
}

void list_insert_back(LinkedList* list, int data) {
    if (list == NULL) return;
    
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) return;
    
    new_node->data = data;
    new_node->next = NULL;
    
    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    list->size++;
}

int list_remove_front(LinkedList* list, int* data) {
    if (list == NULL || list->head == NULL) return 0;
    
    Node* temp = list->head;
    *data = temp->data;
    list->head = list->head->next;
    free(temp);
    list->size--;
    return 1;
}

int list_is_empty(LinkedList* list) {
    return (list == NULL || list->head == NULL);
}

int list_size(LinkedList* list) {
    return (list == NULL) ? 0 : list->size;
}

void list_display(LinkedList* list) {
    if (list == NULL || list->head == NULL) {
        printf("List is empty\n");
        return;
    }
    
    printf("List contents: ");
    Node* current = list->head;
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) printf(" -> ");
        current = current->next;
    }
    printf("\n");
}

int main() {
   
    LinkedList* list = list_create();

    printf("Inserting elements at front: 3, 2, 1\n");
    list_insert_front(list, 3);
    list_insert_front(list, 2);
    list_insert_front(list, 1);
    list_display(list);
    printf("Size: %d\n\n", list_size(list));
    
    printf("Inserting elements at back: 4, 5\n");
    list_insert_back(list, 4);
    list_insert_back(list, 5);
    list_display(list);
    printf("Size: %d\n\n", list_size(list));
  
    int data;
    if (list_remove_front(list, &data)) {
        printf("Removed from front: %d\n", data);
        list_display(list);
        printf("Size: %d\n\n", list_size(list));
    }
    
    printf("Is list empty? %s\n\n", list_is_empty(list) ? "Yes" : "No");
 
    list_destroy(list);
    printf("List destroyed successfully\n");
    
    return 0;
}
