#include <stdio.h>
#include <stdlib.h>

void clear_screen(void) {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

int main() {
	int User = 0;
	_Bool Usermode;
	int Usernum = 0;
	int Password = 0;
	int ticks = 0;

	typedef struct {
		char name[20];
		int money;
	} net_car;

	printf("\t歡迎來到旅遊租車系統\n");

	//printf("\t登入帳號(請按0) / 註冊帳號(請按1)：");
	//scanf_s("%d", &Usermode);
	//if (Usermode == 0) {
	//	User = 1;
	//}
	//else {
	//	clear_screen();
	//	printf("\t請輸入新註冊帳號和密碼：\n");
	//	printf("\t帳號：");
	//	scanf_s("%d", &Usernum);
	//	printf("\t密碼：");
	//	scanf_s("%d", &Password);
	//	clear_screen();
	//	printf("\t註冊成功，請重新登入\n");
	//	User = 1;
	//}


	while (User == 0) {
		printf("\t請輸入帳號和密碼進入系統\n");
		printf("\t帳號：");
		scanf_s("%d", &Usernum);
		printf("\t密碼：");
		scanf_s("%d", &Password);

		if (Usernum == 201 && Password == 123) {
			User = 1;
			clear_screen();
			printf("\t歡迎管理員編號201！\n");

		}
		else if (Usernum == 202 && Password == 456) {
			User = 2;
			clear_screen();
			printf("\t歡迎使用者202！\n");
		}
		else {
			clear_screen();
			printf("\t帳號或密碼錯誤，請再重新輸入！\n");
		}
	}

	if (User == 1) {
		printf("\t管理員功能尚未實作\n");
	}
	if (User == 2) {
		printf("\t使用者功能尚未實作\n");
	}


	system("pause");
	return 0;
}