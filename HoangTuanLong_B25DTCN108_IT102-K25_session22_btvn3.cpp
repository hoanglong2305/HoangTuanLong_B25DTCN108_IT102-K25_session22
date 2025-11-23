#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct NgaySinh {
    int ngay;
    int thang;
    int nam;
};

struct SinhVien {
    char maSV[10];
    char hoTen[50];
    struct NgaySinh ngaySinh;
    char diaChi[100];
    char dienThoai[15];
};

void nhapThongTinSV(struct SinhVien list[], int *count) {
    int n;
    printf("\nNhap so luong sinh vien can them: ");
	scanf("%d", &n);
    while(getchar() != '\n');

    for (int i = 0; i < n; i++) {
        struct SinhVien temp;
        printf("\n--- Nhap thong tin sinh vien thu %d ---\n", *count + i + 1);
        do {
            printf("Ma sinh vien: ");
            fgets(temp.maSV, sizeof(temp.maSV), stdin);
            temp.maSV[strcspn(temp.maSV, "\n")] = '\0';
        } while (1);

        printf("Ho va ten: ");
        fgets(temp.hoTen, sizeof(temp.hoTen), stdin);
        temp.hoTen[strcspn(temp.hoTen, "\n")] = '\0';

        printf("Ngay sinh (DD MM YYYY): ");
        scanf("%d %d %d", &temp.ngaySinh.ngay, &temp.ngaySinh.thang, &temp.ngaySinh.nam);
        while(getchar() != '\n');

        printf("Dia chi: ");
        fgets(temp.diaChi, sizeof(temp.diaChi), stdin);
        temp.diaChi[strcspn(temp.diaChi, "\n")] = '\0';

        printf("Dien thoai: ");
        fgets(temp.dienThoai, sizeof(temp.dienThoai), stdin);
        temp.dienThoai[strcspn(temp.dienThoai, "\n")] = '\0';
        
        list[*count + i] = temp;
    }
    *count += n;
    printf("Da them thanh cong %d sinh vien.\n", n);
}
void hienThiThongTinSV(const struct SinhVien list[], int count) {
    printf("______________________DANH SACH SINH VIEN____________________\n");
    if (count == 0) {
        printf("Danh sach trong.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("STT: %d | Ma SV: %s | Ho ten: %s | Ngay sinh: %d/%d/%d | Dia chi: %s | So dien thoai: %s\n",i + 1,list[i].maSV,list[i].hoTen,list[i].ngaySinh.ngay, list[i].ngaySinh.thang, list[i].ngaySinh.nam,list[i].diaChi,list[i].dienThoai);
    }
}
void themSVVaoCuoi(struct SinhVien list[], int *count) {
    struct SinhVien temp;
    printf("\n--- Them 1 Sinh Vien Vao Cuoi Danh Sach ---\n");
    do {
        printf("Ma sinh vien: ");
        fgets(temp.maSV, sizeof(temp.maSV), stdin);
        temp.maSV[strcspn(temp.maSV, "\n")] = '\0';
        
        if (timIndexTheoMa(list, *count, temp.maSV) != -1) {
            printf("Ma sinh vien da ton tai. Vui long nhap lai.\n");
        } else {
            break;
        }
    } while (1);

    printf("Ho va ten: ");
    fgets(temp.hoTen, sizeof(temp.hoTen), stdin);
    temp.hoTen[strcspn(temp.hoTen, "\n")] = '\0';

    printf("Ngay sinh (DD MM YYYY): ");
    scanf("%d %d %d", &temp.ngaySinh.ngay, &temp.ngaySinh.thang, &temp.ngaySinh.nam);
    while(getchar() != '\n');

    printf("Dia chi: ");
    fgets(temp.diaChi, sizeof(temp.diaChi), stdin);
    temp.diaChi[strcspn(temp.diaChi, "\n")] = '\0';

    printf("Dien thoai: ");
    fgets(temp.dienThoai, sizeof(temp.dienThoai), stdin);
    temp.dienThoai[strcspn(temp.dienThoai, "\n")] = '\0';
    
    list[*count] = temp;
    (*count)++;
    printf("Da them sinh vien '%s' vao cuoi danh sach.\n", temp.hoTen);
}
void xoaSVTheoMa(struct SinhVien list[], int *count) {
    char maCanXoa[10];
    printf("\n--- Xoa Sinh Vien ---\n");
    printf("Nhap Ma sinh vien can xoa: ");
    fgets(maCanXoa, sizeof(maCanXoa), stdin);
    maCanXoa[strcspn(maCanXoa, "\n")] = '\0';

    int index = timIndexTheoMa(list, *count, maCanXoa);

    if (index != -1) {
        printf("Tim thay sinh vien: %s. Ban co chac chan muon xoa? (y/n): ", list[index].hoTen);
        char confirm = getchar();
        while(getchar() != '\n');
        
        if (confirm == 'y' || confirm == 'Y') {
            for (int i = index; i < *count - 1; i++) {
                list[i] = list[i+1];
            }
            (*count)--;
            printf("Da xoa sinh vien co ma '%s' thanh cong.\n", maCanXoa);
        } else {
            printf("Huy thao tac xoa.\n");
        }
    } else {
        printf("Khong tim thay sinh vien co ma '%s'.\n", maCanXoa);
    }
}
void capNhatSVTheoMa(struct SinhVien list[], int count) {
    if (count == 0) {
        printf("\nDanh sach trong, khong the cap nhat.\n");
        return;
    }
    
    char maCanTim[10];
    printf("\n--- Cap Nhat Thong Tin Sinh Vien ---\n");
    printf("Nhap Ma sinh vien can cap nhat: ");
    fgets(maCanTim, sizeof(maCanTim), stdin);
    maCanTim[strcspn(maCanTim, "\n")] = '\0';

    int index = timIndexTheoMa(list, count, maCanTim);

    if (index != -1) {
        printf("Cap nhat thong tin cho sinh vien: %s\n", list[index].hoTen);

        printf("Nhap Ho va ten moi: ");
        fgets(list[index].hoTen, sizeof(list[index].hoTen), stdin);
        list[index].hoTen[strcspn(list[index].hoTen, "\n")] = '\0';

        printf("Nhap Ngay sinh moi (DD MM YYYY): ");
        scanf("%d %d %d", &list[index].ngaySinh.ngay, &list[index].ngaySinh.thang, &list[index].ngaySinh.nam);
        while(getchar() != '\n');

        printf("Nhap Dia chi moi: ");
        fgets(list[index].diaChi, sizeof(list[index].diaChi), stdin);
        list[index].diaChi[strcspn(list[index].diaChi, "\n")] = '\0';

        printf("Nhap Dien thoai moi: ");
        fgets(list[index].dienThoai, sizeof(list[index].dienThoai), stdin);
        list[index].dienThoai[strcspn(list[index].dienThoai, "\n")] = '\0';
        
        printf("Cap nhat thong tin thanh cong!\n");
    } else {
        printf("Khong tim thay sinh vien co ma '%s'.\n", maCanTim);
    }
}


void sapXepSVTheoTen(struct SinhVien list[], int count) {
    if (count <= 1) {
        printf("\nKhong du sinh vien de sap xep.\n");
        return;
    }

    struct SinhVien temp;
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (strcmp(list[j].hoTen, list[j + 1].hoTen) > 0) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    printf("\nDanh sach da duoc sap xep theo Ho va Ten (A-Z).\n");
}


void timKiemSVTheoMa(const struct SinhVien list[], int count) {
    if (count == 0) {
        printf("\nDanh sach trong, khong the tim kiem.\n");
        return;
    }
    
    char maCanTim[10];
    printf("\n--- Tim Kiem Sinh Vien Theo Ma ---\n");
    printf("Nhap Ma sinh vien can tim: ");
    fgets(maCanTim, sizeof(maCanTim), stdin);
    maCanTim[strcspn(maCanTim, "\n")] = '\0';

    int index = timIndexTheoMa(list, count, maCanTim);

    if (index != -1) {
        printf("\n--- THONG TIN SINH VIEN TIM THAY ---\n");
        printf("Ma SV: %s\n", list[index].maSV);
        printf("Ho va Ten: %s\n", list[index].hoTen);
        printf("Ngay sinh: %02d/%02d/%04d\n", list[index].ngaySinh.ngay, list[index].ngaySinh.thang, list[index].ngaySinh.nam);
        printf("Dia chi: %s\n", list[index].diaChi);
        printf("Dien thoai: %s\n", list[index].dienThoai);
    } else {
        printf("Khong tim thay sinh vien co ma '%s'.\n", maCanTim);
    }
}

int main() {
    struct SinhVien danhSachSV[100];
    int soLuongSV = 0;
    int choice = 0;

    do {
        printf("\n**************MENU QUAN LY SINH VIEN*************");
        printf("\n1. Nhap thong tin sinh vien.");
        printf("\n2. Hien thi thong tin sinh vien.");
        printf("\n3. Them sinh vien vao cuoi danh sach.");
        printf("\n4. Xoa sinh vien theo ma sinh vien.");
        printf("\n5. Cap nhat thong tin sinh vien theo ma sinh vien.");
        printf("\n6. Sap xep sinh vien theo ho ten (A-Z).");
        printf("\n7. Tim kiem sinh vien theo ma sinh vien.");
        printf("\n8. Thoat.");
        printf("\nLua chon cua ban: ");

        if (scanf("%d", &choice) != 1) {
            choice = 0;
        }
        while(getchar() != '\n'); 

        switch(choice) {
            case 1:
                nhapThongTinSV(danhSachSV, &soLuongSV);
                break;
            case 2:
                hienThiThongTinSV(danhSachSV, soLuongSV);
                break;
            case 3:
                themSVVaoCuoi(danhSachSV, &soLuongSV);
                break;
            case 4:
                xoaSVTheoMa(danhSachSV, &soLuongSV);
                break;
            case 5:
                capNhatSVTheoMa(danhSachSV, soLuongSV);
                break;
            case 6:
                sapXepSVTheoTen(danhSachSV, soLuongSV);
                break;
            case 7:
                timKiemSVTheoMa(danhSachSV, soLuongSV);
                break;
            case 8:
                printf("\nChuong trinh ket thuc.\n");
                return 0;
            default:
                printf("\nVui long nhap tu 1 den 8.\n");
                break;
        }
    } while (1);

    return 0;
}
