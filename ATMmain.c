#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<conio.h>
#include<string.h>
#include"drawing.h"
struct Balance
{
	long int bal[2];//0 stores deposit, 1 stores withdraw
	char date[50];
	char time[50];
};

struct Accounts
{
	char accNo[17];//16 unique numbers
	char name[50];
	char phNum[11];//10 numbers
	char pin[5];//4 unique numbers
	long int balance;//only takes data to billion
	char accType[50];
	struct Balance transaction[3];
	int DataPoint; //stores pointer to overwrite data
	int Active;//1 means account is active, 0 means account is closed or frozen
} AccData;

long int cash;

void Authentication()
{
	FILE *ReadPtr=fopen("data/AccountRecords.bin","rb");
	if (ReadPtr==NULL)
	{
		printf("\nFile not readable");
		exit(0);
	}
	int retry=0,i,found;
	char accnum[17],pinnum[5];
	int charCount,tooLong;
	char inputChar;
Auth:
	printf("\nEnter your Account number: ");
	fflush(stdin);
	charCount=0;
	tooLong=0;
	while((inputChar=getchar())!='\n' && inputChar!=EOF)
	{
		if(charCount<16)
		{
			accnum[charCount]=inputChar;
			charCount++;
		}
		else
		{
			tooLong=1;
		}
	}
	if(charCount<16)
	{
		accnum[charCount]='\0';
	}
	else
	{
		accnum[16]='\0';
	}
	if(tooLong || charCount!=16)
	{
		printf("\nAccount number must be exactly 16 digits.\n");
		goto Auth;
	}
	for(i = 0; i < (int)strlen(accnum); i++)
	{
		if(!(accnum[i] >= '0' && accnum[i] <= '9'))
		{
			printf("\nAccount number must contain only digits (0-9).\n");
			goto Auth;
		}
	}
PINAuth:
	printf("\nEnter your PIN number:\n");
	fflush(stdin);
	charCount=0;
	tooLong=0;
	while((inputChar=getchar())!='\n' && inputChar!=EOF)
	{
		if(charCount<4)
		{
			pinnum[charCount]=inputChar;
			charCount++;
		}
		else
		{
			tooLong=1;
		}
	}
	if(charCount<4)
	{
		pinnum[charCount]='\0';
	}
	else
	{
		pinnum[4]='\0';
	}
	if(tooLong || charCount!=4)
	{
		printf("\nPIN must be exactly 4 digits.\n");
		goto PINAuth;
	}
	for(i = 0; i < (int)strlen(pinnum); i++)
	{
		if(!(pinnum[i] >= '0' && pinnum[i] <= '9'))
		{
			printf("\nAccount number must contain only digits (0-9).\n");
			goto Auth;
		}
	}
	found=0;
	fseek(ReadPtr,0, SEEK_SET);
	while (fread(&AccData,sizeof(struct Accounts),1,ReadPtr)==1)
	{
		if (strcmp(AccData.accNo,accnum)==0 && strcmp(AccData.pin,pinnum)==0)
		{
			found=1;
			break;
		}
	}

	if (found)
	{
		if (AccData.Active==0)
		{
			printf("Your account is inaccessible at this point of time. Please contact the bank for further information or help.");
			getch();
			fclose(ReadPtr);
			exit(0);
		}
		printf("\nWelcome");
		fclose(ReadPtr);
	}
	else
	{
		retry=retry+1;
		if (retry<4)
		{
			printf("\nInvalid account number or PIN number please try again");
			printf("\ntries remaining:%d",5-retry);
			getch();
			system("cls");
			goto Auth;
		}
		else
		{
			printf("\nYour choice of input has failed to access the account multiple times. So we have proceeded to end the application.");
			fclose(ReadPtr);
			exit(0);
		}
	}
}

void Amend(long int Inflow,long int Outflow)
{
	struct Accounts Temp;
	FILE *AmendPtr=fopen("data/AccountRecords.bin","rb+");
	if (AmendPtr==NULL)
	{
		printf("\nFile not opened.");
		exit(0);
	}
	while (fread(&Temp,sizeof(struct Accounts),1,AmendPtr)==1)
	{
		if (strcmp(AccData.accNo,Temp.accNo)==0)
		{
			AccData.transaction[AccData.DataPoint].bal[0]=Inflow;
			AccData.transaction[AccData.DataPoint].bal[1]=Outflow;
			strcpy(AccData.transaction[AccData.DataPoint].date,__DATE__);
			strcpy(AccData.transaction[AccData.DataPoint].time,__TIME__);
			AccData.DataPoint++;
			if (AccData.DataPoint==3)
			{
				AccData.DataPoint=0;
			}
			fseek(AmendPtr,-(long)sizeof(struct Accounts), SEEK_CUR);//changing negative unsigned number to signed number using long
			fwrite(&AccData,sizeof(struct Accounts),1,AmendPtr);
			break;
		}
	}
	fclose(AmendPtr);
}

void Withdraw()
{
	system("cls");
	Authentication();
WD:
	printf("\nEnter amount in Nrs that you want to withdraw:");
	scanf("%ld",&cash);
	if (cash<=50000 && cash>0)
	{
		if (AccData.balance>=cash)
		{
			printf("\nNrs %ld has been withdrawn from your acc %s",cash,AccData.accNo);
			AccData.balance=AccData.balance-cash;
			Amend(0,cash);
		}
		else
		{
			printf("\nInsufficient balance please try again after confirming your balance.");
			getch();
			return;
			system("cls");
			goto WD;
		}
	}
	else
	{
		printf("\nYou are trying to withdraw more money than what is permitted by the bank (50,000) or entering value 0 ornegative balance please reconsider a valid amount.");
		getch();
		system("cls");
		goto WD;
	}
	cash=0;
	getch();
}

void Deposit()
{
	system("cls");
	Authentication();
DP:
	printf("\nEnter the amount you want to deposit to your account:");
	scanf("%ld",&cash);
	if (cash<=50000 && cash>0)
	{
		printf("\nNrs %ld has been deposited in your acc %s",cash,AccData.accNo);
		AccData.balance=AccData.balance+cash;
		Amend(cash,0);
	}
	else
	{
		printf("\nYou are trying to deposit more money than what is permitted by the bank please reconsider a valid amount.(Nrs 50,000)");
		getch();
		system("cls");
		goto DP;
	}
	cash=0;
	getch();
}

void BalanceInquiry()
{
	system("cls");
	int i=0;
	Authentication();
	getch();
	system("cls");
	printf("\n  _____________________________________________________________\n");
	printf("\n                    BALANCE INQUIRY");
	printf("\n  _____________________________________________________________");
	printf("\n\n       %-12s  %-13s %-15s %-15s\n","Date","Time","Credit","Debit");
	for (i=0; i<3; i++)
	{
		if (AccData.transaction[i].bal[1]==0 && AccData.transaction[i].bal[0]==0)
		{
			break;
		}
		else
		{
			if(AccData.transaction[i].bal[1]==0 && AccData.transaction[i].bal[0]!=0)   //deposit
			{
				printf("\n  %-16s %-15s %-17ld %-13s\n",AccData.transaction[i].date,AccData.transaction[i].time,AccData.transaction[i].bal[0],"-");
			}
			else if(AccData.transaction[i].bal[0]==0 && AccData.transaction[i].bal[1]!=0)     //withdraw
			{
				printf("\n  %-16s %-17s %-13s %-15ld\n",AccData.transaction[i].date,AccData.transaction[i].time,"-",AccData.transaction[i].bal[1]);
			}
		}
	}
	printf("\n Total balance is: %ld",AccData.balance);
	getch();
}

void NewID()
{
	system("cls");
	char ch;
	memset(&AccData, 0, sizeof(AccData));
	struct Accounts AccChk;
	long long int min=1111111111111111,max=9999999999999999,accnum;
	int i,j,flag;
	char choice;
	int charCount,tooLong;
	char inputChar;
	FILE *NewIDPtr=fopen("data/AccountRecords.bin","ab");
	if (NewIDPtr==NULL)
	{
		printf("file not opened");
		exit(0);
	}
	FILE *AccNo=fopen("data/AccountRecords.bin","rb");
	if (AccNo==NULL)
	{
		printf("file not opened");
		exit(0);
	}
AccNoLoop:
	accnum = min + (((long long)rand() * RAND_MAX + rand()) % (max - min + 1));//unique generation for acc no.
	snprintf(AccData.accNo,sizeof(AccData.accNo),"%lld",accnum);//acc no. generated above is integer in nature so we change it into string
	fseek(AccNo,0, SEEK_SET);
	while(fread(&AccChk,sizeof(struct Accounts),1,AccNo)==1)
	{
		if (strcmp(AccData.accNo,AccChk.accNo)==0)
		{
			goto AccNoLoop;
		}
	}
	do
	{
		flag = 1;
		printf("\nEnter your Name: ");
		fflush(stdin);
		fgets(AccData.name, sizeof(AccData.name), stdin);
		AccData.name[strcspn(AccData.name, "\n")] = '\0';
		strupr(AccData.name);
		if(strlen(AccData.name) == 0)
		{
			flag = 0;
		}
		// Validate characters
		for(i = 0; AccData.name[i] != '\0'; i++)
		{
			ch = AccData.name[i];
			if(!( (ch >= 'A' && ch <= 'Z') || (ch == ' ')))
			{
				flag = 0;
				break;
			}
		}
		if(flag == 0)
		{
			printf("\nInvalid Name!");
			printf("\nOnly alphabets and spaces are allowed.\n");
		}
	}
	while(flag == 0);
PhNum:
	printf("\nEnter your phone number:");
	fflush(stdin);
	charCount=0;
	tooLong=0;
	while((inputChar=getchar())!='\n' && inputChar!=EOF)
	{
		if(charCount<10)
		{
			AccData.phNum[charCount]=inputChar;
			charCount++;
		}
		else
		{
			tooLong=1;
		}
	}
	if(charCount<10)
	{
		AccData.phNum[charCount]='\0';
	}
	else
	{
		AccData.phNum[10]='\0';
	}
	if(tooLong || charCount!=10)
	{
		printf("\nPhone number must be exactly 10 digits.\n");
		goto PhNum;
	}
	for(i=0; i<10; i++)
	{
		if(!(AccData.phNum[i]>= '0' && AccData.phNum[i]<= '9'))
		{
			printf("\nPhone number must contain only digits (0-9).\n");
			goto PhNum;
		}
	}
	if(!((AccData.phNum[0] == '9') && (AccData.phNum[1] == '8' || AccData.phNum[1] == '7')))
	{
		printf("\nInvalid phone number.\n");
		goto PhNum;
	}
	fseek(AccNo,0, SEEK_SET);
	while(fread(&AccChk,sizeof(struct Accounts),1,AccNo)==1)
	{
		if (strcmp(AccData.phNum,AccChk.phNum)==0)
		{
			printf("\nThis phone number is already registered to another account.\n");
			goto PhNum;
		}
	}
PIN:
	printf("\nEnter a 4-digit PIN: ");
	fflush(stdin);
	charCount=0;
	tooLong=0;
	while((inputChar=getchar())!='\n' && inputChar!=EOF)
	{
		if(charCount<4)
		{
			AccData.pin[charCount]=inputChar;
			charCount++;
		}
		else
		{
			tooLong=1;
		}
	}
	if(charCount<4)
	{
		AccData.pin[charCount]='\0';
	}
	else
	{
		AccData.pin[4]='\0';
	}
	if(tooLong || charCount!=4)
	{
		printf("\nPIN must be exactly 4 digits.\n");
		goto PIN;
	}
	for(i=0; i<4; i++)
	{
		if(!(AccData.pin[i]>= '0' && AccData.pin[i]<= '9'))
		{
			printf("\nPIN must contain only digits (0-9).\n");
			goto PIN;
		}
	}
// Check for duplicate digits (optional)
	for(i=0; i<4; i++)
	{
		for(j=i+1; j<4; j++)
		{
			if(AccData.pin[i]==AccData.pin[j])
			{
				printf("\nAll PIN digits must be unique.\n");
				goto PIN;
			}
		}
	}
AccType:
	printf("\nChoose a account type:\na.Fixed Account\nb.Current Account\nc.Savings Account\n");
	fflush(stdin);
	scanf("%c",&choice);
	strlwr(&choice);
	switch(choice)
	{
		case 'a':
			strcpy(AccData.accType,"Fixed Account");
			AccData.balance=10000;
			break;
		case 'b':
			strcpy(AccData.accType,"Current Account");
			break;
		case 'c':
			strcpy(AccData.accType,"Savings Account");
			break;
		default:
			printf("\nAccount type is out of range please choose again.");

			goto AccType;
			break;
	}
BalanceChoice:
	printf("\nIs there any addition to opening balance than what is required?(y/n)");
	fflush(stdin);
	scanf("%c",&choice);
	strlwr(&choice);
	if (choice=='y')
	{
		printf("\nEnter additional amount: ");
		scanf("%ld",&cash);
		AccData.balance+=cash;
		printf("\nYour opening balance with additional credits has been set");
	}
	else if (choice=='n')
	{
		printf("\nYour opening balance has been set");
	}
	else
	{
		printf("\nInvalid choice please try again.");
		goto BalanceChoice;
	}
	// Only log an opening transaction (and only advance DataPoint) if there
	// is actually a nonzero opening balance; otherwise slot 0 would be left
	// as (0,0), which BalanceInquiry() reads as "no transactions" and stops
	// checking any later slots too.
	if (AccData.balance > 0)
	{
		strcpy(AccData.transaction[0].date,__DATE__);
		strcpy(AccData.transaction[0].time,__TIME__);
		AccData.transaction[0].bal[1]=0;
		AccData.transaction[0].bal[0]=AccData.balance;
		AccData.DataPoint=1;
	}
	else
	{
		AccData.DataPoint=0;
	}
	AccData.Active=1;
	printf("\n%s your Account Number is: %s with PIN number: %s",AccData.name,AccData.accNo,AccData.pin);
	fwrite(&AccData,sizeof(struct Accounts),1,NewIDPtr);
	cash=0;
	getch();
	fclose(NewIDPtr);
	fclose(AccNo);
}

void AccDetails()
{
	system("cls");
	int detflag,i;
	int charCount,tooLong;
	char inputChar;
	FILE *AccDet=fopen("data/AccountRecords.bin","rb");
	struct Accounts accdet;
	if (AccDet==NULL)
	{
		printf("\nFile not readable");
		exit(0);
	}
PhNumDet:
	printf("\nEnter your phone number:");
	fflush(stdin);
	charCount=0;
	tooLong=0;
	while((inputChar=getchar())!='\n' && inputChar!=EOF)
	{
		if(charCount<10)
		{
			accdet.phNum[charCount]=inputChar;
			charCount++;
		}
		else
		{
			tooLong=1;
		}
	}
	if(charCount<10)
	{
		accdet.phNum[charCount]='\0';
	}
	else
	{
		accdet.phNum[10]='\0';
	}
	if(tooLong || charCount!=10)
	{
		printf("\nPhone number must be exactly 10 digits.\n");
		goto PhNumDet;
	}
	for(i=0; i<10; i++)
	{
		if(!(accdet.phNum[i]>= '0' && accdet.phNum[i]<= '9'))
		{
			printf("\nPhone number must contain only digits (0-9).\n");
			goto PhNumDet;
		}
	}
	if(!((accdet.phNum[0] == '9') && (accdet.phNum[1] == '8' || accdet.phNum[1] == '7')))
	{
		printf("\nInvalid phone number.\n");
		goto PhNumDet;
	}
	detflag=0;
	fseek(AccDet,0, SEEK_SET);
	while(fread(&AccData,sizeof(struct Accounts),1,AccDet)==1)
	{
		if (strcmp(AccData.phNum,accdet.phNum)==0)
		{
			detflag=1;
			break;
		}
	}
	if (detflag==1)
	{
		printf("\nDear customer %s, your account number is %s. \nOpened as %s with current balance %ld",AccData.name,AccData.accNo,AccData.accType,AccData.balance);
	}
	else
	{
		printf("\nAccount details dont match with any data in the system.");
	}
	getch();
	fclose(AccDet);
}

void AccSettings()
{
	int charCount,tooLong,inputChar,i,j;
	char choice,pinnum[5];
	struct Accounts AccNew;
	FILE *Acc=fopen("data/AccountRecords.bin","rb+");
	if (Acc==NULL)
	{
		printf("Couldn't open file");
		exit(0);
	}
	Authentication();
SettingsMenu:
	printf("\nName: -%15s \nPhoneNo: -%15s \nAccount Type: %s",AccData.name,AccData.phNum,AccData.accType);
	printf("\na. Change Account PIN \nb. Change Phone Number \nc. PIN recovery \nd. Account Deletion/Freezing \ne. Exit Menu");
	fflush(stdin);
	scanf("%c",&choice);
	strlwr(&choice);
	fflush(stdin);
	system("cls");
	switch(choice)
	{
		case 'a'://new pin
PIN:
			printf("\nEnter your current PIN:\n");
			fflush(stdin);
			charCount=0;
			tooLong=0;
			while((inputChar=getchar())!='\n' && inputChar!=EOF)
			{
				if(charCount<4)
				{
					pinnum[charCount]=inputChar;
					charCount++;
				}
				else
				{
					tooLong=1;
				}
			}
			if(charCount<4)
			{
				pinnum[charCount]='\0';
			}
			else
			{
				pinnum[4]='\0';
			}
			if(tooLong || charCount!=4)
			{
				printf("\nPIN must be exactly 4 digits.\n");
				goto PIN;
			}
			for(i=0; i<4; i++)
			{
				if(!(pinnum[i]>= '0' && pinnum[i]<= '9'))
				{
					printf("\nPIN must contain only digits (0-9).\n");
					goto PIN;
				}
			}
			if(!(strcmp(pinnum,AccData.pin)==0))
			{
				printf("Incorrect PIN number");
				goto PIN;
			}
NewPIN:
			printf("\nEnter your new PIN:\n");
			fflush(stdin);
			charCount=0;
			tooLong=0;
			while((inputChar=getchar())!='\n' && inputChar!=EOF)
			{
				if(charCount<4)
				{
					pinnum[charCount]=inputChar;
					charCount++;
				}
				else
				{
					tooLong=1;
				}
			}
			if(charCount<4)
			{
				pinnum[charCount]='\0';
			}
			else
			{
				pinnum[4]='\0';
			}
			if(tooLong || charCount!=4)
			{
				printf("\nPIN must be exactly 4 digits.\n");
				goto PIN;
			}
			for(i=0; i<4; i++)
			{
				if(!(pinnum[i]>= '0' && pinnum[i]<= '9'))
				{
					printf("\nPIN must contain only digits (0-9).\n");
					goto PIN;
				}
			}
			for(i=0; i<4; i++)
			{
				for(j=i+1; j<4; j++)
				{
					if(pinnum[i]==pinnum[j])
					{
						printf("\nAll PIN digits must be unique.\n");
						goto PIN;
					}
				}
			}
			if(!(strcmp(pinnum,AccData.pin)==0))
			{
				fseek(Acc,0, SEEK_SET);
				while(fread(&AccNew,sizeof(struct Accounts),1,Acc)==1)
				{
					if (AccData.pin==AccNew.pin)
					{
						for(i=0;i<4;i++)
						{
							AccNew.pin[i]=pinnum[i];
						}
						fseek(Acc,-(long)sizeof(struct Accounts), SEEK_CUR);//changing negative unsigned number to signed number using long
						fwrite(&AccData,sizeof(struct Accounts),1,Acc);
						break;
					}
				}
				printf("\nYour PIN has been changed");
			}
			else
			{
				printf("\nThe PIN number is aleady in use plase try a new PIN number.");
				goto NewPIN;
			}
			goto SettingsMenu;
			break;
		case 'b'://change phone number
			Authentication();
			fseek(Acc,0, SEEK_SET);
			while(fread(&Acc,sizeof(struct Accounts),1,Acc)==1)
			{
				if (AccData.pin==AccNew.pin)
				{
					for(i=0;i<4;i++)
					{
						AccNew.pin[i]=pinnum[i];
					}
					fseek(Acc,-(long)sizeof(struct Accounts), SEEK_CUR);//changing negative unsigned number to signed number using long
					fwrite(&AccData,sizeof(struct Accounts),1,Acc);
					break;
				}
			}
			goto SettingsMenu;
			break;
		case 'c'://pin recovery

			goto SettingsMenu;
			break;
		case 'd'://account freezing

			goto SettingsMenu;
			break;
		case 'e'://going to start screen
			fclose(Acc);
			return;
			break;
		default:
			printf("\nPlease input a viable choice.");
			goto SettingsMenu;
			printf("\nwork in progress");
			getch;
	}
}
int main(void)
{
	char choice='z';
	srand(time(NULL));
	fflush(stdin);
	initialize();
Startup:
	printf("\n-----------Welcome To KIST Sem 1 Banking and ATM System---------\n");
	printf("\n a. Withdraw Cash");
	printf("\n b. Deposit Cash");
	printf("\n c. Balance Inquiry");
	printf("\n d. New ID");
	printf("\n e. Account Details");
	printf("\n f. Account Settings");
	printf("\n g. Exit");
	printf("\n----------------------------------------------------------------");
	printf("\nProceed to select an option\n");
	fflush(stdin);
	scanf("%c",&choice);
	strlwr(&choice);
	switch(choice)
	{
		case 'a'://withdraw
			Withdraw();
			system("cls");
			goto Startup;
			break;
		case 'b'://deposit
			Deposit();
			system("cls");
			goto Startup;
			break;
		case 'c'://balance inquiry
			BalanceInquiry();
			system("cls");
			goto Startup;
			break;
		case 'd'://new acc creation
			NewID();
			system("cls");
			goto Startup;
			break;
		case 'e'://enter name and pin for AccNum identification
			AccDetails();
			system("cls");
			goto Startup;
			break;
		case 'f':
			AccSettings();
			system("cls");
			goto Startup;
			break;
		case 'g'://exit case
			exit(0);
			break;
		default:
			printf("\nGiven input is out of range, please select option from range (a to e).");
			getch();
			system("cls");
			goto Startup;
			break;
	}
}
