# Group 10
# Aris Sarkisian, Ethan Caoile, Felix Zheng, Micah Kang, Ricky Paque
# CS 2600 Final Project

banking: uiMenu.c accounts.c transactions.c file_management.c history.c input.c
	gcc -o banking uiMenu.c accounts.c transactions.c file_management.c history.c input.c
