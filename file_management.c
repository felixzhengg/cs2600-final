/*
Group 10
Aris Sarkisian, Ethan Caoile, Felix Zheng, Micah Kang, Ricky Paque
CS 2600
*/
// Contributor: Ethan Caoile
#include <stdio.h>
#include <stdbool.h>
#include "AccountManagement.h"
#include <errno.h>
#include <limits.h> // for overflow check for long long

// file management: save and load account information from files

// save every account made in accounts array
void saveAccounts(const Account accounts[], int count)
{
    // open accounts.txt file for writing
    FILE *file = fopen("accounts.txt", "w");

    // case if file does not exist
    if (file == NULL)
    {
        perror("Could not open accounts.txt for writing");
        return;
    }

    // loop through each account and write to accounts.txt
    for (int i = 0; i < count; i++)
    {
        fprintf(file, "User %d:\n", i + 1);
        fprintf(file, "Account Number: %d\n", accounts[i].accountNumber);
        fprintf(file, "Name of user: %s\n", accounts[i].name);
        fprintf(file, "User balance: $%lld.%02lld\n",
                accounts[i].balanceCents / 100,
                accounts[i].balanceCents % 100);
        fprintf(file, "\n");
    }

    fclose(file);
}

// loads saved accounts from accounts.txt into the accounts array.
int loadAccounts(Account accounts[])
{
    Account temporaryAccount; // store current account
    int count = 0;            // keep track of how many accs loaded

    // open accounts.txt for reading
    FILE *file = fopen("accounts.txt", "r");

    // check if file opened
    if (file == NULL)
    {
        if (errno == ENOENT)
        {
            return 0; // first run, no saved file yet
        }
        perror("Could not open accounts.txt");
        return -1;
    }

    // read accs until the array is full or reading fails.
    while (count < MAX_ACCOUNTS)
    {

        int result; // store how many account fields successfully read for current acc

        long long dollars;
        int cents;

        result = fscanf(file,
                        "\nUser %*d:\n" // skip whitespace between records before matching user
                        "Account Number: %d\n"
                        "Name of user: %99[^\n]\n"
                        "User balance: $%lld.%2d",
                        &temporaryAccount.accountNumber,
                        temporaryAccount.name,
                        &dollars,
                        &cents);

        // stop loop if reading failed
        if (result != 4)
        {
            break;
        }

        // ensure balance is valid and does not overflow long long
        if (dollars < 0 || cents < 0 || cents > 99 ||
            dollars > (LLONG_MAX - cents) / 100)
        {
            fprintf(stderr, "Invalid balance in accounts.txt.\n");
            break;
        }

        temporaryAccount.balanceCents = dollars * 100 + cents;

        // store temporary acc in accounts array
        accounts[count] = temporaryAccount;

        count++;
    }

    fclose(file);

    // return num of accs loaded
    return count;
}

// edge cases ie if account does not exist
bool HasAccount(Account *account)
{
    if (account == NULL)
    {
        return false;
    }
    return true;
}

// add this in beginning of main
// count = loadAccounts(accounts);
