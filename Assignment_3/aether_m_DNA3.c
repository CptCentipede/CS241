/* ******************
 * Miles Aether
 * PA#3
 * Description: This program takes an input file, calculates the longest run of each character as
 *   well as the percentage that character is present in the file and writes this to an output
 *   file
 * ******************/

#include <stdlib.h>
#include <stdio.h>

int main(void){

  double aCount = 0;
  double cCount = 0;
  double gCount = 0;
  double tCount = 0;
  double totalCount = 0;

  int currentRunA = 0;
  int currentRunC = 0;
  int currentRunG = 0;
  int currentRunT = 0;

  int longestRunA = 0;
  int longestRunC = 0;
  int longestRunG = 0;
  int longestRunT = 0;

  char inputChar;

  while( ( inputChar = getchar() ) != EOF){
    if(inputChar == ' ' && inputChar == '\n' && inputChar == '\t') {
      continue;

    } else if(inputChar == 'A' || inputChar == 'a' || inputChar == 'C' || inputChar == 'c' ||
              inputChar == 'G' || inputChar == 'g' || inputChar == 'T' || inputChar == 't') {
      
      switch(inputChar){
        case 'A':
	case 'a':
	  aCount++;
          currentRunA++;

	  if(currentRunA > longestRunA) {
	    longestRunA = currentRunA;
	  }

	  currentRunC = 0;
	  currentRunG = 0;
	  currentRunT = 0;
	  break;

	case 'C':
	case 'c':
	  cCount++;
	  currentRunC++;
	  
	  if(currentRunC > longestRunC) {
	    longestRunC = currentRunC;
	  }

	  currentRunA = 0;
	  currentRunG = 0;
	  currentRunT = 0;
	  break;

	case 'G':
	case 'g':
	  gCount++;
	  currentRunG++;

	  if(currentRunG > longestRunG) {
	    longestRunG = currentRunG;
	  }

	  currentRunA = 0;
	  currentRunC = 0;
	  currentRunT = 0;
	  break;
	 
	 case 'T':
	 case 't':
	   tCount++;
	   currentRunT++;
	  
	   if(currentRunT > longestRunT) {
	     longestRunT = currentRunT;
	   }
	  
	   currentRunA = 0;
	   currentRunC = 0;
	   currentRunG = 0;
	   break;
      }
    } else {
      exit (1);
    }
  }

  totalCount = aCount + cCount + gCount + tCount;

  if( totalCount == 1 ) {
    printf("The DNA sequence has 1 base\n\n");
  } else {
    printf("The DNA sequence has %d bases\n\n", (int)totalCount);
  }

  if(longestRunA > 1) {
    printf("%6.2f%% of the bases are A and its longest run has %d repetitions\n", 
      (aCount/totalCount)*100, longestRunA);
  } else {
    printf("%6.2f%% of the bases are A and its longest run has only 1 occurence\n", 
      (aCount/totalCount)*100);
  }

  if(longestRunC > 1){
    printf("%6.2f%% of the bases are C and its longest run has %d repetitions\n", 
      (cCount/totalCount)*100, longestRunC);
  } else {
    printf("%6.2f%% of the bases are C and its longest run has only 1 occurence\n",
      (cCount/totalCount)*100);
  }

  if(longestRunG > 1){
    printf("%6.2f%% of the bases are G and its longest run has %d repetitions\n", 
      (gCount/totalCount)*100, longestRunG);
  } else {
    printf("%6.2f%% of the bases are G and its longest run has only 1 occurence\n",
      (gCount/totalCount)*100);   
  }

  if(longestRunT > 1) {
    printf("%6.2f%% of the bases are T and its longest run has %d repetitions\n", 
      (tCount/totalCount)*100, longestRunT);
  } else {
    printf("%6.2f%% of the bases are T and its longest run has only 1 occurence\n", 
      (tCount/totalCount)*100);
  }

  exit (0);
}  
 
