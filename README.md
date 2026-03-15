# Final Project
## Name and Student Number
Curtis Edwards - 101346818

## Description:
This project is a C program that simulates hunters moving through rooms, tracking their paths, and collecting evidence. It demonstrates several core programming concepts, including bitwise operations for handling evidence, string processing for names, structures and pointers for representing hunters and rooms, dynamic memory allocation for linked lists and resizable arrays, and a Makefile for building the project. Overall, it serves as a practical application of key topics such as memory management, data structures, and modular C design. This program is SINGLE-THREADED.

## Files:
* **main.c**
* Has the simulation loop 
* **defs.h**
* Has data and structure definitions 
* **helpers.c**
* Has the provided helper functions, as well as some miscellaneous helper functions
* **helpers.h**
* Contains function documentation for helpers.c
* **ghost.c**
* Has helper functions accociated with the ghost entitiy
* **ghost.h**
* Contains function documentation for ghost.c
* **hunters.c**
* Has helper functions accociated with the hunter and hunter collection entitiy
* **hunters.h**
* Contains function documentation for hunters.c
* **Makefile**
* Builds the code into an executable

## Compilation and Execution
Assuming all the files above are in your current directory, entering ***Make***
into the command line will create an executable file called ***final_project***.  Entering  ***./final_project*** into the command line will run the program.
Alternatively, entering  ***valgrind --leak-check=full ./final_project***  will run the program aswell as check if there are any memory leaks.
