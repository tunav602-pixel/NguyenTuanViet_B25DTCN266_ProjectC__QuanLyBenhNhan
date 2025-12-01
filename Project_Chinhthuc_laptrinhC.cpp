#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PATIENTS 100
#define MAX_RECORDS 500

typedef struct {
    char cardId[20];
    char name[50];
    char phone[15];
    int visitDays;
    float debt;
} Patient;

typedef struct {
	char cardId[20];
	char date[15];
	char month[15];
	char year[15];
	char status[50]; // trang thai kham
}Record;

Record records[MAX_RECORDS];
int totalRecords = 0;

Patient patients[MAX_PATIENTS];
int totalPatients = 0;

int isCardIdExist(char id[]){
    for(int i = 0; i < totalPatients; i++){
        if(strcmp(patients[i].cardId, id) == 0){
            return 1;
        }
    }
    return 0;
}
void toLowerCase(char s[]) {
    for(int i = 0; s[i]; i++)
        s[i] = tolower(s[i]); // tolower dùng để chuyển từ chữ hoa thành chữ thường
}

int findPatientIndex(char id[]){
    for(int i = 0; i < totalPatients; i++){
        if(strcmp(patients[i].cardId, id) == 0){
            return i;
        }
    }
    return -1;
}
void seedPatients() {
    Patient sample[8] = {
        {"BN001", "Nguyen Van A", "0912345678", 2, 150000},
        {"BN002", "Tran Thi B",  "0987654321", 1,  50000},
        {"BN003", "Le Van C",    "0901122334", 3, 300000},
        {"BN004", "Pham Thi D",  "0934567890", 0, 100000},
        {"BN005", "Hoang Van E", "0978123456", 4, 250000},
        {"BN006", "Vo Thi F",    "0965231478", 1,  75000},
        {"BN007", "Do Van G",    "0923456789", 2, 120000},
        {"BN008", "Bui Thi H",   "0945678901", 5, 500000}
    };

    for (int i = 0; i < 8; i++) {
        patients[totalPatients++] = sample[i];
    }
}

void addPatient(){ // addPatients
    if(totalPatients >= MAX_PATIENTS){
        printf("Danh sach day!\n");
        return;
    }

    Patient newPatient;

    do {
        printf("Nhap cardId: ");
        fgets(newPatient.cardId, sizeof(newPatient.cardId), stdin);
        newPatient.cardId[strcspn(newPatient.cardId, "\n")] = '\0';

        if(strlen(newPatient.cardId) == 0){
            printf("cardId khong duoc rong!\n");
        } else if(isCardIdExist(newPatient.cardId)){
            printf("cardId da ton tai!\n");
        }
    } while(strlen(newPatient.cardId) == 0 || isCardIdExist(newPatient.cardId));

    do {
        printf("Nhap ten benh nhan: ");
        fgets(newPatient.name, sizeof(newPatient.name), stdin);
        newPatient.name[strcspn(newPatient.name, "\n")] = 0;

        if(strlen(newPatient.name) == 0){
            printf("Ten khong duoc rong!\n");
        }
    } while(strlen(newPatient.name) == 0);

    int validPhone = 0;// Tha co check sđt
    do {
    	//  sđt cco 3 truong hop 
    	// hop le - bo trong - co chu
    	// hopl e la chi co so
        printf("Nhap so dien thoai: ");
        fgets(newPatient.phone, sizeof(newPatient.phone), stdin);
        newPatient.phone[strcspn(newPatient.phone, "\n")] = '\0';

        validPhone = 1;
        
        if(strlen(newPatient.phone) == 0){
            printf("Phone khong duoc rong!\n");
            validPhone = 0;
        }
        if(strlen(newPatient.phone) < 9 || strlen(newPatient.phone) > 10){
            printf("phoneNumber phai co 9-10 so!\n");
            validPhone = 0;
        }

        for(int i = 0; i < strlen(newPatient.phone); i++){
        	// ta su dung ham isdigit() co trong thu vien <ctype.h> đe check có phai so hay khong
        	// isdigit co the nhan dien so tu 0 - 9. Neu dung tra ve  1 con !isdigit khong dung tra ve  0
            if(!isdigit(newPatient.phone[i])){
                printf("Phone chi duoc chua so!\n");
                validPhone = 0;
                break;
            }
        }
    } while(validPhone == 0);

    do {
        printf("Nhap debt (cong no): ");
        scanf("%f", &newPatient.debt);
        getchar();// xoa \n
        if(newPatient.debt <= 0){
            printf("Cong no phai > 0!\n");
        }
    } while(newPatient.debt <= 0);

    newPatient.visitDays = 0;
    patients[totalPatients++] = newPatient;

    printf("Tiep nhan benh nhan thanh cong!\n");
}

// update patient's information
void updatePatient(){
    char id[20];
    
    printf("Nhap cardId can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int idx = findPatientIndex(id);

    if(idx == -1){
        printf("Khong tim thay benh nhan!\n");
        return;
    }
    printf("\n--- Thong tin cu ---\n");
    printf("CardId    : %s\n", patients[idx].cardId);
    printf("Name      : %s\n", patients[idx].name);
    printf("Phone     : %s\n", patients[idx].phone);
    printf("VisitDays : %d\n", patients[idx].visitDays);
    printf("Debt (cong no)     : %.3f\n", patients[idx].debt);
    printf("----------------------\n\n");
    do {
    	printf("Nhap cardId moi: ");
    	fgets(patients[idx].cardId , sizeof(patients[idx].cardId),stdin);
    	patients[idx].cardId[strcspn(patients[idx].cardId,"\n")] = '\0';
        printf("Nhap ten moi: ");
        fgets(patients[idx].name, sizeof(patients[idx].name), stdin);
        patients[idx].name[strcspn(patients[idx].name, "\n")] = '\0';

        if(strlen(patients[idx].name) == 0){
            printf("Vui long nhap ten!\n");
        }
    } while(strlen(patients[idx].name) == 0);

    int validPhone = 0;
    do {
        printf("Nhap so dien thoai moi: ");
        fgets(patients[idx].phone, sizeof(patients[idx].phone), stdin);
        patients[idx].phone[strcspn(patients[idx].phone, "\n")] = '\0';

        validPhone = 1;
        if(strlen(patients[idx].phone) == 0){
            printf("phoneNumber khong duoc de trong!\n");
            validPhone = 0;
        }
        if(strlen(patients[idx].phone) < 9 || strlen(patients[idx].phone) > 10){
            printf("phoneNumber phai co do dai 9-10 so!\n");
            validPhone = 0;
        }

        for(int i = 0; i < strlen(patients[idx].phone); i++){
            if(!isdigit(patients[idx].phone[i])){
                printf("Phone chi duoc chua so!\n");
                validPhone = 0;
                break;
            }
        }
    } while(!validPhone);

    do {
        printf("Nhap debt moi (>0): ");
        scanf("%.3f", &patients[idx].debt);
        getchar();
        if(patients[idx].debt <= 0){
            printf("Debt phai > 0!\n");
        }
    } while(patients[idx].debt <= 0);

    printf("Cap nhat thanh cong!\n");
}
// Xuat vien
void dischargePatient(){
    if(totalPatients == 0){
        printf("Danh sach benh nhan trong!\n");
        return;
    }

    char id[20];
    printf("Nhap cardId benh nhan: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int idx = findPatientIndex(id);
    if(idx == -1){
        printf("Khong tim thay benh nhan co cardId '%s'!\n", id);
        return;
    }
    if(patients[idx].debt > 0){
        printf("\nChua the xuat vien!\n");
        printf("Benh nhan con no: %.2f\n", patients[idx].debt);
        printf("Vui long thanh toan cong no truoc khi xuat vien.\n");
        return;
    }
    printf("\nBenh nhan hop le de xuat vien.\n");
    printf("Dang thuc hien xuat vien...\n");

    for(int i = idx; i < totalPatients - 1; i++){
        patients[i] = patients[i + 1];
    }
    totalPatients--;

    printf("Xuat vien thanh cong!\n");
}
// xuat va hien thi danh sach benh nhan

void displayPatientsPaged() {
    if (totalPatients == 0) {
        printf("Danh sach benh nhan trong!\n");
        return;
    }

    int limit = 2; //1 trang co bao nhieu benh nhan
    int page = 1;    // trang dauu
    int maxPage = (totalPatients + limit - 1) / limit;
    char cmd;

    while (1) {
    	system("cls");
        int start = (page - 1)*limit;
        int end = start + limit;
        if (end > totalPatients) end = totalPatients;

        printf("\n====== Danh sach benh nhan (Trang %d / %d) ======\n", page, maxPage);
        printf("--------------------------------------------------------------------------\n");
        printf("| %-10s | %-20s | %-15s | %-5s | %-10s |\n", 
               "CardID", "Name", "Phone", "Visit", "Debt");
        printf("--------------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            printf("| %-10s | %-20s | %-15s | %-5d | %-10.2f |\n",
                patients[i].cardId,
                patients[i].name,
                patients[i].phone,
                patients[i].visitDays,
                patients[i].debt
            );
        }
        printf("--------------------------------------------------------------------------\n");

        printf("\nNhap lenh: (n = trangTiep, p = trangTruoc, q = Thoat): ");
        scanf(" %c", &cmd);
        getchar();

        if (cmd == 'n' || cmd =='N') {
            if (page < maxPage)
			 page++;
            else printf("Ban dang o trang cuoi!\n");
        }
        else if (cmd == 'p'|| cmd =='P') {
            if (page > 1) 
			page--;
            else printf("Ban dang o trang dau!\n");
        }
        else if (cmd == 'q' || cmd == 'Q') {
            break;
		}
        else {
            printf("Lenh khong hop le!\n");
        }
    }
}
//F05: Tuong tu phuong phap tim kiem phan tu lineary search nhung la dang yeu cau tim kiem theo dang chuoi ki tu
void searchPatient(){
    if(totalPatients == 0){
        printf("Danh sach rong!\n");
        return;
    }

    char keyword[50];
    printf("Nhap ten muon tim: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    if(strlen(keyword) == 0){
        printf("Tu khoa khong duoc de trong!\n");
        return;
    }
    char keywordLower[50];
    strcpy(keywordLower, keyword);
    toLowerCase(keywordLower);
    int found = 0;
    printf("\n=== Ket qua tim kiem ===\n");
    for(int i = 0; i < totalPatients; i++){
        char nameLower[50];
        strcpy(nameLower, patients[i].name);
        toLowerCase(nameLower);
        if(strstr(nameLower, keywordLower) != NULL){
            found = 1;
            printf("\nCardId    : %s", patients[i].cardId);
            printf("\nName      : %s", patients[i].name);
            printf("\nPhone     : %s", patients[i].phone);
            printf("\nVisitDays : %d", patients[i].visitDays);
            printf("\nDebt      : %.2f\n", patients[i].debt);
        }
    }

    if(!found){
        printf("\nKhong tim thay ket qua!\n");
    }
}
// bubble sort
void sortPatients(){
    if(totalPatients == 0){
        printf("Danh sach rong, khong the sap xep!\n");
        return;
    }

    int choice;
    printf("\nSap xep theo debt:\n");
    printf("1. Tang dan\n");
    printf("2. Giam dan\n");
    printf("Chon: ");
    scanf("%d", &choice);
    getchar();

    for(int i = 0; i < totalPatients - 1; i++){
        for(int j = i + 1; j < totalPatients; j++){
            int condition = 0;
            if(choice == 1){ 
                //Tang
                condition = (patients[i].debt > patients[j].debt);
            }
            else if(choice == 2){
                //Giam
                condition = (patients[i].debt < patients[j].debt);
            }
            else {
                printf("Lua chon khong hop le!\n");
                return;
            }
            if(condition){
                Patient temp = patients[i];
                patients[i] = patients[j];
                patients[j] = temp;
            }
        }
    }

    printf("\nSap xep thanh cong!\n");
}
    int isRecordExist(char id[] ,char date[]){
    	for(int i = 0 ; i < totalRecords ; i++){
    	if(strcmp(records[i].cardId, id) == 0 &&
           strcmp(records[i].date, date) == 0){
			return 1;
		}
	}
	return 0;
}

void addRecord(){
	char id[20];
	printf("Nhap cardId cua benh nhan: ");
	fgets(id,sizeof(id), stdin);
	id[strcspn(id , "\n")] = '\0';
	
	int idx = findPatientIndex(id);
	if(idx == -1 ){
		printf("Khong tim thay benh nhan");
		return;
	}
	
	Record newRecord;
	
//ngay nhap kham // bo sung them dieu kien ngay khong vuot qua hien tai va nhưng ngay k co that
	do{
	printf("Nhap ngay kham ");
	fgets(newRecord.date,sizeof(newRecord.date), stdin);
	newRecord.date[strcspn(newRecord.date , "\n")] = '\0';
	
	printf("Nhap thang kham: ");
	fgets(newRecord.month,sizeof(newRecord.month), stdin);
	newRecord.month[strcspn(newRecord.month,"\n")] = '\0';
	
	printf("Nhap nam: ");
	fgets(newRecord.year,sizeof(newRecord.year), stdin);
	newRecord.year[strcspn(newRecord.year,"\n")] = '\0';
	if(strlen(newRecord.date) == 0){
		printf("khong duoc bo trong ngay");
		continue;
	}
	int day = atoi(newRecord.date);
	int month = atoi(newRecord.month);
	int year = atoi(newRecord.year);
	
	if(day < 1){
		printf("Ngay khong hop le.\n");
		continue;
	}
	if(month < 1 || month > 12){
		printf("Thang khong hop le.\n");
		continue;
	}
	if(year < 1900){
		printf("Nam k hop le.\n");
		continue;
	}
	
	int maxDay;
	if(month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12){
		maxDay = 31;
	} else if( month == 4 || month == 6 || month == 9 || month == 11){
		maxDay = 30;
	}else{
		int checkNam = (year % 4 == 0 && year % 100 !=0) || (year % 400 ==0);
		maxDay = checkNam ? 29 : 28;
	}
	if(day > maxDay){
		printf("Ngay thang khong hop le.\n");
		continue;
	}
	
	if(isRecordExist (id , newRecord.date)){
		printf("Benh nhan dang co lich kham hom nay");
		return;
	}
	for(int i = 0 ; i <totalRecords; i++){
		if(strcmp(records[i].cardId, id) == 0){
			int newDay = atoi(records[i].date);
			int newMonth = atoi(records[i].month);
			int newYear = atoi(records[i].year);
			
			if(newYear > year || (newYear > year && newMonth > month && newDay > day)){
				printf("ban dang co lich kham vao ngay %02d thang %02d nam %04d ", newDay , newMonth , newYear);
			}
		}
	}
	
	break;
	}while(1);
	printf("Nhap trang thai kham:");
	fgets(newRecord.status,sizeof(newRecord.status),stdin);
	newRecord.status[strcspn(newRecord.status,"\n")] = '\0';


    if(strcmp(newRecord.status, "Tai kham") == 0){
    float extraDebt;
    do {
        printf("Nhap so tien cong no cho lan tai kham: ");
        scanf("%f", &extraDebt);
        getchar();
        if(extraDebt <= 0){
            printf("So tien phai > 0. Vui long nhap lai!\n");
        }
    } while(extraDebt <= 0);

    patients[idx].debt += extraDebt;
    printf("Da tang cong no %.2f do benh nhan tai kham.\n", extraDebt);
}

	
	strcpy(newRecord.cardId, id);
	
	patients[idx].visitDays++;
	records[totalRecords++] = newRecord;
	printf("Kham benh thanh cong\n");
	}
	
	void showRecordHistory(){
		char id[20];
		printf("Nhap cardId: ");
		fgets(id,sizeof(id),stdin);
		id[strcspn(id,"\n")] = '\0';
		
		int idx = findPatientIndex(id);
		if(idx == -1){
	      printf("Khong tim thay benh nhan");
	      return;
		}
		int found =  0 ;
		printf("\n===Lich su kham benh cua %s===\n",patients[idx].name);
		for(int i = 0; i<totalRecords ; i++){
			if(strcmp(records[i].cardId,id) == 0){
				found = 1;
				printf("Thoi gian kham: %s/%s/%s\n",records[i].date,records[i].month,records[i].year);
				printf("Trang thai:%s\n",records[i].status);
				printf("---------------------------------\n");
				
			}
		}
	}
	
int main(){
    int choice;

    while(1){
        printf("\n=== Menu ===\n");
        printf("1. Tiep nhan benh nhan\n");
        printf("2. Cap nhat thong tin\n");
        printf("3. Xuat vien\n");
        printf("4. Hien thi danh sach benh nhan\n");
        printf("5. Tim kiem benh nhan\n");
        printf("6. Sap xep benh nhan theo cong no\n");
        printf("7. Ghi nhan kham benh\n");
        printf("8. Xem lich su kham benh\n");
        printf("9. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar();

        switch(choice){
            case 1:
            	system("cls");
            	seedPatients();
                addPatient();
                break;
            case 2:
            	system("cls");
                updatePatient();
                break;
            case 3:
            	system("cls");
            	dischargePatient();
            	break;
            case 4:
            	system("cls");
                displayPatientsPaged();
                break;
            case 5:
            	searchPatient();
            	break;
            case 6:
            	system("cls");
            	sortPatients();
            	break;
            case 7:
            	system("cls");
            	addRecord();
            	break;
            case 8:
            	system("cls");
            	showRecordHistory();
                break;
            case 9:
            	system("cls");
                printf("Thoat chuong trinh.\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
}
    return 0;}
