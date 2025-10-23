#include <stdio.h>
#include <stdlib.h>

// Ð?nh nghia c?u trúc node
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// T?o node m?i
Node* taoNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Thêm node vào cu?i danh sách
void themVaoCuoi(Node** head, int data) {
    Node* node = taoNode(data);
    
    if (*head == NULL) {
        *head = node;
        printf("  -> Ðã thêm %d vào danh sách r?ng\n", data);
        return;
    }
    
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = node;
    printf("  -> Ðã thêm %d vào cu?i danh sách\n", data);
}

// Hi?n th? danh sách
void hienThiDanhSach(Node* head) {
    if (head == NULL) {
        printf("  Danh sách r?ng!\n");
        return;
    }
    
    printf("  Danh sách: ");
    Node* temp = head;
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL) printf(" -> ");
        temp = temp->next;
    }
    printf("\n");
}

// Xóa ph?n t? d?u danh sách
int xoaDau(Node** head) {
    if (*head == NULL) {
        printf("  [!] Danh sách r?ng, không th? xóa!\n");
        return 0;
    }
    
    Node* temp = *head;
    int value = temp->data;
    *head = (*head)->next;
    free(temp);
    
    printf("  -> Ðã xóa ph?n t? d?u: %d\n", value);
    return 1;
}

// Xóa ph?n t? cu?i danh sách
int xoaCuoi(Node** head) {
    if (*head == NULL) {
        printf("  [!] Danh sách r?ng, không th? xóa!\n");
        return 0;
    }
    
    // N?u ch? có 1 ph?n t?
    if ((*head)->next == NULL) {
        int value = (*head)->data;
        free(*head);
        *head = NULL;
        printf("  -> Ðã xóa ph?n t? cu?i: %d\n", value);
        return 1;
    }
    
    // Tìm ph?n t? áp cu?i
    Node* temp = *head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    
    int value = temp->next->data;
    free(temp->next);
    temp->next = NULL;
    
    printf("  -> Ðã xóa ph?n t? cu?i: %d\n", value);
    return 1;
}

// Xóa ph?n t? có giá tr? x
int xoaPhanTu(Node** head, int x) {
    if (*head == NULL) {
        printf("  [!] Danh sách r?ng, không th? xóa!\n");
        return 0;
    }
    
    // N?u ph?n t? c?n xóa ? d?u
    if ((*head)->data == x) {
        Node* temp = *head;
        *head = (*head)->next;
        free(temp);
        printf("  -> Ðã xóa ph?n t? %d (? d?u danh sách)\n", x);
        return 1;
    }
    
    // Tìm ph?n t? c?n xóa
    Node* temp = *head;
    while (temp->next != NULL && temp->next->data != x) {
        temp = temp->next;
    }
    
    // Không tìm th?y
    if (temp->next == NULL) {
        printf("  [!] Không tìm th?y ph?n t? %d trong danh sách\n", x);
        return 0;
    }
    
    // Xóa ph?n t?
    Node* nodeXoa = temp->next;
    temp->next = nodeXoa->next;
    free(nodeXoa);
    
    printf("  -> Ðã xóa ph?n t? %d\n", x);
    return 1;
}

// Tìm ph?n t? trong danh sách
void timPhanTu(Node* head, int x) {
    if (head == NULL) {
        printf("  [!] Danh sách r?ng!\n");
        return;
    }
    
    Node* temp = head;
    int viTri = 0;
    int found = 0;
    
    printf("  Tìm ph?n t? %d: ", x);
    while (temp != NULL) {
        if (temp->data == x) {
            printf("Tìm th?y t?i v? trí %d", viTri);
            found = 1;
            break;
        }
        temp = temp->next;
        viTri++;
    }
    
    if (!found) {
        printf("Không tìm th?y");
    }
    printf("\n");
}

// Gi?i phóng b? nh?
void giaiPhongDanhSach(Node** head) {
    while (*head != NULL) {
        Node* temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

// Ð?m s? ph?n t?
int demPhanTu(Node* head) {
    int count = 0;
    Node* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

int main() {
    Node* head = NULL;
    int n, value, x;
    
    printf("+----------------------------------------------------+\n");
    printf("¦   BÀI T?P 1: XÓA PH?N T? DANH SÁCH LIÊN K?T ÐON   ¦\n");
    printf("+----------------------------------------------------+\n\n");
    
    // Bu?c 1: Nh?p dãy s?
    printf("+- BU?C 1: NH?P DÃY S? -----------------------------+\n");
    printf("Nh?p s? lu?ng ph?n t?: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("[!] S? lu?ng ph?n t? ph?i l?n hon 0!\n");
        return 1;
    }
    
    printf("\nNh?p %d s? nguyên:\n", n);
    for (int i = 0; i < n; i++) {
        printf("  Ph?n t? %d: ", i + 1);
        scanf("%d", &value);
        themVaoCuoi(&head, value);
    }
    
    printf("\n");
    hienThiDanhSach(head);
    printf("  T?ng s? ph?n t?: %d\n", demPhanTu(head));
    printf("+---------------------------------------------------+\n\n");
    
    // Bu?c 2: Tìm ph?n t?
    printf("+- BU?C 2: TÌM PH?N T? ----------------------------+\n");
    printf("Nh?p giá tr? c?n tìm: ");
    scanf("%d", &x);
    timPhanTu(head, x);
    printf("+---------------------------------------------------+\n\n");
    
    // Bu?c 3: Xóa ph?n t? d?u
    printf("+- BU?C 3: XÓA PH?N T? Ð?U ------------------------+\n");
    if (xoaDau(&head)) {
        hienThiDanhSach(head);
        printf("  T?ng s? ph?n t?: %d\n", demPhanTu(head));
    }
    printf("+---------------------------------------------------+\n\n");
    
    // Bu?c 4: Xóa ph?n t? cu?i
    printf("+- BU?C 4: XÓA PH?N T? CU?I -----------------------+\n");
    if (xoaCuoi(&head)) {
        hienThiDanhSach(head);
        printf("  T?ng s? ph?n t?: %d\n", demPhanTu(head));
    }
    printf("+---------------------------------------------------+\n\n");
    
    // Bu?c 5: Xóa ph?n t? x
    printf("+- BU?C 5: XÓA PH?N T? CÓ GIÁ TR? X ---------------+\n");
    printf("Nh?p giá tr? c?n xóa: ");
    scanf("%d", &x);
    if (xoaPhanTu(&head, x)) {
        hienThiDanhSach(head);
        printf("  T?ng s? ph?n t?: %d\n", demPhanTu(head));
    }
    printf("+---------------------------------------------------+\n\n");
    
    // Hi?n th? k?t qu? cu?i cùng
    printf("+- K?T QU? CU?I CÙNG ------------------------------+\n");
    hienThiDanhSach(head);
    printf("  T?ng s? ph?n t? còn l?i: %d\n", demPhanTu(head));
    printf("+---------------------------------------------------+\n");
    
    // Gi?i phóng b? nh?
    giaiPhongDanhSach(&head);
    
    return 0;
}
