#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <time.h> // used for command stuff
#include <dirent.h> // used for ls stuff 

/*
Mini shell CMD Line:
1. Prompts the user like '$' (scanf)
2. Commands to consider:
- Add num1 num2
- Sub num1 num2
- exit
- time (prints current time)

*/
void add_cmd(char **args);
void sub_cmd(char **args);
void exit_prog(char **args);
void time_func(char **args);
void my_ls(char **args);
void repeat(char **args);
void help_cmd(char** args);
void my_echo(char* args[]);
void mult_cmd(char** args);
void reverse(char* args[]);
void divide_cmd(char** args);
void swap(char *a, char *b);

typedef struct
{
    char *name;
    void (*func)(char **args);
} Command;
// declare struct with array of valid name and function calls


void swap(char *a, char *b)
{
    char temp;
    temp = *a; // save a
    *a = *b; // a has b value
    *b = temp;
}

void reverse(char* args[]){
    /*
    1. Take in strings. 
    2. Combine them into one string.
    3. Reverse Single string.

    Reversing String:
    1. Start backwards, take the last character and put it into a new string 
    2. Do that until you reach 0 aka the first index
    */

    char* string;
    
    int total_length = 0;
    int i = 1;
    while(args[i] != NULL)
    {
        total_length += strlen(args[i]);
        ++i;
    }

    string = (char*)malloc(total_length + i + 1); // allocate total space for string to print + null char; NOTE; i is the # of spaces in the string

    strcpy(string, args[1]); // copy first string to start off
    for(int j = 2; args[j] != NULL; ++j)
    {
        strcat(string, " "); // make sure there is spaces
        strcat(string, args[j]); // add string
    }
    // should be combined now
    printf("Combined String: %s\n", string); // Combined string

    // reversing string
    int right = strlen(string) - 1; // start at right-most index (exclude null char) 
    int left = 0; // start at the beginning

    while (left < right) // will end once at the middle
    {
        swap(&string[left], &string[right]);
        ++left; // go up
        --right; // go down
    }
    printf("Reversed String: %s\n", string);
    


}
void my_echo(char* args[])
{
    // args[0] = echo {DON'T USE}
    // args[i] = the strings to put together!
    char* string;
    int total_length = 0;
    int i = 1;
    while(args[i] != NULL)
    {
        total_length += strlen(args[i]);
        ++i;
    }
    string = (char*)malloc(total_length + i + 1); // allocate total space for string to print + null char; NOTE; i is the # of spaces in the string
    strcpy(string, args[1]); // copy first string to start off
    for(int j = 2; args[j] != NULL; ++j)
    {
        strcat(string, " "); // make sure there is spaces
        strcat(string, args[j]); // add string
    }

    printf("%s\n", string); // final string!
    free(string); // free memory
    string = NULL; // Optional but just to make reusability better
    
}
void help_cmd(char **args)
{
    // args[0] = "help"

    if(strcmp(args[0], "help") == 0)
    {
        char* list_commands[] = {"add <num1> <num2>", "sub <num1> <num2>", "exit", "time", "ls", "repeat <string> <num>"};
        for(size_t i = 0; i < sizeof(list_commands) / sizeof(list_commands[0]); ++i)
        {
            printf("%s\n", list_commands[i]);
        }
    }
}
void repeat(char **args)
{
    // args[1] = string to repeat
    // args[2] = number
    int num_reps = atoi(args[2]);
    for (int i = 0; i < num_reps; ++i)
    {
        printf("%s\n", args[1]);
    }
}

void my_ls(char **args)
{
    (void)args;
    struct dirent *de; // Pointer for directory entry

    // opendir() returns a pointer of DIR type.
    DIR *dr = opendir(".");

    if (dr == NULL) // opendir returns NULL if couldn't open directory
    {
        printf("Could not open current directory");
        return;
    }

    while ((de = readdir(dr)) != NULL)
        printf("%s\n", de->d_name);

    closedir(dr);
}

void time_func(char **args)
{
    (void)args;

    time_t mytime = time(NULL);
    char *time_str = ctime(&mytime);
    time_str[strlen(time_str) - 1] = '\0';
    printf("Current Time : %s\n", time_str);
}

void exit_prog(char **args)
{
    (void)args; // have to put there since im not using args here
    printf("Exiting...\n");
    exit(EXIT_SUCCESS);
}

void sub_cmd(char **args)
{
    int x, y;
        if(args[1] == NULL || args[2] == NULL)
    {
        printf("Error: Should be sub <num1> <num2>.\n");
        return;
    }
    x = atoi(args[1]); // first arg
    y = atoi(args[2]); // second arg
    printf("%d - %d = %d\n", x, y, x - y);
}

void mult_cmd(char** args){
    int x, y;
    if(args[1] == NULL || args[2] == NULL)
    {
        printf("Error: Should be mull <num1> <num2>.\n");
    }
    x = atoi(args[1]);
    y = atoi(args[2]);
    printf("%d * %d = %d\n", x, y, x * y);
}
void divide_cmd(char** args){
    if(args[1] == NULL || args[2] == NULL)
    {
        printf("Error: Should be div <num1> <num2>.\n");
    }
    int x, y;
    x = atoi(args[1]);
    y = atoi(args[2]); // keep an eye on this one

    if(y == 0)
    {
        printf("Error: Divide by 0.\n");
        return;
    }

    printf("%d / %d = %.2lf\n", x, y, (double)x / y);
    /*I could make this function work with doubles... Too lazy honestly.*/
}

void add_cmd(char **args)
{
    int x, y;
    if(args[1] == NULL || args[2] == NULL)
    {
        printf("Error: Should be add <num1> <num2>.\n");
        return;
    }
    x = atoi(args[1]); // first arg
    y = atoi(args[2]); // second arg
    printf("%d + %d = %d\n", x, y, x + y);
}
int main(void)
{

    Command valid_commands[] = {
        {"add", add_cmd},
        {"sub", sub_cmd},
        {"exit", exit_prog},
        {"time", time_func},
        {"ls", my_ls},
        {"repeat", repeat},
        {"help", help_cmd},
        {"echo", my_echo},
        {"mull", mult_cmd},
        {"div", divide_cmd},
        {"reverse", reverse}

        }; // valid commands with keyword + function call

    while (true)
    {
        char buffer[100]; // user input on command line
        printf("$ ");
        fgets(buffer, sizeof(buffer), stdin); // will be one string
        buffer[strcspn(buffer, "\n")] = '\0'; // removes \n with null char

        char *args[10]; // creates array of 10 string ptr (array of 10 strings)
        args[0] = strtok(buffer, " ");

        // Breaks the buffer into tokens so if it sees a " " within the buffer string, it will turn into a string which automatically adds a null terminator
        /*
        - ex: add 5 5 -> {'a','d','d',' ', '5', ' ', '5', '\0'}
        - args[0] = strtok(buffer, " "):
            - {'a','d','d','\0','5',' ','5','\0'} <-- starts at 'a' until we reach a space char
            Result: args[0] = "add" --> {'a','d','d','\0'}
        */

        int index = 1;
        while ((args[index] = strtok(NULL, " ")) != NULL)
        {
            index++;
        } // Same process with getting other args

        /*
        strtok(NULL, " ") != NULL: This means start off where it last left off in buffer
        // strtok remembers due using a static ptr so the chanegd buffer stayed around
        // This while loop ends when there is no more chars to put togethr into a string

        ex: add 5 5 -> {'a','d','d',' ', '5', ' ', '5', '\0'}
        args[1] = "5"
        args[2] = "5"
        */

        // for (int i = 0; args[i] != NULL; i++)
        // {
        //     printf("args[%d] = '%s'\n", i, args[i]);
        // }

        bool error_found = false;

        for (size_t i = 0; i < sizeof(valid_commands) / sizeof(valid_commands[0]); ++i)
        {
            if (strcmp(buffer, valid_commands[i].name) == 0)
            { // if it matches a command, it will initate it
                valid_commands[i].func(args);
                error_found = true;
                break;

            }
        }

        if(!error_found)
        {
            printf("Error!\n"); // error checking!
        }

    }




    // if(strcmp(user_input, "exit") == 0)
    // {
    //     printf("Exiting....\n");
    //     exit(EXIT_SUCCESS);
    // }

    return 0;
}