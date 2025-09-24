#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int acc_num;
    int passward;
    float balance;
} acc;

void create_acc();
void login();

int main() {
    int choice;
    do {
        printf("\n---------WELCOME TO VIKAS ATM----------\n");
        printf("0. EXIT\n1. CREATE AN ACCOUNT\n2. LOGIN\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 0:
                printf("\n---------------- THANK YOU FOR USING VIKAS ATM ---------------------\n") ;
                printf("Exiting...\n");
                exit(0);
            case 1: 
                create_acc();
                break;
            case 2:                           
                login();
                break;
            default:
                printf("Invalid option\n");   
        }

        printf("Enter 1 to continue or 0 to exit: "); 
        scanf("%d",&choice);
        if(choice == 0) 
       {
        printf("\n---------------- THANK YOU FOR USING VIKAS ATM ---------------------\n") ;
        printf("Exiting...\n");
         
       }
    } while(choice);
    return 0;
}

/* -------------------- CREATE ACCOUNT -------------------- */
void create_acc() {
    printf("\n--- Create Account ---\n");

    acc new;
    int last_num, chance = 0;

    FILE *fptr = fopen("last_acc_num.txt","r");
    if(fptr == NULL) {
        printf("Error in opening last_acc_num.txt\n");
        exit(1);
    }
    fscanf(fptr,"%d",&last_num);
    fclose(fptr);

    new.acc_num = last_num + 1;
    printf("Your account number: %d\n", new.acc_num);

    printf("Set a strong password: ");
    scanf("%d", &new.passward);

    while(chance < 3) {
        printf("Enter the initial deposit (>500): ");
        scanf("%f", &new.balance);

        if(new.balance >= 500) break;
        else {
            printf("Minimum balance is 500\n");
            chance++; 
        }    
    }

    if (new.balance < 500) {
        printf("Account creation failed\n");
        return;
    }

    // Save in text file
    fptr = fopen("acc.txt","a");
    if(fptr == NULL) {
        printf("Error in opening acc.txt\n");
        exit(1);
    }
    fprintf(fptr, "%d %d %.2f\n", new.acc_num, new.passward, new.balance);
    fclose(fptr);

    // Save in binary file
    fptr = fopen("acc.dat","ab");
    if(fptr == NULL) {
        printf("Error in opening acc.dat\n");
        exit(1);
    }
    fwrite(&new, sizeof(acc), 1, fptr);
    fclose(fptr);

    // Update last account number
    fptr = fopen("last_acc_num.txt","w");
    if(fptr == NULL) {
        printf("Error in updating last_acc_num.txt\n");
        exit(1);
    }
    fprintf(fptr, "%d", new.acc_num);
    fclose(fptr);

    printf("Account created successfully\n\n");
}

/* -------------------- LOGIN -------------------- */
void login() {
    printf("\n--- Login ---\n");

    acc account;
    int acc_num, choice = 0, cash = 0;

    printf("Enter your account number: ");
    scanf("%d", &acc_num);

    FILE *fptr = fopen("acc.dat","rb+");
    if(fptr == NULL) {
        printf("Error in opening acc.dat\n");
        exit(1);
    }

    while(fread(&account, sizeof(acc), 1, fptr)) {
        if(acc_num == account.acc_num) {
            // Password check
            int attempts = 3, matched = 0, entered_pass;
            while (attempts--) {
                printf("Enter password: ");
                scanf("%d", &entered_pass);

                if (entered_pass == account.passward) {
                    matched = 1;
                    break;
                } else {
                    printf("Incorrect password. ");
                    if (attempts > 0)
                        printf("Try again (%d attempts left).\n", attempts);
                }
            }

            if (!matched) {
                printf("Too many incorrect attempts\n");
                fclose(fptr);
                return;
            }

            // Logged in
            do {
                printf("\nLOGIN SUCCESSFUL\n");
                printf("0. EXIT\n1. CHECK BALANCE\n2. DEPOSIT\n3. WITHDRAW\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                switch(choice) {
                    case 0:
                        printf("Exiting...\n");
                        exit(0);

                    case 1:
                        printf("Current Balance: %.2f\n", account.balance);
                        break;

                    case 2:
                        printf("Enter amount to deposit: ");
                        scanf("%d", &cash);
                        if(cash <= 0) {
                            printf("Invalid deposit amount\n");
                            break;
                        }
                        account.balance += cash;
                        printf("%d deposited successfully\n", cash);
                        printf("Current Balance: %.2f\n", account.balance);
                        break;

                    case 3:
                        printf("Enter amount to withdraw: ");
                        scanf("%d", &cash);
                        if(cash <= 0) {
                            printf("Invalid withdraw amount\n");
                            break;
                        }
                        if(account.balance - cash < 500) {
                            printf("Minimum balance of 500 must be maintained\n");
                            break;
                        }
                        account.balance -= cash; 
                        printf("%d withdrawn successfully\n", cash);
                        printf("Current Balance: %.2f\n", account.balance); 
                        break;

                    default:
                        printf("Invalid option\n");
                        break;      
                }

                // Update in binary file
                fseek(fptr, -sizeof(acc), SEEK_CUR);
                fwrite(&account, sizeof(acc), 1, fptr);

                // Sync text file
                acc temp;
                FILE *oldf = fopen("acc.txt", "r");
                FILE *newf = fopen("temp.txt", "w");

                while (fscanf(oldf, "%d %d %f", &temp.acc_num, &temp.passward, &temp.balance) == 3) {
                    if (temp.acc_num == account.acc_num) {
                        fprintf(newf, "%d   %d   %.2f\n", account.acc_num, account.passward, account.balance);
                    } else {
                        fprintf(newf, "%d   %d   %.2f\n", temp.acc_num, temp.passward, temp.balance);
                    }
                }

                fclose(oldf);
                fclose(newf);

                remove("acc.txt");
                rename("temp.txt", "acc.txt");

                printf("\nEnter 1 to continue or 0 to logout: "); 
                scanf("%d", &choice);

            } while(choice);

            fclose(fptr);
            return;
        }
    }

    fclose(fptr);
    printf("Account does not exist\n");
}
