/* **********************************
 * Name: Miles Aether
 * Class: CS241
 * Assignment: PA4
 * Description: This program takes input from the command line and transforms
 * 		it into hash code
 ********************************** */

#include <stdio.h>
#include <string.h>

int main( int argc, char *argv[] ) {

  if ( argc != 2 ) {
    printf ( "You must enter a single word on the command line\n" );
    return 1;  // Error code for operating system
  }

  char *theData = argv[1];

  unsigned int hashCode = 0;

  // this variable is used to capture the leftmost 4 bits of the hashCode
  unsigned int leftMostFourBits = 0;
 
  // loop over each char in the given input string and
  // update the value of the hash code based on this char
  int i;
  for ( i = 0; i < strlen(theData); i++ ) {

    char nextChar = theData[i];
    
    hashCode += (unsigned int)nextChar;
    if (i != strlen(theData) - 1) {
	leftMostFourBits = (hashCode >> 28) & 0xF;
	hashCode = hashCode << 4;
    	hashCode ^= (leftMostFourBits << 18);
    }


  }

  printf ( "The hash of %s = %u\n", argv[1], hashCode );

  return 0;   // success code returned to Operating System
}
