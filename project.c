#include <stdio.h>
#include <string.h> 
#include <stdlib.h>
#include <ctype.h> 
#include <time.h>

#define RESET "\x1b[0m"
#define BLACK "\x1b[30m"
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN "\x1b[36m"
#define WHITE "\x1b[37m"

#define BRIGHT_BLACK "\x1b[90m"
#define BRIGHT_RED "\x1b[91m"
#define BRIGHT_GREEN "\x1b[92m"
#define BRIGHT_YELLOW "\x1b[93m"
#define BRIGHT_BLUE "\x1b[94m"
#define BRIGHT_MAGENTA "\x1b[95m"
#define BRIGHT_CYAN "\x1b[96m"
#define BRIGHT_WHITE "\x1b[97m"
struct Account {
    char accountId[20];
    char fullName[50];
    char phone[50];
    double balance;
    int status;
};
struct Transaction{
    char transId[20];
    char senderId[20];
    char receiverId[20];
    double amount;
    char type[10];
    char date[20];

};
void createNewAccount(struct Account accounts[],int *n);
void editAccountInfo(struct Account accounts[],int n);
void lockAccount(struct Account accounts[],int n); 
void searchAccount(struct Account accounts[],int n);
void showAccount(struct Account accounts[],int n);
void sortAccount(struct Account accounts[],int n); 
void transferMoney(struct Account accounts[],struct Transaction trnsactions[] ,int *m,int n); 
void showTransactionHistory(struct Account accounts[], struct Transaction transactions[], int n, int m) ;
int main (){
    struct Account accounts[1000]={
    	{"1","Nguyen Van A","0987456123",1000000,1},
    	{"2","Nguyen Van B","0987456124",2000000,1},
    	{"3","Nguyen Van C","0987456125",5000000,1},
    	{"4","Nguyen Van D","0987456126",3000000,1},
    	{"5","Nguyen Van E","0987456127",2500000,1},
    	{"6","Nguyen Van F","0987456128",4000000,1},
    	{"7","Nguyen Van G","0987456129",9000000,1},
    	{"8","Nguyen Van H","0987456120",10000000,1},
    	{"9","Nguyen Van J","0987456121",6000000,1},
    	{"10","Nguyen Van K","0987456122",7000000,1},

	};
    struct Transaction transactions[1000];
    char input[20];
    int choice;
    int n=10;
    int m=0;
    do {
        printf(BRIGHT_CYAN"\n+---Chuong trinh quan ly tai khoan ngan hang--+\n");
        printf("| %-43s |\n","------------------MENU---------------------");
        printf("| %-43s |\n", "1. Them tai khoan moi");
        printf("| %-43s |\n", "2. Cap nhat thong tin tai khoan");
        printf("| %-43s |\n", "3. Quan ly trang thai tai khoan");
        printf("| %-43s |\n", "4. Tra cuu tai khoan");
        printf("| %-43s |\n", "5. Danh sach tai khoan");
        printf("| %-43s |\n", "6. Sap xep danh sach tai khoan");
        printf("| %-43s |\n", "7. Giao dich chuyen khoan");
        printf("| %-43s |\n", "8. Lich su giao dich");
        printf("| %-43s |\n", "9. Thoat");
        printf("+---------------------------------------------+\n"RESET);
        printf(BRIGHT_YELLOW"--------------------###------------------------\n"RESET);
        fflush(stdin); 
        printf("->> Moi ban nhap chuc nang : ");
        fgets(input,20,stdin);
        input[strcspn(input,"\n")]='\0';
        if (strlen(input)==0){
        	printf (RED"\nKhong duoc nhap rong!!!\nVui long nhap lai."RESET);
        	continue;
		}
		choice=atoi(input); // chuyen doi chuoi sang so
        switch (choice) {
            case 1: {
                createNewAccount(accounts,&n);
                break;
            }
            case 2: {
                editAccountInfo(accounts, n);
                break;
            }
            case 3: {
                lockAccount( accounts,n); 
                break;
            }
            case 4: {
                searchAccount(accounts,n);
                break;
            }
            case 5: {
                showAccount( accounts, n);
                break;
            }
            case 6: {
                sortAccount(accounts, n);
                break;
            }
            case 7: {
                transferMoney(accounts,transactions,&m,n); 
                break;
            }
            case 8: {
			    showTransactionHistory(accounts, transactions, n,m); 
                break;
            }
            case 9: {
                printf(BRIGHT_GREEN"Thoat chuong trinh!!!"RESET);
                break;
            }
            default:
                printf(BRIGHT_RED"Lua chon khong hop le!"RESET);       
       }
	} while (choice!=9);
} 

int checkId(struct Account accounts[],int n, char findId[]){
	for (int i=0;i<n;i++){
		if (strcmp(accounts[i].accountId,findId)==0){
			return 1; 
		} 
	} 
	return 0; 
} 

int checkPhone(struct Account accounts[],int n,char findPhone[]){
		for (int i=0;i<n;i++){	
		   if(strcmp(accounts[i].phone,findPhone) == 0){
		   return 1;
		}
        }
        return 0;
}

int checkPhoneNumber(char phone[]) {
	for (int i=0;i<10;i++){
		if(phone[i]<'0'||phone[i]>'9'){
			return 0; 
		} 
	} 
	return 1; 
}

void createNewAccount(struct Account accounts[],int *n) {
	system("cls");

    if (*n>=1000) {
            printf (YELLOW"Danh sach day,khong the them!"RESET);
            return;
}
    printf("%s--Nhap thong tin tai khoan thu %d--\n%s",BRIGHT_YELLOW,*n+1,RESET);
    while(1){
    	
    printf ("Nhap ma tai khoan: ");
    fgets(accounts[*n].accountId,20,stdin);
    accounts[*n].accountId[strcspn(accounts[*n].accountId," \n")] = '\0';
    
    if (strlen(accounts[*n].accountId)==0){
    	printf (BRIGHT_RED"Ma tai khoan khong duoc de rong!!!\n"RESET);
    	continue;
	}
	if (checkId(accounts,*n,accounts[*n].accountId)==1){
		printf (BRIGHT_RED"ID da ton tai!\n"RESET);
		printf ("Vui long nhap ID khac.\n");
		continue; 
	} 	
	break; 
 }  
    while(1){
    printf ("Nhap ten tai khoan: ");
    fgets(accounts[*n].fullName,50,stdin);
    accounts[*n].fullName[strcspn(accounts[*n].fullName,"\n")] = '\0';
    
    if (strlen(accounts[*n].fullName)==0){
    	printf (BRIGHT_RED"Ten tai khoan khong duoc de rong!!!\n"RESET);
    	continue;
	}
	break; 
}
    while(1){
    fflush(stdin);	
    printf ("Nhap so dien thoai: ");
    fgets(accounts[*n].phone,15,stdin);
    accounts[*n].phone[strcspn(accounts[*n].phone,"\n")]='\0';
    
    if (strlen(accounts[*n].phone)==0){
    	printf (BRIGHT_RED"So dien thoai khong duoc de rong!!!\n"RESET);
    	continue;
	}
	if (strlen(accounts[*n].phone)!=10){
		printf (BRIGHT_RED"So dien thoai phai du 10 so!!!\n"RESET);
		continue; 
	}
	 if(checkPhone(accounts,*n,accounts[*n].phone)==1){
    	printf (BRIGHT_RED"So dien thoai da ton tai!\nVui long nhap so dien thoai khac!\n"RESET);
    	continue;
	}
	
	if(checkPhoneNumber(accounts[*n].phone)==0){
		printf(BRIGHT_RED"So dien thoai khong duoc chua chu cai!!\n"RESET);
		continue; 
	} 
   
	break; 
}
    accounts[*n].status=1; 
    accounts[*n].balance=0;
	(*n)++;
	printf (BRIGHT_GREEN"Them thanh cong tai khoan!!!\n"RESET); 
}

void editAccountInfo(struct Account accounts[],int n) {
    system("cls");
    char findId[20];
    printf ("Nhap ID tai khoan can chinh sua: " );
    fgets(findId,20,stdin);
    findId[strcspn(findId,"\n")]='\0';
    if(strlen(findId)==0){
    	printf (BRIGHT_RED"Khong duoc nhap ID rong!!!"RESET);
    	return;
	}
   
    int pos=-1;
    for (int i=0;i<n;i++){
    	if (strcmp(accounts[i].accountId,findId)==0){
    		pos=i;
    		break;
		}
	}
	if (pos==-1){
		printf (BRIGHT_RED"Khong tim thay tai khoan!!!\n"RESET);
		return;
	}
	
	printf (BRIGHT_CYAN"----Thong tin tai khoan---\n");
	printf("+--------------+---------------------------+-------------+----------------------+------------+\n"); 
	printf ("%-15s| %-25s | %-12s| %-20s | %-10s |\n","ID","NAME","SDT","BALANCE","STATUS");
	printf("+--------------+---------------------------+-------------+----------------------+------------+\n"); 
	printf ("%-15s| %-25s | %-12s| %-20.2lf | %-10d |\n"
			,accounts[pos].accountId,accounts[pos].fullName,accounts[pos].phone,accounts[pos].balance,accounts[pos].status);
	printf("+--------------+---------------------------+-------------+----------------------+------------+\n"RESET); 
	
	printf (BRIGHT_YELLOW"---Chinh sua thong tin tai khoan---\n"RESET);
	  
	int count1=0,count2=0;
	while(1){
	char newName[50]; 
    printf ("Nhap ten tai khoan moi(nhap Enter de giu nguyen) : ");
    fgets(newName,50,stdin);
    newName[strcspn(newName,"\n")] = '\0';
    
    if (strlen(newName)==0){
    	strcpy(newName,accounts[pos].fullName); 
    	count1=1;
	}

	strcpy(accounts[pos].fullName,newName); 
	break; 
}
	
    while(1){
    fflush(stdin);	
    char newPhone[15];	
    printf ("Nhap so dien thoai moi(nhap Enter de giu nguyen) : ");
    fgets(newPhone,15,stdin);
    newPhone[strcspn(newPhone,"\n")]='\0';
    
    if (strlen(newPhone)==0){
    	count2=1;
    	break;
	}
	
	if (strlen(newPhone)!=10){
		printf (BRIGHT_RED"So dien thoai phai du 10 so!!!\n"RESET);
		continue; 
	}
	if (checkPhoneNumber(newPhone)==0) {
    printf(BRIGHT_RED"So dien thoai khong duoc chua chu cai!!!\n"RESET);
    continue;
}
	int flag=0; 
	for (int i=0;i<n;i++){
		if(strcmp(accounts[i].phone,newPhone) == 0){
			printf (BRIGHT_RED"So dien thoai da ton tai!\nVui long nhap lai\n"RESET);
			flag=1; 
            break;
		}
		if (strlen(newPhone)!=10){
		printf (BRIGHT_RED"So dien thoai phai du 10 so!!!\n"RESET);
		continue; 
	    } 
	    if (checkPhoneNumber(newPhone)==0) {
        printf(BRIGHT_RED"So dien thoai khong duoc chua chu cai!!!\n"RESET);
        continue;
}
    }
    
    if (flag==1){
    	continue; 
	    }
		
	strcpy(accounts[pos].phone,newPhone);	 
	break; 
}
    
   if(count1==1&&count2==1){
   	    printf (BRIGHT_YELLOW"\nTai khoan duoc giu nguyen!!!\n"RESET);
   	    return;
   }
    
    printf (BRIGHT_GREEN"Chinh sua thong tin thanh cong!!!"RESET);
    
}

void lockAccount(struct Account accounts[],int n){
    system("cls");
    char findId[20];
    printf ("Nhap ID tai khoan can khoa: " );
    fgets(findId,20,stdin);
    findId[strcspn(findId,"\n")]='\0';
    if(strlen(findId)==0){
    	printf (BRIGHT_RED"Khong duoc nhap ID rong!!!"RESET);
    	return;
	}
    
    int pos=-1;
    for (int i=0;i<n;i++){
    	if (strcmp(accounts[i].accountId,findId)==0){
    		pos=i;
    		break;
		}
	}
	if (pos==-1){
		printf (BRIGHT_RED"Khong tim thay tai khoan!!!\n"RESET);
		return;
	}
		
	printf(BRIGHT_YELLOW"---Thong tin tai khoan can khoa---\n"RESET)  ;
	printf (BRIGHT_CYAN"%-15s| %-25s | %-12s| %-15s | %-10s |\n","ID","NAME","SDT","BALANCE","STATUS");
    printf ("%-15s| %-25s | %-12s| %-15.2lf | %-10s |\n"RESET,
	accounts[pos].accountId,accounts[pos].fullName,accounts[pos].phone,accounts[pos].balance,accounts[pos].status == 1 ? "Hoat dong" : "Khoa");
	
	char ch[10];
	int check; 
	printf ("Xac nhan khoa tai khoan(Y/N): "); 
    fgets(ch,10,stdin);
    ch[strcspn(ch,"\n")]='\0';
    fflush(stdin);
    
	if (strcasecmp(ch,"y")==0 ){  // so sannh khong phan biet hoa thuong
	    accounts[pos].status= 0;
        printf (BRIGHT_GREEN"Khoa tai khoan thanh cong!!!\n"RESET); 
	} else{
		printf (BRIGHT_RED"Huy thao tac khoa tai khoan!!!\n"RESET); 
	}	
}

void searchAccount(struct Account accounts[],int n){ 
    system("cls");
    char keyWord[20];
    
    while(1){
    printf ("Nhap ten hoac ID tai khoan can tim kiem: " );
    fgets(keyWord,20,stdin);
    keyWord[strcspn(keyWord,"\n")]='\0';
    if (strlen(keyWord)==0){
    	printf (BRIGHT_RED"Khong duoc nhap rong!!!\n"RESET);
    	continue;
	}
	break;
}
    printf(BRIGHT_YELLOW"-----Thong tin sinh vien can tim---\n"RESET); 
    printf (BRIGHT_YELLOW"%-15s| %-25s | %-12s| %-20s | %-10s |\n"RESET,"ID","NAME","SDT","BALANCE","STATUS");
    int pos=-1;
    for (int i=0;i<n;i++){
    	if ((strstr(accounts[i].fullName,keyWord)!=NULL)||(strstr(accounts[i].accountId,keyWord)!=NULL)){
		    printf (BRIGHT_CYAN"%-15s| %-25s | %-12s| %-20.2lf | %-10d |\n"RESET,accounts[i].accountId,accounts[i].fullName,accounts[i].phone,accounts[i].balance,accounts[i].status);
    		pos=1;
		}
	}
	
	if (pos==-1){
		printf (BRIGHT_RED"Khong tim thay tai khoan!!!\n"RESET);
		return;
	}		
}

void showAccount(struct Account accounts[],int n){
	int pageNumber=1;
	char input1[50];
	int pageSize=10;
	char ch[10]; 
	int kq= n / pageSize;
	int totalPage;
	if(n%pageSize==0){
		totalPage = kq; 
	} else{
		totalPage= kq+1; 
	} 
	
	do{
		printf ("Chon so trang can hien thi 1-->%d : ",totalPage);
		 fgets(input1,10,stdin);
	    input1[strcspn(input1,"\n")] ='\0';
	    
		if (strlen(input1)==0){
			printf (BRIGHT_RED"Khong duoc nhap so trang rong!!!\n"RESET);
			continue;
		}

		pageNumber= atoi(input1);
		
		if (pageNumber>totalPage||pageNumber<=0){
			printf (BRIGHT_RED"Khong ton tai trang %d\n"RESET,pageNumber);
			printf("Vui long nhap lai so trang.");
			continue; 
		} 
		
		int start=(pageNumber-1)*pageSize;
		int end =start+pageSize;
		printf (BRIGHT_YELLOW"----Trang so %d/%d----\n"RESET,pageNumber,totalPage);
		
	    printf(BRIGHT_CYAN"---Thong tin tai khoan---\n")  ;
	    printf("+--------------+---------------------------+-------------+----------------------+------------+\n"); 
	    printf ("%-15s| %-25s | %-12s| %-20s | %-10s |\n","ID","NAME","SDT","BALANCE","STATUS");
	    printf("+--------------+---------------------------+-------------+----------------------+------------+\n"); 
        for (int i=start;i<end&&i<n;i++){
            printf ("%-15s| %-25s | %-12s| %-20.2lf | %-10s |\n"
			,accounts[i].accountId,accounts[i].fullName,accounts[i].phone,accounts[i].balance,accounts[i].status == 1 ? "Hoat dong" : "Khoa");
		}
	    printf("+--------------+---------------------------+-------------+----------------------+------------+\n"RESET); 
        fflush(stdin); 
        while(1){
		printf ("Ban co muon tiep tuc xem khong ?\n");
		printf("Nhap (1) de tiep tuc.\n");
		printf ("Nhap bat ki de thoat chuc nang.\n");
		fgets(ch,sizeof(ch),stdin);
		ch[strcspn(ch,"\n")]='\0'; 
		
		if (strlen(ch)==0){
			printf(BRIGHT_RED"Khong duoc nhap rong!!!\n"RESET);
			continue;
		}
		break;
        }
		int check;
		check=atoi(ch);
	    if (check==1){
	    	continue; 
		} else{
			printf (BRIGHT_GREEN"Thoat chuc nang hien thi!!!"RESET); 
			return ; 
		} 

	} while(1); 
	
} 

void sortAccount(struct Account accounts[],int n){
      system("cls");
	  char input2[20]; 
	  int chon;

    do {
    	fflush(stdin);
	  	printf (BRIGHT_WHITE"1.Sap xep theo so du giam dan\n");
	  	printf ("2.Sap xep theo ten\n"RESET);
	  	printf ("Nhap lua chon cua ban: ");	
		fgets(input2,20,stdin);
        input2[strcspn(input2,"\n")]='\0';
        
        if (strlen(input2)==0){
        	printf (BRIGHT_RED"\nKhong duoc nhap rong!!!\n"RESET);
        	printf ("Vui long nhap lai:\n");
        	continue;
		} 
		 chon = atoi(input2); // chuyen doi chuoi sang so
		 
	    if (chon == 1){
	    	for (int i=0;i<n-1;i++){
	    		for (int j=0;j<n-i-1;j++){
	    			if(accounts[j].balance<accounts[j+1].balance){
	    			struct Account temp=accounts[j];
					accounts[j]=accounts[j+1];
					accounts[j+1]=temp;	
					}
				}
			}
			printf (BRIGHT_GREEN"Sap xep thanh cong!!!\n"RESET); 
			while(1){
			printf ("Ban co muon hien thi danh sach sau khi sap xep khong?\n");
			printf ("Nhap (1) de hien thi\nNhap bat ki de thoat\n");
			printf ("Lua chon cua ban: "); 
			char luaChon[20];
			fgets(luaChon,20,stdin);
            luaChon[strcspn(luaChon,"\n")]='\0';
        
            if (strlen(luaChon)==0){
            printf (BRIGHT_RED"\nKhong duoc nhap rong!!!\n"RESET);
        	printf ("Vui long nhap lai:\n");        
			continue; 
			}
			int ch ;
			ch=atoi(luaChon); 
			if (ch==1) {
				showAccount(accounts,n); 
			} else{
				printf (BRIGHT_GREEN"Thoat chuc nang!!!\n"RESET); 
				return; 
			} 
			return;
			} 
		 } else if (chon==2){
		 	fflush(stdin); 
			for (int i=0;i<n-1;i++){
				for (int j=0;j<n-i-1;j++){
					if(strcmp(accounts[j].fullName,accounts[j+1].fullName) > 0){
					struct Account temp2=accounts[j];
					accounts[j]=accounts[j+1];
					accounts[j+1]=temp2;	
					}
				}
			}
			
			printf (BRIGHT_GREEN"Sap xep thanh cong!!!\n"RESET); 
			while(1){
			printf ("Ban co muon hien thi danh sach sau khi sap xep khong?\n");
			printf ("Nhap (1) de hien thi\nNhap bat ki de thoat\n");
			printf ("Lua chon cua ban: "); 
			char luaChon2[20];
			fgets(luaChon2,20,stdin);
            luaChon2[strcspn(luaChon2,"\n")]='\0';
        
            if (strlen(luaChon2)==0){
            printf (BRIGHT_RED"\nKhong duoc nhap rong!!!\n"RESET);
        	printf ("Vui long nhap lai:\n");    
			continue;
            }
			int ch2 ;
			ch2=atoi(luaChon2); 
			if (ch2==1) {
				showAccount(accounts,n); 
			} else{
				printf (BRIGHT_GREEN"Thoat chuc nang!!!\n"RESET); 
				return; 
			} 
			return;
			} 
		  }  else {
			printf (BRIGHT_RED"\nKhong duoc nhap rong!!!\n"RESET);
        	printf ("Vui long nhap lai:\n");   
			 
		}

	  }while(1);   	
}

void transferMoney(struct Account accounts[],struct Transaction transactions[],int *m,int n){
	system("cls");
	int sender=-1;
	int receiver=-1;

	char receiverId[50]; 
	while(1){
	printf (BRIGHT_WHITE"Nhap ID nguoi gui: "RESET); 
	fgets(transactions[*m].senderId,50,stdin);
	transactions[*m].senderId[strcspn(transactions[*m].senderId,"\n")]='\0';
	
	if(strlen(transactions[*m].senderId)==0){
		printf (BRIGHT_RED"Khong duoc nhap rong!!!\n"RESET);
		continue;
	}
	 
	for(int i=0;i<n;i++){
	   if (strcmp(transactions[*m].senderId,accounts[i].accountId)==0)	
	    sender=i;
	}
	if(sender==-1){
		printf (BRIGHT_RED"Khong tim thay tai khoan nguoi gui!!!\n"RESET);
		continue;
	}
	if(accounts[sender].status==0){
		printf (BRIGHT_RED"Tai khoan nay da bi khoa!!!\n"RESET);
		printf("Vui long nhap lai.\n");
		continue;
	}
	break;
}

    while(1){
	printf (BRIGHT_WHITE"Nhap ID nguoi nhan: "RESET); 
	fgets(transactions[*m].receiverId,50,stdin);
	transactions[*m].receiverId[strcspn(transactions[*m].receiverId,"\n")]='\0';
	
	if(strlen(transactions[*m].receiverId)==0){
		printf ("Khong duoc nhap rong!!!\n");
		continue;
	}
	
	for(int i=0;i<n;i++){
	   if (strcmp(transactions[*m].receiverId,accounts[i].accountId)==0)	
	    receiver=i;
	}
	if(receiver==-1){
		printf (BRIGHT_RED"Khong tim thay tai khoan nguoi nhan!!!\n"RESET);
		continue;
	}
	if(accounts[receiver].status==0){
printf (BRIGHT_RED"Tai khoan nay da bi khoa!!!\n"RESET);
		printf("Vui long nhap lai.");
		continue;
	}
	break;
}

	if(strcmp(transactions[*m].senderId,transactions[*m].receiverId)==0){
		printf(BRIGHT_RED"Ma ID trung nhau!!!\n"RESET);
		printf("Vui long nhap lai thong tin!!!\n");
		return;
	}

    while(1){
    	char inputMoney[20];
	printf (BRIGHT_WHITE"Nhap so tien muon chuyen: "RESET);
    fgets(inputMoney,20,stdin);
	inputMoney[strcspn(inputMoney,"\n")]='\0';
	
	if(strlen(inputMoney)==0){
		printf("%sKhong duoc nhap so tien rong!!!\n%s",BRIGHT_RED,RESET);
		continue;
	}	
	int flag=0; 
	for (int i=0;i<strlen(inputMoney);i++){
		if(inputMoney[i]<'0'||inputMoney[i]>'9'){
			printf(BRIGHT_RED"So tien khong duoc chua chua cai!!!\n"RESET);
			flag=1; 
			break; 
		} 
	}
	if(flag==1){
		continue; 
	} 
	transactions[*m].amount=atoi(inputMoney);
	if(transactions[*m].amount<=0){
		printf (BRIGHT_RED"So tien chuyen khong hop le!!!\n"RESET);
		continue;
	}
	
	if(transactions[*m].amount>accounts[sender].balance){
		printf (BRIGHT_RED"So du khong du de thuc hien giao dich!!!\n"RESET);
		continue;
	}
	break;
    }
    
    char ch[10];
    printf("Xac nhan giao dich(Y/N): ");
    fgets(ch,10,stdin);
    ch[strcspn(ch,"\n")]='\0';
    if(strcasecmp(ch,"y")==0){
    accounts[sender].balance-= transactions[*m].amount;
    accounts[receiver].balance+=transactions[*m].amount;
    
    // tap ma giao dich ngau nhien 
    srand(time(NULL));
    int randomId= rand() %90000+10000; /// lay so co 5 chu so ngau nhien
    sprintf(transactions[*m].transId,"%d",randomId);  // sprintf: in ket qua va 1 bien chuoi;
                                                      // sprintf : chuyen doi So thanh chuoi: in randomId id tu So sang dang chuoi de luu vao tranId[]; 
    
    // tao thoi gian giao dich 
    time_t t= time(NULL);  // lay moc thoi gian hien tai, tra ve "tong so giay" tu 1/1/1970 toi nay
    
    struct tm tm = *localtime(&t);   // chuyen doi tong so giay thanh struct ngay gio theo dia phuong(local time)-->> bien tm chua cac thong tin : d/m/y,h/m/s
    
    
    sprintf(transactions[*m].date,"%02d/%02d/%04d %02d:%02d:%02d",tm.tm_mday,tm.tm_mon+1,tm.tm_year+1900,tm.tm_hour,tm.tm_min,tm.tm_sec);
    // trong thu vien C : thang tin tu(0-11),nam(1900)
    
    printf(BRIGHT_GREEN"Giao dich thanh cong!!!\n"RESET);  
    } else{
    	printf(BRIGHT_RED"Huy giao dich!!!"RESET);
	}
	(*m)++;
}

void showTransactionHistory(struct Account accounts[], struct Transaction transactions[], int n, int m) {
	system("cls");  // lam sach man hinh
    char targetId[20];
    int accountFound=0;     
    int transactionCount=0; // dem so giao dich
    printf(BRIGHT_YELLOW"\n--- Xem Lich Su Giao Dich ---\n"RESET);
    printf("Nhap Ma Tai Khoan can tra cuu: ");
    fgets(targetId,20,stdin);
    targetId[strcspn(targetId,"\n")]='\0';
    
    if (strlen(targetId)==0){
    	printf(BRIGHT_RED"Khong duoc nhap rong!!!"RESET);
    	return;
	}
    
    for (int i=0;i<n;i++){
	    if(strcmp(accounts[i].accountId,targetId)==0){
	    	accountFound=1;
	    	break;
		}
	}
    
    if(accountFound==0){
    	printf (BRIGHT_RED"Khong tim thay tai khoan can tra cuu!!!"RESET);
    	return; 
	 }
	
	if(m==0){
		printf(BRIGHT_RED"Tai khoan chua co giao dich nao!!!");
		return;
	}
	
	fflush(stdin); 
	printf(BRIGHT_GREEN "\n--- LICH SU GIAO DICH CUA TAI KHOAN %s ---\n" RESET, targetId);    
    printf("+--------------------+-------+--------------------+--------------------+-----------------+----------------------+\n");
    printf("| %-18s | %-5s | %-18s | %-18s | %-15s | %-20s |\n",
           "Ma Giao Dich","Loai","Tai Khoan Gui","Tai Khoan Nhan","So Tien","Thoi Gian");
    printf("+--------------------+-------+--------------------+--------------------+-----------------+----------------------+\n");

    for(int i=0;i<m;i++) {
	    strcmp(transactions[i].senderId,targetId)==0 ?   strcpy(transactions[i].type,"OUT") :strcpy(transactions[i].type,"IN"); 

		if (strcmp(transactions[i].senderId, targetId) == 0||strcmp(transactions[i].receiverId, targetId) == 0) {
            
            printf("| %-18s | %-5s | %-18s | %-18s | %-15.2lf | %-20s |\n",transactions[i].transId,transactions[i].type, transactions[i].senderId,transactions[i].receiverId,
                   transactions[i].amount,transactions[i].date);             
    printf("+--------------------+-------+--------------------+--------------------+-----------------+----------------------+\n");
            transactionCount++;
        }
		}
}


  
