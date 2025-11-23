#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void addContact(struct Contact list[], int *count) {
    if (*count >= 100) {
        printf("\nDanh ba da day (toi da 100 lien he).\n");
        return;
    }

    printf("\n--- Them Lien He Moi ---\n");
    int index = *count;

    printf("Nhap Ten: ");
    fgets(list[index].name, sizeof(list[index].name), stdin);
    list[index].name[strcspn(list[index].name, "\n")] = '\0';

    printf("Nhap So dien thoai: ");
    fgets(list[index].phoneNumber, sizeof(list[index].phoneNumber), stdin);
    list[index].phoneNumber[strcspn(list[index].phoneNumber, "\n")] = '\0';

    printf("Nhap Email: ");
    fgets(list[index].email, sizeof(list[index].email), stdin);
    list[index].email[strcspn(list[index].email, "\n")] = '\0';

    (*count)++;
}
void displayAll(const struct Contact list[], int count) {
    printf("\n--- Danh Sach Tat Ca Lien He (%d) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("Ten: %s | So dien thoai: %s | Email: %s\n",list[i].name, list[i].phoneNumber, list[i].email);
    }
}
void toLowerString(char *dest, const char *src, size_t max_len) {
    for (size_t i = 0; i < max_len && src[i] != '\0'; i++) {
        dest[i] = tolower((unsigned char)src[i]);
    }
    dest[max_len - 1] = '\0';
}

void searchByName(const struct Contact list[], int count) {
    if (count == 0) {
        printf("\nDanh ba trong, khong the tim kiem.\n");
        return;
    }

    char searchName[50];
    char lowerSearchName[50];
    char lowerContactName[50];
    int found = 0;

    printf("\n--- Tim Kiem Lien He ---\n");
    printf("Nhap Ten can tim kiem: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    toLowerString(lowerSearchName, searchName, sizeof(lowerSearchName));

    printf("\nKet qua tim kiem cho '%s':\n", searchName);

    for (int i = 0; i < count; i++) {
        toLowerString(lowerContactName, list[i].name, sizeof(lowerContactName));
        if (strstr(lowerContactName, lowerSearchName) != NULL) {
            printf("%-5d | %-20s | %-15s | %-30s\n", 
                   i + 1, list[i].name, list[i].phoneNumber, list[i].email);
            found = 1;
        }
    }

    if (!found) {
        printf("(Khong tim thay lien he nao co ten chua '%s')\n", searchName);
    }
}
void deleteContact(struct Contact list[], int *count) {
    if (*count == 0) {
        printf("\nDanh ba trong, khong co gi de xoa.\n");
        return;
    }

    char deleteName[50];
    int deleteIndex = -1;
    
    printf("\n--- Xoa Lien He ---\n");
    printf("Nhap Ten lien he can xoa: ");
    fgets(deleteName, sizeof(deleteName), stdin);
    deleteName[strcspn(deleteName, "\n")] = '\0';

    for (int i = 0; i < *count; i++) {
        if (strcmp(list[i].name, deleteName) == 0) {
            deleteIndex = i;
            break;
        }
    }

    if (deleteIndex != -1) {
        printf("Ban co muon xoa lien he '%s' (Sdt: %s)? (y/n): ", 
               list[deleteIndex].name, list[deleteIndex].phoneNumber);
        char confirm;
        if (scanf(" %c", &confirm) != 1){
        	return;
		}
        while(getchar() != '\n');
        
        if (confirm == 'y' || confirm == 'Y') {
            for (int i = deleteIndex; i < *count - 1; i++) {
                list[i] = list[i+1];
            }
            (*count)--;
            printf("Da xoa lien he '%s' thanh cong.\n", deleteName);
        } else {
            printf("Huy thao tac xoa.\n");
        }
    } else {
        printf("Khong tim thay lien he nao co ten chinh xac la '%s'.\n", deleteName);
    }
}


int main() {
    struct Contact contactList[100];
    int contactCount = 0;
    int choice = 0;
    
    do {
        printf("\n*************MENU QUAN LY DANH BA************");
        printf("\n1. Them lien he moi.");
        printf("\n2. Hien thi tat ca lien he.");
        printf("\n3. Tim kiem theo ten.");
        printf("\n4. Xoa lien he theo ten.");
        printf("\n5. Thoat.");
        printf("\nLua chon cua ban: ");
        if (scanf("%d", &choice) != 1) {
            choice = 0;
        }
        while(getchar() != '\n'); 

        switch(choice) {
            case 1:
                addContact(contactList, &contactCount);
                break;
            case 2:
                displayAll(contactList, contactCount);
                break;
            case 3:
                searchByName(contactList, contactCount);
                break;
            case 4:
                deleteContact(contactList, &contactCount);
                break;
            case 5:
                printf("\nChuong trinh ket thuc.");
                return 0;
            default:
                printf("\nVui long nhap chi nhap tu 1 den 5.");
                break;
        }
    } while(1);

    return 0;
}
