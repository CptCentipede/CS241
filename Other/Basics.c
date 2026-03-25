#include <stdio.h>
// This is for utilizing boolean
#include <stdbool.h> 

// Main is required in C
int main()
{
  // Simple print statement
  int stringToPrint;
  stringToPrint = printf("What is the return value of a printf");
  printf("It is = %d\n\n", stringToPrint);

  // Printing a %
  printf("We use the \\ to cancel the meaning of a char in a format specifier\n");
  printf("In this case the first backslash cancels the second backslash\n");
  printf("To print a percentage sign we must use two consecutive signs as below\n");
  printf("\"%%%%\", eg 92%%\n\n");

  //Printing various chars and ints
  char firstChar = 'a';
  char secondChar = 'A';
  int changeCaseInt = firstChar-secondChar;
    // Need to have a corresponding value for %
  //printf("Subtracting a minus A is = %d\n");
  printf("Subtracting a minus A is = %d\n", changeCaseInt);
    // Char has to be a single character, this would work if it were'3'
  //char charToPrint = '30';
  //printf("Can c be printed as a char? %c\n", charToPrint);
  long longNumToPrint = 12345678;
  printf("A long number %ld\n", longNumToPrint);
  char VOID = 'y';
  printf("Crazy C %c\n", VOID);
    // Cannot start var names with numbers
  //int 1var = 0;
  int Float = 11;
  printf("Print int \"Float\" %d\n\n", Float);
    // VOID and Float only work because they have different casing than void and float
  
  // Lower case to upper case
  char charFromInput;
  printf("Please enter a character\n");
    // This will allow you to get the character from the input
  charFromInput = getchar();
  if('a' <= charFromInput && charFromInput <= 'z')
  {
    // This puts the character as output
    putchar(charFromInput - ('a' - 'A'));
  } else {
    putchar(charFromInput);
  }
  printf("\n\n");

  // Test booleans
  _Bool first_Bool = 1;
  bool second_Bool = false;
  _Bool firstBool = 0;
  bool secondBool = true;
  if(second_Bool) 
  {
    printf("second_Bool is %d\n", second_Bool);
  } else {
    printf("second_Bool is false\n");
  }
  if(secondBool==true)
  {
    printf("secondBool is %b\n", secondBool);
  } else {
    printf("secondBool is %d iow false\n", secondBool);
  }
  if(first_Bool) 
  {
    printf("first_Bool is %d \n", first_Bool);
  } else {
    printf("first_Bool if false\n");
  }
  if(firstBool==true)
  {
    printf("firstBool is %b\n\n", firstBool);
  } else {
    printf("firstBool is %d iow false\n\n", firstBool);
  }
  
  // Addresses
  int intValue =25;
  printf("My address is %p\n", &intValue);
  printf("The size of the pointer in bits is %lu\n", sizeof(&intValue) * 8);

  // If else with input from terminal
  int mood;
  printf("How do you feel today from 1-10?");
    // Put the type you expect from the input and the address of where the 
    // variable you are storing it
  scanf("%d", &mood);
  if(mood > 6)
  {
    printf("I am glad you are happy today!");
  } else if ( 6 > mood && mood > 3 ) {
    printf("I hope your day gets better!");
  } else {
    printf("I'm sorry to hear that and I hope the challenges you face make you stronger");
  }

  // Need to have a return at the end (0 for success and any other value failure)
  return 0;
}
