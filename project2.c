#include<stdio.h>
#include<unistd.h>
#include<string.h>

struct Movie 
{
    char name[40];
    char genre[120];
};

struct Userface
{
    char username[40];
    char password[40];
    char activePlan[30];
    int bill;
};

struct Movie list[100];
struct Userface users[100];

int price1 = 199, price6 = 999, price12 = 1499;

void admin();
void admintask1();
void admintask2();
void admintask3();
void admintask4(); 
void user(int index);

int main()
{
    int cho, i;
    int choi; 
    char adminid[90], apass[90];
    char log_name[40], log_pass[40];

    for(i = 0; i < 100; i++) {
        list[i].name[0] = '\0';
        users[i].username[0] = '\0';
        strcpy(users[i].activePlan, "None");
        users[i].bill = 0;
    }

    while(1)
    {
        printf("\n---- WELCOME TO MOVIEZILLA ----\n");
        printf("1) Admin Login\n2) User Portal\n3) Exit\n");
        printf("Choice: ");
        scanf("%d", &cho);
        getchar(); 

        if(cho == 1)
        {
            printf("\nAdmin ID: ");
            gets(adminid); 
            printf("Password: ");
            gets(apass);

            if(strcmp(adminid, "Admin.0003") == 0 && strcmp(apass, "Admin.MovieZilla@0003") == 0)
            {
                printf("Loading Admin Page...\n");
                sleep(1);
                admin();
            }
            else printf("Wrong ID or Password!\n");
        }
        else if(cho == 2)
        {
            printf("\n1) Login\n2) Sign Up\nChoice: ");
            scanf("%d", &choi); 
            getchar();

            if(choi == 1) 
            {
                int found = 0;
                printf("Username: ");
                gets(log_name);
                printf("Password: ");
                gets(log_pass);
                
                for(i = 0; i < 100; i++)
                {
                    if(strcmp(users[i].username, log_name) == 0 && strcmp(users[i].password, log_pass) == 0 && users[i].username[0] != '\0')
                    {
                        printf("Logging in...\n");
                        sleep(1);
                        user(i);
                        found = 1;
                        break;
                    }
                }
                if(!found) printf("User not found!\n");
            }
            else if(choi == 2) 
            {
                for(i = 0; i < 100; i++)
                {
                    if(users[i].username[0] == '\0')
                    {
                        printf("New Username: ");
                        gets(users[i].username);
                        printf("New Password: ");
                        gets(users[i].password);
                        printf("Account Created!\n");
                        break;
                    }
                }
            }
        }
        else if(cho == 3)
        {
        	printf("\nThanks for visting our site........\n");
		}
    }
    return 0;
}

void admin()
{
    int task;
    while(1)
    {
        printf("\n--- ADMIN PANEL ---");
        printf("\n1) Add Movie\n2) Delete Movie\n3) Search Movie\n4) Change Sub Prices\n5) Logout\n");
        printf("Select: ");
        scanf("%d", &task);
        getchar(); 

        if(task == 1) 
		 admintask1();
        else if(task == 2) 
		 admintask2();
        else if(task == 3) 
		 admintask3();
        else if(task == 4) 
		 admintask4();
        else if(task == 5) 
		 {
		 	printf("\nYou are exiting the admin menu.......\n");
		 	sleep(2);		 	
			break;
		 } 
    }
}

void admintask1()
{
    int i;
    for(i = 0; i < 100; i++) {
        if(list[i].name[0] == '\0') 
		{
            printf("Movie Name: ");
            gets(list[i].name);
            printf("Genre: ");
            gets(list[i].genre);
            printf("Added Successfully!\n");
            return;
        }
    }
}

void admintask2()
{
    char dName[40];
    int i, j;
    printf("Movie to Delete: ");
    gets(dName);
    for (i = 0; i < 100; i++) 
	{
        if (strcmp(list[i].name, dName) == 0 && list[i].name[0] != '\0') {
            for (j = i; j < 99; j++) list[j] = list[j + 1];
            list[99].name[0] = '\0';
            printf("Movie Removed!\n");
            return;
        }
    }
    printf("Not Found!\n");
}

void admintask3()
{
    char sName[40];
    int i;
    printf("Search Movie: ");
    gets(sName);
    for (i = 0; i < 100; i++) 
	{
        if (strcmp(list[i].name, sName) == 0 && list[i].name[0] != '\0') {
            printf("FOUND: %s | Genre: %s\n", list[i].name, list[i].genre);
            return;
        }
    }
}

void admintask4()
{
    printf("New Prices (1mo 6mo 12mo): ");
    scanf("%d %d %d", &price1, &price6, &price12);
}

void user(int index)
{
    int utask, i, paymentmethod;
    while(1)
    {
        printf("\n--- USER MENU ---");
        printf("\n1) View Movies\n2) Subscription Plans\n3) My Billing\n4) Logout\n");
        printf("Choice: ");
        scanf("%d", &utask);
        getchar();

        if(utask == 1)
        {
            for(i = 0; i < 100; i++) {
                if(list[i].name[0] != '\0') printf("-> %s (%s)\n", list[i].name, list[i].genre);
            }
        }
        else if(utask == 2)
        {
            printf("\n1) Monthly: %d\n2) Half-Year: %d\n3) Annual: %d\n", price1, price6, price12);
            int p;
            printf("\nEnter your plan you want to select:");
            scanf("%d", &p);
            if(p >= 1 && p <= 3)
            {
                printf("Select Payment:\n1) Card\n2) UPI\n3) Bank\n");
                printf("Enter your choice:");
                scanf("%d", &paymentmethod);
                getchar();

                if(paymentmethod == 1)
                {
                    char bname[40], cnum[20];
                    int pin;
                    printf("Bank Name: "); 
					gets(bname);
                    printf("Card Number: "); 
					gets(cnum);
                    printf("PIN: "); 
					scanf("%d", &pin);
					printf("Payment is processing pleas wait.......\n");
					sleep(3);
                    printf("Success!\n");
                }
                else if(paymentmethod == 2)
                {
                    char upi[50];
                    printf("UPI ID: "); 
					gets(upi);
					printf("Payment is processing pleas wait.......\n");
					sleep(3);
                    printf("Success!\n");
                }
                else if(paymentmethod == 3)
                {
                    char bname[40], bid[50], bpass[50];
                    printf("Bank Name: "); gets(bname);
                    printf("Bank ID: "); gets(bid);
                    printf("Password: "); gets(bpass);
                    printf("Payment is processing pleas wait.......\n");
                    sleep(3);
                    printf("Success!\n");
                }

                if(p==1) { 
				 users[index].bill = price1; 
				 strcpy(users[index].activePlan, "Monthly"); 
				}
                else if(p==2) 
				{ 
				 users[index].bill = price6; 
				 strcpy(users[index].activePlan, "6 Months"); 
				}
                else if(p==3) 
				{ 
				 users[index].bill = price12; 
				 strcpy(users[index].activePlan, "Annual"); 
				}
            }
        }
        else if(utask == 3)
        {
            printf("\nPlan: %s\nTotal Paid: %d\n", users[index].activePlan, users[index].bill);
        }
        else if(utask == 4) 
		{
			printf("\nYou are exiting to the user menu.....!\n");
			sleep(2);
			break;
		}
    }
}

