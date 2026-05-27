// Bank-account program using random-access file
// FEATURES:
// 1 - Create text file
// 2 - Update account
// 3 - Add new account
// 4 - Delete account
// 5 - Exit
// 6 - Search record by last name
// 7 - Display all records
// 8 - Account summary
// 9 - Transfer funds
// 10 - Sort accounts by balance

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// structure definition
struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
};

// function prototypes
unsigned int enterChoice(void);

void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);

void searchByName(FILE *fPtr);
void displayAllRecords(FILE *fPtr);
void accountSummary(FILE *fPtr);
void transferFunds(FILE *fPtr);
void sortAccountsByBalance(FILE *fPtr);

int main()
{
    FILE *cfPtr;
    unsigned int choice;

    // open file
    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        puts("credit.dat not found.");
        puts("Creating new file...");

        cfPtr = fopen("credit.dat", "wb+");

        if (cfPtr == NULL)
        {
            puts("Unable to create file.");
            exit(1);
        }

        // initialize file with 100 blank records
        struct clientData blankClient = {0, "", "", 0.0};

        int i;

        for (i = 0; i < 100; i++)
        {
            fwrite(&blankClient,
                   sizeof(struct clientData),
                   1,
                   cfPtr);
        }

        rewind(cfPtr);
    }

    // menu loop
    while ((choice = enterChoice()) != 5)
    {
        switch (choice)
        {
        case 1:
            textFile(cfPtr);
            break;

        case 2:
            updateRecord(cfPtr);
            break;

        case 3:
            newRecord(cfPtr);
            break;

        case 4:
            deleteRecord(cfPtr);
            break;

        case 6:
            searchByName(cfPtr);
            break;

        case 7:
            displayAllRecords(cfPtr);
            break;

        case 8:
            accountSummary(cfPtr);
            break;

        case 9:
            transferFunds(cfPtr);
            break;

        case 10:
            sortAccountsByBalance(cfPtr);
            break;

        default:
            puts("Invalid choice.");
            break;
        }
    }

    fclose(cfPtr);

    return 0;
}

// create formatted text file
void textFile(FILE *readPtr)
{
    FILE *writePtr;

    struct clientData client = {0, "", "", 0.0};

    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        puts("File could not be created.");
        return;
    }

    rewind(readPtr);

    fprintf(writePtr,
            "%-6s%-16s%-11s%10s\n",
            "Acct",
            "Last Name",
            "First Name",
            "Balance");

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 readPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            fprintf(writePtr,
                    "%-6u%-16s%-11s%10.2f\n",
                    client.acctNum,
                    client.lastName,
                    client.firstName,
                    client.balance);
        }
    }

    fclose(writePtr);

    puts("accounts.txt created successfully.");
}

// update account
void updateRecord(FILE *fPtr)
{
    unsigned int account;
    double transaction;

    struct clientData client = {0, "", "", 0.0};

    printf("Enter account number (1-100): ");
    scanf("%u", &account);

    if (account < 1 || account > 100)
    {
        puts("Invalid account number.");
        return;
    }

    fseek(fPtr,
          (account - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        puts("Account does not exist.");
    }
    else
    {
        printf("Current Balance: %.2f\n",
               client.balance);

        printf("Enter amount (+ deposit / - withdraw): ");
        scanf("%lf", &transaction);

        client.balance += transaction;

        fseek(fPtr,
              -sizeof(struct clientData),
              SEEK_CUR);

        fwrite(&client,
               sizeof(struct clientData),
               1,
               fPtr);

        printf("Updated Balance: %.2f\n",
               client.balance);
    }
}

// add new account
void newRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    unsigned int accountNum;

    printf("Enter new account number (1-100): ");
    scanf("%u", &accountNum);

    if (accountNum < 1 || accountNum > 100)
    {
        puts("Invalid account number.");
        return;
    }

    fseek(fPtr,
          (accountNum - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum != 0)
    {
        puts("Account already exists.");
    }
    else
    {
        printf("Enter lastname firstname balance:\n");

        scanf("%14s %9s %lf",
              client.lastName,
              client.firstName,
              &client.balance);

        client.acctNum = accountNum;

        fseek(fPtr,
              (accountNum - 1) * sizeof(struct clientData),
              SEEK_SET);

        fwrite(&client,
               sizeof(struct clientData),
               1,
               fPtr);

        puts("Account created successfully.");
    }
}

// delete account
void deleteRecord(FILE *fPtr)
{
    struct clientData client;
    struct clientData blankClient = {0, "", "", 0.0};

    unsigned int accountNum;

    printf("Enter account number to delete: ");
    scanf("%u", &accountNum);

    if (accountNum < 1 || accountNum > 100)
    {
        puts("Invalid account number.");
        return;
    }

    fseek(fPtr,
          (accountNum - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&client,
          sizeof(struct clientData),
          1,
          fPtr);

    if (client.acctNum == 0)
    {
        puts("Account does not exist.");
    }
    else
    {
        fseek(fPtr,
              (accountNum - 1) * sizeof(struct clientData),
              SEEK_SET);

        fwrite(&blankClient,
               sizeof(struct clientData),
               1,
               fPtr);

        puts("Account deleted successfully.");
    }
}

// search account by last name
void searchByName(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    char searchName[15];

    int found = 0;

    printf("Enter last name to search: ");
    scanf("%14s", searchName);

    rewind(fPtr);

    printf("\n%-6s%-16s%-11s%10s\n",
           "Acct",
           "Last Name",
           "First Name",
           "Balance");

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr) == 1)
    {
        if (client.acctNum != 0 &&
            strcmp(client.lastName, searchName) == 0)
        {
            printf("%-6u%-16s%-11s%10.2f\n",
                   client.acctNum,
                   client.lastName,
                   client.firstName,
                   client.balance);

            found = 1;
        }
    }

    if (!found)
    {
        puts("No matching records found.");
    }
}

// display all accounts
void displayAllRecords(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    int count = 0;

    rewind(fPtr);

    printf("\n%-6s%-16s%-11s%10s\n",
           "Acct",
           "Last Name",
           "First Name",
           "Balance");

    printf("--------------------------------------------------\n");

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            printf("%-6u%-16s%-11s%10.2f\n",
                   client.acctNum,
                   client.lastName,
                   client.firstName,
                   client.balance);

            count++;
        }
    }

    printf("--------------------------------------------------\n");

    printf("Total Accounts: %d\n", count);
}

// account summary
void accountSummary(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};

    int totalAccounts = 0;

    double totalBalance = 0.0;

    double highestBalance = -1;
    double lowestBalance = 999999999;

    struct clientData richest;
    struct clientData poorest;

    rewind(fPtr);

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            totalAccounts++;

            totalBalance += client.balance;

            if (client.balance > highestBalance)
            {
                highestBalance = client.balance;
                richest = client;
            }

            if (client.balance < lowestBalance)
            {
                lowestBalance = client.balance;
                poorest = client;
            }
        }
    }

    printf("\n========== ACCOUNT SUMMARY ==========\n");

    if (totalAccounts == 0)
    {
        puts("No accounts available.");
    }
    else
    {
        printf("Total Accounts : %d\n",
               totalAccounts);

        printf("Total Balance  : %.2f\n",
               totalBalance);

        printf("Average Balance: %.2f\n",
               totalBalance / totalAccounts);

        printf("Highest Balance: %.2f (%s %s)\n",
               richest.balance,
               richest.firstName,
               richest.lastName);

        printf("Lowest Balance : %.2f (%s %s)\n",
               poorest.balance,
               poorest.firstName,
               poorest.lastName);
    }

    printf("=====================================\n");
}

// transfer funds
void transferFunds(FILE *fPtr)
{
    unsigned int fromAcct;
    unsigned int toAcct;

    double amount;

    struct clientData fromClient = {0, "", "", 0.0};
    struct clientData toClient = {0, "", "", 0.0};

    printf("Enter source account number: ");
    scanf("%u", &fromAcct);

    printf("Enter destination account number: ");
    scanf("%u", &toAcct);

    if (fromAcct == toAcct)
    {
        puts("Both accounts cannot be same.");
        return;
    }

    // source account
    fseek(fPtr,
          (fromAcct - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&fromClient,
          sizeof(struct clientData),
          1,
          fPtr);

    // destination account
    fseek(fPtr,
          (toAcct - 1) * sizeof(struct clientData),
          SEEK_SET);

    fread(&toClient,
          sizeof(struct clientData),
          1,
          fPtr);

    if (fromClient.acctNum == 0)
    {
        puts("Source account not found.");
        return;
    }

    if (toClient.acctNum == 0)
    {
        puts("Destination account not found.");
        return;
    }

    printf("Enter amount to transfer: ");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        puts("Invalid amount.");
        return;
    }

    if (amount > fromClient.balance)
    {
        puts("Insufficient balance.");
        return;
    }

    fromClient.balance -= amount;
    toClient.balance += amount;

    // update source
    fseek(fPtr,
          (fromAcct - 1) * sizeof(struct clientData),
          SEEK_SET);

    fwrite(&fromClient,
           sizeof(struct clientData),
           1,
           fPtr);

    // update destination
    fseek(fPtr,
          (toAcct - 1) * sizeof(struct clientData),
          SEEK_SET);

    fwrite(&toClient,
           sizeof(struct clientData),
           1,
           fPtr);

    puts("Transfer successful.");
}

// sort accounts by balance
void sortAccountsByBalance(FILE *fPtr)
{
    struct clientData clients[100];

    struct clientData temp;
    struct clientData client;

    int count = 0;

    int i, j;

    rewind(fPtr);

    while (fread(&client,
                 sizeof(struct clientData),
                 1,
                 fPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            clients[count] = client;
            count++;
        }
    }

    if (count == 0)
    {
        puts("No accounts found.");
        return;
    }

    // sort descending
    for (i = 0; i < count - 1; i++)
    {
        for (j = i + 1; j < count; j++)
        {
            if (clients[i].balance < clients[j].balance)
            {
                temp = clients[i];
                clients[i] = clients[j];
                clients[j] = temp;
            }
        }
    }

    printf("\n===== SORTED ACCOUNTS BY BALANCE =====\n");

    printf("%-6s%-16s%-11s%10s\n",
           "Acct",
           "Last Name",
           "First Name",
           "Balance");

    printf("--------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-6u%-16s%-11s%10.2f\n",
               clients[i].acctNum,
               clients[i].lastName,
               clients[i].firstName,
               clients[i].balance);
    }

    printf("--------------------------------------------------\n");
}

// menu
unsigned int enterChoice(void)
{
    unsigned int choice;

    printf("\n========== BANK ACCOUNT MENU ==========\n");

    printf("1  - Create text file\n");
    printf("2  - Update account\n");
    printf("3  - Add new account\n");
    printf("4  - Delete account\n");
    printf("5  - Exit\n");
    printf("6  - Search by last name\n");
    printf("7  - Display all accounts\n");
    printf("8  - Account summary\n");
    printf("9  - Transfer funds\n");
    printf("10 - Sort accounts by balance\n");

    printf("Enter choice: ");

    scanf("%u", &choice);

    return choice;
}