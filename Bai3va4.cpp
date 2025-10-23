#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Dùng cho Bài t?p 4: t?o s? ng?u nhiên

// ===============================================
//          1. Ð?NH NGHIA C?U TRÚC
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
//         2. CÁC HÀM CO B?N (Bài t?p 3)
// ===============================================

// Kh?i t?o danh sách r?ng
DList* create_dlist() {
    DList* L = (DList*)malloc(sizeof(DList));
    if (L == NULL) {
        perror("L?i c?p phát DList");
        exit(EXIT_FAILURE);
    }
    L->head = NULL;
    L->tail = NULL;
    return L;
}

// T?o nút m?i v?i giá tr? data
DNode* create_dnode(int data) {
    DNode* newNode = (DNode*)malloc(sizeof(DNode));
    if (newNode == NULL) {
        perror("L?i c?p phát DNode");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Chèn vào cu?i danh sách (Append)
void append(DList* L, int data) {
    DNode* newNode = create_dnode(data);

    if (L->head == NULL) { // Danh sách r?ng
        L->head = newNode;
        L->tail = newNode;
    } else {
        L->tail->next = newNode;
        newNode->prev = L->tail;
        L->tail = newNode;
    }
}

// In xuôi (Forward)
void print_forward(DList* L) {
    DNode* current = L->head;
    printf("DLL (xuôi): ");
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// In ngu?c (Backward)
void print_backward(DList* L) {
    DNode* current = L->tail;
    printf("DLL (ngu?c): ");
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->prev;
    }
    printf("\n");
}

// Xóa nút d?u tiên
void delete_head(DList* L) {
    if (L->head == NULL) return; 

    DNode* temp = L->head;
    L->head = L->head->next;

    if (L->head != NULL) {
        L->head->prev = NULL;
    } else { 
        L->tail = NULL; // Danh sách ch? còn 0 ph?n t?
    }
    free(temp);
}

// Xóa nút cu?i cùng
void delete_tail(DList* L) {
    if (L->head == NULL) return; 

    if (L->head == L->tail) { // Danh sách ch? có 1 ph?n t?
        free(L->head);
        L->head = NULL;
        L->tail = NULL;
        return;
    }

    DNode* temp = L->tail;
    L->tail = L->tail->prev;
    L->tail->next = NULL;
    free(temp);
}

// Xóa nút ? v? trí k (0-based)
void delete_at_k(DList* L, int k) {
    if (L->head == NULL) return;

    if (k == 0) {
        delete_head(L);
        return;
    }

    DNode* current = L->head;
    int i = 0;
    while (current != NULL && i < k) {
        current = current->next;
        i++;
    }

    if (current == NULL) return; // V? trí k không h?p l?

    if (current == L->tail) {
        delete_tail(L);
        return;
    }

    // Xóa nút ? gi?a
    current->prev->next = current->next;
    current->next->prev = current->prev;
    free(current);
}

// Gi?i phóng b? nh? toàn b? danh sách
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
//          3. HÀM CHUY?N Ð?I (Bài t?p 4)
// ===============================================

// T?o DLL t? m?ng s? nguyên
DList* dll_from_array(int a[], int n) {
    DList* L = create_dlist();
    for (int i = 0; i < n; i++) {
        append(L, a[i]); 
    }
    return L;
}

// Ð? DLL v? m?ng theo th? t? xuôi, tr? v? s? lu?ng ph?n t?
int array_from_dll(DList* L, int out[]) {
    DNode* current = L->head;
    int count = 0;
    while (current != NULL) {
        out[count++] = current->data;
        current = current->next;
    }
    return count;
}

// Xóa t?t c? các nút có giá tr? ch?n
void delete_even_elements(DList* L) {
    DNode* current = L->head;
    DNode* next;

    while (current != NULL) {
        next = current->next; // C?n luu l?i con tr? next
        if (current->data % 2 == 0) {
            
            // X? lý liên k?t
            if (current->prev == NULL) { // Là head
                L->head = current->next;
            } else {
                current->prev->next = current->next;
            }

            if (current->next == NULL) { // Là tail
                L->tail = current->prev;
            } else {
                current->next->prev = current->prev;
            }
            
            free(current);
        }
        current = next;
    }
}

// ===============================================
//          4. HÀM CHÍNH & KI?M TH?
// ===============================================

void print_array(int a[], int n) {
    printf("M?ng: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main() {
    printf("======================================\n");
    printf("           BÀI T?P 3: KI?M TH?\n");
    printf("======================================\n");
    
    // Kh?i t?o và chèn n=5; dãy 1 2 3 4 5
    DList* L3 = create_dlist();
    int n = 5;
    int input_data[] = {1, 2, 3, 4, 5};
    
    printf("Chèn dãy: 1 2 3 4 5\n");
    for (int i = 0; i < n; i++) {
        append(L3, input_data[i]);
    }
    print_forward(L3);
    print_backward(L3);
    printf("--------------------------------------\n");

    // Xóa d?u
    printf("Thao tác: Xóa nút d?u (data=1)\n");
    delete_head(L3);
    print_forward(L3); // K?t qu?: 2 3 4 5
    printf("--------------------------------------\n");

    // Xóa cu?i
    printf("Thao tác: Xóa nút cu?i (data=5)\n");
    delete_tail(L3);
    print_forward(L3); // K?t qu?: 2 3 4
    printf("--------------------------------------\n");

    // Xóa t?i v? trí k=1 (0-based)
    printf("Thao tác: Xóa nút ? v? trí k=1 (data=3)\n");
    delete_at_k(L3, 1);
    print_forward(L3); // K?t qu?: 2 4
    printf("--------------------------------------\n");
    
    free_dlist(L3);

    printf("\n\n======================================\n");
    printf("           BÀI T?P 4: KI?M TH?\n");
    printf("======================================\n");
    
    // 1. Kh?i t?o m?ng 10 ph?n t? ng?u nhiên
    srand(time(NULL));
    int N4 = 10;
    int arr_in[N4];
    printf("1. T?o m?ng 10 ph?n t? ng?u nhiên:\n");
    for (int i = 0; i < N4; i++) {
        arr_in[i] = rand() % 20 + 1; // S? ng?u nhiên t? 1 d?n 20
    }
    print_array(arr_in, N4);
    
    // 2. T?o DLL t? m?ng
    DList* L4 = dll_from_array(arr_in, N4);
    printf("2. T?o DLL t? m?ng (in xuôi):\n");
    print_forward(L4);
    printf("--------------------------------------\n");
    
    // 3. Xóa các ph?n t? ch?n
    printf("3. Xóa các ph?n t? ch?n trong DLL.\n");
    delete_even_elements(L4);
    print_forward(L4);
    printf("--------------------------------------\n");

    // 4. Ð? DLL v? m?ng và xu?t l?i
    int arr_out[N4]; 
    int count = array_from_dll(L4, arr_out);
    printf("4. Ð? DLL v? m?ng m?i (còn l?i %d ph?n t? - ch? s? l?):\n", count);
    print_array(arr_out, count);
    
    free_dlist(L4);

    return 0;
}
