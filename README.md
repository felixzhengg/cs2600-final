# CS 2600 Banking Simulator

Group 10: Aris Sarkisian, Ethan Caoile, Felix Zheng, Micah Kang, Ricky Paque

## PURPOSE

The Banking Simulator is a command-line program written in C for CS 2600. It is intended to model basic banking functions. Users are able to use a menu that allows them to create and view accounts, deposit, withdraw, transfer money, and view transaction history.

## HOW TO USE

### Compilation
This project is intended to run on Ubuntu using GCC.

From the project folder, compile the program by entering:

make

Then run the executable by entering the command:

./banking

The program will display a numbered menu upon running. Start by selecting the account option and creating an account, which will then assign the user a number that will allow the user to conduct transactions and view transaction histories. 

Enter transaction amounts in dollar format, such as "15.50". Transfers require two different accounts, and the sending account must have enough money in their balance to complete the transfer.

The program creates and stores account information in accounts.txt and transactions.txt. Run the program from the same project folder each time so that it can find the saved data.


