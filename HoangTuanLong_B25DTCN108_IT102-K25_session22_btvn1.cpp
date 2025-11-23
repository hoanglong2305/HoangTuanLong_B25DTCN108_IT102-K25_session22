#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct Student{
	char name[50];
	int age;
	float grade;
};

void addStudent(struct Student studentList[], int *current_size){
	int n;
	
	printf("Nhap so luong hoc sinh can nhap: ", 100 - *current_size);
	if (scanf("%d", &n) != 1) {
		while (getchar() != '\n');
		printf("Loi nhap so luong. Quay lai Menu.\n");
		return;
	}
	getchar();
	
	for(int i = 0; i < n; i++){
		printf("--- Thong tin hoc sinh thu %d ---\n", *current_size + i + 1);
		
		printf("Ten hoc sinh: ");
		fgets(studentList[*current_size + i].name, sizeof(studentList[*current_size + i].name), stdin);
		studentList[*current_size + i].name[strcspn(studentList[*current_size + i].name, "\n")] = '\0';
		
		printf("Tuoi: ");
		scanf("%d", &studentList[*current_size + i].age);
		getchar();
		
		printf("Diem trung binh: ");
		scanf("%f", &studentList[*current_size + i].grade);
		getchar();
	}	
	
	*current_size += n;
}


void displayStudents(const struct Student studentList[], int current_size){
	printf("\n_________________THONG TIN HOC SINH____________________\n");
	if (current_size == 0) {
		printf("Chua co thong tin hoc sinh nao duoc nhap.\n");
	} else {
		for(int i = 0; i < current_size; i++){
			printf("STT: %d | Ten: %s | Tuoi: %d | Diem trung binh: %.2f\n",
                i + 1, studentList[i].name, studentList[i].age, studentList[i].grade);
		}
	}
}

void calculateAverage(const struct Student studentList[], int current_size){
	if (current_size == 0) {
		printf("Chua co thong tin hoc sinh, khong the tinh diem trung binh.\n");
		return;
	}
	
	float totalGrade = 0.0;
	for (int i = 0; i < current_size; i++) {
		totalGrade += studentList[i].grade;
	}
	
	float average = totalGrade / current_size;
	printf("Diem trung binh cua tat ca %d hoc sinh la: %.2f\n", current_size, average);
}

int main(){
	struct Student studentList[100];
	int choice = 0;
	int current_size = 0; 
	
	do{
		printf("\n******MENU*******");
		printf("\n1.Nhap thong tin hoc sinh");
		printf("\n2.Hien thi thong tin hoc sinh");
		printf("\n3.Tinh diem trung binh cua tat ca hoc sinh");
		printf("\n4.Thoat");
		printf("\nLua chon cua ban: ");
		
		if (scanf("%d", &choice) != 1) {
			choice = 0;
		}
		while (getchar() != '\n');
		
		switch(choice){
			case 1:
				addStudent(studentList, &current_size);
				break;
				
			case 2:
				displayStudents(studentList, current_size);
				break;
				
			case 3:
				calculateAverage(studentList, current_size);
				break;
				
			case 4:
				printf("Chuong trinh ket thuc\n");
				return 0; 
				
			default:
				printf("Vui long chi nhap tu 1 den 4\n");
				break;
		}
	}while(1);
}
