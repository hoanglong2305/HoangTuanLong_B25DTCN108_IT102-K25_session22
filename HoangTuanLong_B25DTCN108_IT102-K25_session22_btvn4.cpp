#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
	int day;
	int month;
	int year;
};

struct Order {
	char id[15];
	char nameCustomer[67];
	struct Date date;
	float totalPrice;
	char status[20];
};

void safe_gets(char *buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

void insertOrder(struct Order arr[], int *length) {
    if (*length >= 100) {
        printf("\nDanh sach da day (toi da 100 don hang).\n");
        return;
    }

    int current_index = *length;
    struct Order *current_order = &arr[current_index];
    
    printf("\n--- Nhap thong tin don hang thu %d ---\n", current_index + 1);
    
    printf("Nhap ID don hang (max 14 ky tu): ");
    safe_gets(current_order->id, sizeof(current_order->id));
    
    printf("Ten khach hang (max 66 ky tu): ");
    safe_gets(current_order->nameCustomer, sizeof(current_order->nameCustomer));
    
    printf("Nhap ngay dat hang (DD MM YYYY): ");
    scanf("%d %d %d", &current_order->date.day, &current_order->date.month, &current_order->date.year);
    while(getchar() != '\n');
    
    printf("Nhap tong gia tien: ");
    scanf("%f", &current_order->totalPrice);
    while(getchar() != '\n');

    printf("Nhap trang thai don hang (\"Dang xu ly\", \"Da giao\", \"Huy\"): ");
    safe_gets(current_order->status, sizeof(current_order->status));
    
    (*length)++;
    printf("Da them don hang %s thanh cong.\n", current_order->id);
}


void displayAllOrders(const struct Order arr[], int length) {
    printf("_________________________DANH SACH DON HANG______________________\n");
    for (int i = 0; i < length; i++) {
        printf("| STT: %d | Ma DH:%s | Ten khach hang: %s | Ngay dat: %d/%d/%d | Tong tien: %.2f | Trang thai: %s |\n",i + 1,arr[i].id,arr[i].nameCustomer,arr[i].date.day, arr[i].date.month, arr[i].date.year,arr[i].totalPrice,arr[i].status);
    }
}



void updateOrderStatus(struct Order arr[], int length) {
    if (length == 0) {
        printf("\nDanh sach trong, khong the cap nhat.\n");
        return;
    }
    
    char idCanTim[15];
    printf("\n--- Cap Nhat Trang Thai Don Hang ---\n");
    printf("Nhap ID don hang can cap nhat: ");
    safe_gets(idCanTim, sizeof(idCanTim));

    int found = 0;
    for (int i = 0; i < length; i++) {
        if (strcmp(arr[i].id, idCanTim) == 0) {
            printf("Tim thay don hang cua khach hang '%s' (Trang thai cu: %s).\n", 
                   arr[i].nameCustomer, arr[i].status);
            
            printf("Nhap trang thai moi (\"Dang xu ly\", \"Da giao\", \"Huy\"): ");
            safe_gets(arr[i].status, sizeof(arr[i].status));
            
            printf("Cap nhat trang thai thanh cong!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay don hang co ID '%s'.\n", idCanTim);
    }
}



void deleteOrderById(struct Order arr[], int *length) {
    if (*length == 0) {
        printf("\nDanh sach trong, khong the xoa.\n");
        return;
    }

    char idCanXoa[15];
    printf("\n--- Xoa Don Hang ---\n");
    printf("Nhap ID don hang can xoa: ");
    safe_gets(idCanXoa, sizeof(idCanXoa));

    int index_to_delete = -1;
    for (int i = 0; i < *length; i++) {
        if (strcmp(arr[i].id, idCanXoa) == 0) {
            index_to_delete = i;
            break;
        }
    }

    if (index_to_delete != -1) {
        printf("Tim thay don hang cua khach hang '%s'. Ban co chac chan muon xoa? (y/n): ", 
               arr[index_to_delete].nameCustomer);
        char confirm = getchar();
        while(getchar() != '\n');
        
        if (confirm == 'y' || confirm == 'Y') {
            for (int i = index_to_delete; i < *length - 1; i++) {
                arr[i] = arr[i+1];
            }
            (*length)--;
            printf("Da xoa don hang co ID '%s' thanh cong.\n", idCanXoa);
        } else {
            printf("Huy thao tac xoa.\n");
        }
    } else {
        printf("Khong tim thay don hang co ID '%s'.\n", idCanXoa);
    }
}




void sortOrderByPrice(struct Order arr[], int length) {
    if (length <= 1) {
        printf("\nKhong du don hang de sap xep.\n");
        return;
    }

    struct Order temp;
    for (int i = 0; i < length - 1; i++) {
        for (int j = 0; j < length - 1 - i; j++) {
            if (arr[j].totalPrice > arr[j + 1].totalPrice) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    printf("\nDanh sach da duoc sap xep theo Tong tien (tang dan).\n");
}


void searchOrderById(const struct Order arr[], int length) {
    if (length == 0) {
        printf("\nDanh sach trong, khong the tim kiem.\n");
        return;
    }
    
    char idCanTim[15];
    printf("\n--- Tim Kiem Don Hang Theo ID ---\n");
    printf("Nhap ID don hang can tim: ");
    safe_gets(idCanTim, sizeof(idCanTim));

    int found = 0;
    for (int i = 0; i < length; i++) {
        if (strcmp(arr[i].id, idCanTim) == 0) {
            printf("\n--- THONG TIN DON HANG TIM THAY ---\n");
            printf("ID: %s\n", arr[i].id);
            printf("Ten khach hang: %s\n", arr[i].nameCustomer);
            printf("Ngay dat: %02d/%02d/%04d\n", arr[i].date.day, arr[i].date.month, arr[i].date.year);
            printf("Tong tien: %.2f\n", arr[i].totalPrice);
            printf("Trang thai: %s\n", arr[i].status);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay don hang co ID '%s'.\n", idCanTim);
    }
}


int main(){
	int length = 0;
	int choice = 0;
	struct Order arr[100];
    
	do{
		printf("\n**********************MENU***********************");
		printf("\n1. Nhap thong tin don hang");
		printf("\n2. Hien thi thong tin don hang");
		printf("\n3. Cap nhat trang thai don hang");
		printf("\n4. Xoa don hang theo id");
		printf("\n5. Sap xep don hang theo tong so tien");
		printf("\n6. Tim kiem don hang theo id");
		printf("\n7. Thoat");
		printf("\nLua chon cua ban: ");
		
        if (scanf("%d", &choice) != 1) {
            choice = 0;
        }
        while(getchar() != '\n');

		switch(choice){
			case 1:
				insertOrder(arr, &length);
				break;
			case 2:
				displayAllOrders(arr, length);
				break;
			case 3:
				updateOrderStatus(arr, length);
				break;
			case 4:
				deleteOrderById(arr, &length);
				break;
			case 5:
				sortOrderByPrice(arr, length);
				break;
			case 6:
				searchOrderById(arr, length);
				break;
            case 7:
                printf("\nChuong trinh ket thuc.\n");
                return 0;
			default:
				printf("Lua chon khong hop le. Vui long nhap tu 1 den 7.\n");
				break;
		}
	}while(1);
	
	return 0;
}
