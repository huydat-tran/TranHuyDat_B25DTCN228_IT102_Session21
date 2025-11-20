#include <stdio.h>
#include <string.h>
#include<stdlib.h>

typedef struct{
	int id;
	char name[50];
	float importPrice;
	float sellPrice;
	int stock;
	
}Product;
void printMenu(){
    printf("| %-4s | %-28s | %-12s | %-12s | %-7s |\n", "ID", "Name", "Import", "Export", "Stock");
    
}

int searchId(Product *pd,int length,int searchId){
	for(int i = 0 ; i < length ; i ++){
		if(pd[i].id == searchId){
			return i;
		}
	}return -1;
}

void printLine() {
    printf("+------+------------------------------+--------------+--------------+---------+\n");
}
void removeEnter(char *s){
	s[strcspn(s, "\n")] = 0;
}

void displayMenu(Product *pd,int length){
	if(length < 0){
		printf("Danh sach san pham trong!");
		return;
	}
	printf("\n\t\t\t\tDanh Sach San Pham\n");
	printLine();
	printMenu();
	printLine();
	for(int i = 0 ;i < length; i ++){
		printf("| %-4d | %-28s | %-12.1f | %-12.1f | %-7d |\n",pd[i].id,pd[i].name,pd[i].importPrice,pd[i].sellPrice,pd[i].stock);
		printLine();
		
	}
}

void enterProductInfo(Product *pd,int *length,int *currentId){
	int n;
	printf("Nhap so luong san pham muon them: ");
	scanf("%d",&n);
	getchar();
	for(int i = 0 ; i < n ; i++){
		int index = *length +i;
		printf("\n_____________Nhap thong tin san pham thu %d______________\n",*length+1);
		pd[index].id = *currentId;
		(*currentId)++;
		printf("Nhap ten san pham: ");
		fgets(pd[index].name,sizeof(pd[index].name), stdin);
		removeEnter(pd[index].name);
		
		printf("Gia goc cua san pham: ");
		scanf("%f",&pd[index].importPrice);
		getchar();
		
		printf("Gia ban cua san pham: ");
		scanf("%f",&pd[index].sellPrice);
		getchar();
		
		pd[index].stock =0;
	
	}
	*length += n;
	printf("Nhap san pham thanh cong");
}

void addProducts(Product *pd,int length, float *revenue){
	int id, quantity;
	printf("Nhap id cua san pham: ");
	scanf("%d",&id);
	getchar();
	
	int index = searchId(pd,length,id);
	if(index == -1){
		printf("Khong tim thay");
	}
	else {
		printf("Nhap so luong muon mua: ");
		scanf("%d",&quantity);
		float totalMoney = pd[index].importPrice * quantity;
		if(*revenue < totalMoney){
			printf("Ban khong con du tien de nhap");
			return;	
		}else{
			pd[index].stock += quantity;
			*revenue -= totalMoney;
			printf("Nhap hang thanh cong!");
		}
	}
	
		
}

void updateProduct(Product *pd,int length){
	int id;
	printf("Nhap id san pham muon thay doi: ");

	scanf("%d",&id);
	getchar();
	
	int index =searchId(pd,length,id);
	if(index == -1){
		printf("Khong tim thay san pham");
	}else{
		printf("Nhap ten san pham: ");
		fgets(pd[index].name,sizeof(pd[index].name),stdin);
		removeEnter(pd[index].name);
		
		printf("Nhap gia goc: ");
		scanf("%f",&pd[index].importPrice);
		getchar();
		
		printf("Nhap gia ban: ");
		scanf("%f",&pd[index].sellPrice);
		getchar();
		printf("Cap nhap thanh cong!");
	}
}
	
void sortPrice(Product *pd,int length){
	int choice;
	printf("1. Sap xep tang dan\n2. Sap xep giam dan\nMoi ban chon: ");
	scanf("%d",&choice);
	
	if(choice ==1){
		for(int i = 0 ; i < length - 1; i ++){
			for(int j = 0 ; j < length - 1 -i;j++){
				if(pd[j].sellPrice > pd[j+1].sellPrice){
					Product tmp = pd[j];
					pd[j] =  pd[j+1];
					pd[j+1] = tmp;
				}
			}
		}
		printf("Sap xep tang dan thanh cong");
	}else{
			for(int i = 0 ; i < length - 1; i ++){
				for(int j = 0 ; j < length - 1 -i;j++){
				if(pd[j].sellPrice < pd[j+1].sellPrice){
					Product tmp = pd[j];
					pd[j] =  pd[j+1];
					pd[j+1] = tmp;
				}
			}
		}
		printf("Sap xep giam dan thanh cong");
	}
}

void findProduct(Product *pd,int length){
	char searchProduct[50];
	printf("Nhap ten san pham: ");
	fgets(searchProduct,sizeof(searchProduct),stdin);
	removeEnter(searchProduct);
	int found = 0;
	for(int i= 0; i < length; i++){
		if(strstr(pd[i].name,searchProduct) != NULL){
			printf("\n\t\t\tKET QUA TIM KIEM\n");
    		printLine();
    		printMenu();
    		printLine();
    		printf("| %-4d | %-28s | %-12.1f | %-12.1f | %-7d |\n", pd[i].id, pd[i].name, pd[i].importPrice, pd[i].sellPrice, pd[i].stock);
    		printLine();
    		found =1;
		}
	}if(found == 0){
		printf("Khong tim thay san pham");
	}

}

void sellProduct(Product *pd,int length,float *revenue){
	int id, quantity;
	printf("Nhap ma san pham muon ban: ");
	scanf("%d",&id);
	getchar();
	
	int index = searchId(pd,length,id);
	if(index == -1){
		printf("Khong tim thay");
	}else{
		printf("Nhap so luong muon ban: ");
		scanf("%d",&quantity);
		getchar();
		if(quantity > pd[index].stock){
			printf("Khong du so luong de ban! San pham chi con %d ",pd[index].stock);
		}else{
			pd[index].stock -= quantity;
			*revenue +=  quantity * pd[index].sellPrice;
			printf("Ban san pham thanh cong!");
		}
	}
}

int main(){
	float revenue = 1000000;
	Product products[100];
	int length = 0;
	int currentId = 1;
	int choice;
	int flag = 0;
	
	do{
		printf("\n------------MENU-----------\n");
		printf("1. Nhap thong tin san pham\n");
		printf("2. Hien thi danh sach san pha\n");
		printf("3. Nhap hang vao kho\n");
		printf("4. Cap nhap thong tin san pham\n");
		printf("5. Sap xep san pham theo gia ban (tang dan | giam dan)\n");
		printf("6. tim kiem san pham\n");
		printf("7. Ban san pham\n");
		printf("8. Doanh thu hien tai\n");
		printf("9. Thoat \n");
		printf("\nMoi ban chon chuc nang: ");
		scanf("%d",&choice);
		getchar();
		
		switch(choice){
			case 1:{
				enterProductInfo(products,&length,&currentId);
				flag = 1;
				break;
			}
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
				if(flag == 0){
					printf("Yeu cau nhap thong tin san pham truoc!");
				}else{
					switch(choice){
						case 2:{
							displayMenu(products,length);
							break;
						}
						case 3:{
							addProducts(products,length,&revenue);
							break;
						}
						case 4: {
							updateProduct(products,length);
							break;
						}
						case 5:{
							sortPrice(products,length);
							break;
						}
						case 6:
							findProduct(products,length);
							break;
						case 7:
							sellProduct(products,length,&revenue);
						break;
						}
				}
			break;
		
			case 8:
				printf("Doanh thu hien tai: %.2f",revenue);
				break;
			case 9:
				printf("tam biet va hen gap lai!!");
				exit(0);
			default:
				printf("Sai chuc nang yeu cau chon lai!");
				
		}
	}while(1);
	
	
}
