#include <stdio.h>

int main()
{
    int pin = 1234, enteredPin;
    int choice, count = 0, i, attempt;

    float balance = 5000, amount;
    float dailyLimit = 10000, totalWithdrawn = 0;

    float transAmount[50], transBalance[50];
    int transType[50];

    printf("===== ATM SYSTEM =====\n");

    /* PIN verification */
    for (attempt = 1; attempt <= 3; attempt++)
    {
        printf("Enter PIN: ");
        scanf("%d", &enteredPin);

        if (enteredPin == pin)
        {
            printf("\nLogin Successful!\n");
            break;
        }
        else
        {
            printf("Incorrect PIN!\n");
            printf("Attempts remaining: %d\n", 3 - attempt);
        }
    }

    if (enteredPin == pin)
    {
        printf("Current Balance: Rs. %.2f\n", balance);

        do
        {
            printf("\n===== ATM MENU =====\n");
            printf("1. Check Balance\n");
            printf("2. Deposit\n");
            printf("3. Withdraw\n");
            printf("4. Exit\n");

            printf("Enter your choice: ");
            scanf("%d", &choice);

            switch(choice)
            {
                case 1:
                    printf("Current Balance: Rs. %.2f\n",
                           balance);
                    break;

                case 2:
                    printf("Enter deposit amount: ");
                    scanf("%f", &amount);

                    if (amount > 0 && count < 50)
                    {
                        balance = balance + amount;

                        transType[count] = 1;
                        transAmount[count] = amount;
                        transBalance[count] = balance;

                        count++;

                        printf("Deposit Successful!\n");
                        printf("New Balance: Rs. %.2f\n",
                               balance);
                    }
                    else
                    {
                        printf("Invalid amount or log full!\n");
                    }
                    break;

                case 3:
                    printf("Enter withdrawal amount: ");
                    scanf("%f", &amount);

                    if (amount > 0 &&
                        amount == (int)amount &&
                        (int)amount % 100 == 0 &&
                        amount <= balance &&
                        amount <= dailyLimit - totalWithdrawn &&
                        count < 50)
                    {
                        balance = balance - amount;
                        totalWithdrawn = totalWithdrawn + amount;

                        transType[count] = 2;
                        transAmount[count] = amount;
                        transBalance[count] = balance;

                        count++;

                        printf("Withdrawal Successful!\n");
                        printf("New Balance: Rs. %.2f\n",
                               balance);
                        printf("Daily limit remaining: Rs. %.2f\n",
                               dailyLimit - totalWithdrawn);
                    }
                    else
                    {
                        printf("Invalid withdrawal!\n");
                        printf("Check amount, balance, daily limit "
                               "or transaction log.\n");
                    }
                    break;

                case 4:
                    printf("\nThank you for using ATM!\n");
                    break;

                default:
                    printf("Invalid Choice!\n");
            }

        } while (choice != 4);

        /* Transaction history */
        printf("\n===== TRANSACTION HISTORY =====\n");
        printf("S.No  Type       Amount      Balance\n");

        for (i = 0; i < count; i++)
        {
            if (transType[i] == 1)
                printf("%-5d Deposit    ", i + 1);
            else
                printf("%-5d Withdraw   ", i + 1);

            printf("%.2f      %.2f\n",
                   transAmount[i], transBalance[i]);
        }
    }
    else
    {
        printf("\nATM LOCKED! Too many incorrect PIN attempts.\n");
    }

    return 0;
}