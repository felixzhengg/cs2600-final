/*
Group 10
Aris Sarkisian, Ethan Caoile, Felix Zheng, Micah Kang, Ricky Paque
CS2600
*/
#include <stdio.h>
#include "AccountManagement.h"
#include "transactions.h"
#include "file_management.h"
#include "history.h"
#include "input.h"

static int selectAccount(const Account accounts[], int count,
                         const char *prompt)
{
    int number;
    if (readInteger(prompt, &number) != 1)
    {
        return -1;
    }
    int index = findAccount(accounts, count, number);
    if (index == -1)
    {
        printf("Account not found.\n");
    }
    return index;
}

static void accountMenu(Account accounts[], int *count)
{
    for (;;)
    {
        int choice;
        printf("\n1. Create account\n2. View account\n3. View all current accounts\n4. Back\n");
        int result = readInteger("Option: ", &choice);
        if (result == -1)
        {
            return;
        }
        if (result == 0)
        {
            continue;
        }
        switch (choice)
        {
        case 1:
            if (createAccount(accounts, count))
            {
                saveAccounts(accounts, *count);
            }
            break;
        case 2:
            viewAccount(accounts, *count);
            break;
        case 3:
            printf("\n===== All Current Accounts =====\n");
            
            if (*count == 0) {
                printf("No accounts yet.\n");
            }

            for (int i = 0; i < *count; i++) {
                printf("User %d:\n", i + 1);
                printf("Account Number: %d\n", accounts[i].accountNumber);
                printf("Name of user: %s\n", accounts[i].name);
                printf("User balance: $%lld.%02lld\n\n",
                    accounts[i].balanceCents / 100,
                    accounts[i].balanceCents % 100);
            }
            break;
        case 4:
            return;
        default:
            printf("Not an option.\n");
        }
    }
}

static void transactionMenu(Account accounts[], int count, int choice)
{
    int index = selectAccount(accounts, count, "Enter account number: ");
    if (index == -1)
    {
        return;
    }
    int receiver = -1;
    if (choice == 4)
    {
        receiver = selectAccount(accounts, count,
                                 "Enter receiving account number: ");
        if (receiver == -1)
        {
            return;
        }
    }
    long long amountCents;
    if (readAmount("Enter amount in dollars (example 25.50): ",
                   &amountCents) != 1)
    {
        return;
    }
    int success = 0;
    if (choice == 2)
    {
        success = deposit(&accounts[index], amountCents);
    }
    else if (choice == 3)
    {
        success = withdraw(&accounts[index], amountCents);
    }
    else if (choice == 4)
    {
        success = transfer(&accounts[index], &accounts[receiver], amountCents);
    }
    if (success)
    {
        saveAccounts(accounts, count);
        printf("Transaction completed.\n");
    }
    else
    {
        printf("Transaction rejected. Check the balance, amount, and accounts.\n");
    }
}

static void historyMenu(const Account accounts[], int count)
{
    int index = selectAccount(accounts, count,
                              "Enter account number: ");

    if (index == -1)
    {
        return;
    }

    viewHistory(accounts[index].accountNumber);
}

static void printMenu()
{
    printf("\n===== Select Option =====\n");
    printf("1. Account (Create/View)\n");
    printf("2. Deposit\n");
    printf("3. Withdraw\n");
    printf("4. Transfer\n");
    printf("5. Transaction History\n");
    printf("6. Quit\n");
}

int main()
{
    Account accounts[MAX_ACCOUNTS];
    int count = loadAccounts(accounts);

    if (count < 0)
    {
        return 1; // loading failed, loadAccounts already reported the error (returned -1).
    }

    printf("\n\n========================================\n");
    printf("   Welcome to the Banking Simulator\n");
    printf("========================================\n");
    printf("Made by: Ethan Caoile, Micah Kang, Ricky Paque,\n");
    printf("Aris Sarkisian, and Felix Zheng\n\n");

    int quit = 0;

    while (!quit)
    {
        int x = 0;

        printMenu();
        int result = readInteger("Option: ", &x);

        if (result == -1)
        {
            break;
        }

        if (result == 0)
        {
            continue;
        }
        if (x == 1)
        {
            accountMenu(accounts, &count);
        }
        else if (x == 2)
        {
            transactionMenu(accounts, count, 2);
        }
        else if (x == 3)
        {
            transactionMenu(accounts, count, 3);
        }
        else if (x == 4)
        {
            transactionMenu(accounts, count, 4);
        }
        else if (x == 5)
        {
            historyMenu(accounts, count);
        }
        else if (x == 6)
        {
            printf("Quitting\n");
            quit = 1;
        }
        else
        {
            printf("Not an option.\n");
        }
    }
return 0;
}
