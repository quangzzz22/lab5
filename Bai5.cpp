#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// ===============================================
//          Ð?NH NGHIA C?U TRÚC
// ===============================================

// C?u trúc m?t nút (Node) trong DLL
typedef struct DNode {
    int data;
    struct DNode* prev;
    struct DNode* next;
} DNode;

// C?u trúc Danh sách liên k?t kép (DList)
typedef struct DList {
    DNode* head;
    DNode* tail;
} DList;

// ===============================================
//          KHAI BÁO & HÀM H? TR?
// ===============================================

DList* create_dlist() {
    DList* L = (DList*)malloc(sizeof(DList));
    if (L == NULL) exit(EXIT_FAILURE);
    L->head = NULL;
    L->tail = NULL;
    return L;
}

DNode* create_dnode(int data) {
    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    if (newNode == NULL) exit(EXIT_FAILURE);
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void print_forward(DList* L, const char* label) {
    DNode* current = L->head;
    printf("%s: ", label);
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void free_dlist(DList* L) {
    DNode* current = L->head;
    DNode* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    L->head = NULL;
    L->tail = NULL;
    free(L);
}

// ===============================================
//          BÀI T?P 5: CÀI Ð?T CHÍNH
// ===============================================

/**
 * Chèn m?t khóa (key) vào DLL sao cho danh sách v?n tang d?n.
 * B? qua n?u khóa dã t?n t?i.
 */
void dll_insert_sorted(DList *L, int key) {
    DNode *current = L->head;
    DNode *newNode;

    // 1. Tìm v? trí: nút d?u tiên có data >= key
    while (current != NULL && current->data < key) {
        current = current->next;
    }

    // 2. Ki?m tra trùng l?p (B? qua n?u trùng)
    if (current != NULL && current->data == key) {
        return;
    }

    // 3. Th?c hi?n chèn
    newNode = create_dnode(key);

    if (current == L->head) { // Chèn vào d?u (ho?c danh sách r?ng)
        if (L->head == NULL) { // R?ng
            L->head = newNode;
            L->tail = newNode;
        } else { // Chèn vào d?u
            newNode->next = L->head;
            L->head->prev = newNode;
            L->head = newNode;
        }
    } else if (current == NULL) { // Chèn vào cu?i
        newNode->prev = L->tail;
        L->tail->next = newNode;
        L->tail = newNode;
    } else { // Chèn vào gi?a, tru?c nút 'current'
        newNode->prev = current->prev;
        newNode->next = current;
        current->prev->next = newNode;
        current->prev = newNode;
    }
}

/**
 * Xóa t?t c? các ph?n t? có khóa b?ng key.
 * Tr? v? s? l?n xóa.
 */
int dll_remove_key(DList *L, int key) {
    DNode *current = L->head;
    DNode *temp;
    int count = 0;

    while (current != NULL) {
        if (current->data == key) {
            temp = current;
            
            // X? lý liên k?t
            if (current->prev != NULL) {
                current->prev->next = current->next;
            } else { // Xóa head
                L->head = current->next;
            }

            if (current->next != NULL) {
                current->next->prev = current->prev;
            } else { // Xóa tail
                L->tail = current->prev;
            }
            
            current = current->next; // Di chuy?n ti?p
            free(temp);
            count++;
        } else {
            current = current->next;
        }
    }
    return count;
}


// ===============================================
//          HÀM MAIN KI?M TH? BÀI 5
// ===============================================

int main() {
    printf("================================================\n");
    printf("          KI?M TH? BÀI T?P 5 (DLL SORTED)\n");
    printf("================================================\n");
    
    DList *L5 = create_dlist();
    int data5[] = {5, 1, 3, 3, 2, 9, 7};
    int len5 = sizeof(data5) / sizeof(data5[0]);

    printf("Dãy d?u vào: 5 1 3 3 2 9 7\n");
    for (int i = 0; i < len5; i++) {
        dll_insert_sorted(L5, data5[i]);
    }
    printf("Yêu c?u: DLL = 1 2 3 5 7 9\n");
    print_forward(L5, "K?t qu? chèn có th? t?"); 
    
    // Ki?m th? xóa
    printf("\nThao tác xóa:\n");
    printf("Xóa khóa 5. S? ph?n t? dã xóa: %d\n", dll_remove_key(L5, 5));
    printf("Xóa khóa 1. S? ph?n t? dã xóa: %d\n", dll_remove_key(L5, 1)); 
    printf("Xóa khóa 9. S? ph?n t? dã xóa: %d\n", dll_remove_key(L5, 9)); 
    print_forward(L5, "DLL sau khi xóa 5, 1, 9"); // K?t qu?: 2 3 7

    printf("Xóa khóa 3. S? ph?n t? dã xóa: %d\n", dll_remove_key(L5, 3)); 
    print_forward(L5, "DLL sau khi xóa 3"); // K?t qu?: 2 7

    printf("Xóa khóa 10 (không t?n t?i). S? ph?n t? dã xóa: %d\n", dll_remove_key(L5, 10)); 

    free_dlist(L5); 
    return 0;
}
