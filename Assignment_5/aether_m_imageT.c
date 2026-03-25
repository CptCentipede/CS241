/* **********************************************************************************
 * Name: Miles Aether
 * Class: CS241
 * Assignment: PA5
 * Description: This program receives input from standard input as well as from the 
 *              command line, transforming these images with invert, flip direction,
 *              or remove * if there are no adjacent * in the surrounding area. The
 *              images will be provided via standard input and the type of 
 *              transformation via command line. Each type of transformation will be
 *              done by differing functions then be displayed via standard output in 
 *              main.
 ************************************************************************************ */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#define EXIT_CODE_BAD_INPUT_FILE 1
#define EXIT_CODE_BAD_CMD_LINE   2

int size; // number of rows/cols in the image

void getSize( int *size );
void getOrigImage( int origImage[][size] );
void copyImage( int picture[][size], int result[][size] );
void outputImage( int picture[][size] );
bool inBounds ( int row, int col );
void invert( int picture[][size], int result[][size] );
void rotate( int picture[][size], int result[][size] );
void flipVer( int picture[][size], int result[][size] );
void removeRedEye( int picture[][size], int result[][size] );


int main(int argc, char *argv[]) {

        // Get the integer that will be the size of the rows and columns
        getSize(&size);

        // Allocate memory for the original and result images
        int (*origImage)[size] = malloc(sizeof(int[size][size]));
        int (*resultImage)[size] = malloc(sizeof(int[size][size]));

        // Get the original image
        getOrigImage(origImage);

        // If there are arguments iterate over arguments and conduct in order
        for (int i = 1; i < argc; i++) {
		
		// For inverting picture
                if (strcmp(argv[i], "inv") == 0) {
                        invert(origImage, resultImage);
                        copyImage(resultImage, origImage);
		// For flipping image horizontal or vertical
                } else if (strcmp(argv[i], "flip") == 0) {
                        if (i+1 >= argc) exit(EXIT_CODE_BAD_CMD_LINE);
                        char nextArg = argv[++i][0];
                        switch (nextArg) {
                                case 'H':
                                case 'h':
                                        rotate(origImage, resultImage);
                                        copyImage(resultImage, origImage);
                                      
                                        rotate(origImage, resultImage);
                                        copyImage(resultImage, origImage);
                                      
                                        flipVer(origImage, resultImage);
                                      break;
                                case 'V':
                                case 'v':
                                        flipVer(origImage, resultImage);
                                      break;
                                default:
                                      exit(EXIT_CODE_BAD_CMD_LINE);
                        }

                        copyImage(resultImage, origImage);
		// For removing red eyes from pictures
                } else if (strcmp(argv[i], "redeye") == 0) {
                        removeRedEye(origImage, resultImage);
                        copyImage(resultImage, origImage);
                // For arguments that are not valid input
		} else {
                        exit(EXIT_CODE_BAD_CMD_LINE);
                }

        }

        // Print image to the terminal
        outputImage(origImage);

        // Free up the allocated memory
        free(origImage);
        free(resultImage);

        return 0;
}

// Function for getting the size of the array from standard input
void getSize(int *size) {
        if (scanf("%d", size) != 1 || *size <= 0){
                exit(EXIT_CODE_BAD_INPUT_FILE);
        }

	// To verify the only character after the size is a new line
	char nextChar = getchar();
	if (nextChar != '\n') {
		exit(EXIT_CODE_BAD_INPUT_FILE);
	}
}

// Function for getting the original image and storing it in the array
void getOrigImage( int origImage[][size] ) {
        for (int i=0; i<size; i++) {
                for (int j=0; j<size; j++) {
                        int charForArray = getchar();
                
                        if (charForArray != '*' && charForArray != ' ') {
                                exit(EXIT_CODE_BAD_INPUT_FILE);
                        }
                        origImage[i][j] = charForArray;
                }

		// To verify the only character after the all but last row
		// is a new line
                if (i != size-1) {
                        int nextLine = getchar();
                        if (nextLine != '\n') {
                                exit(EXIT_CODE_BAD_INPUT_FILE);
                        }
                }
        }
}

// Function to copy one array into another
void copyImage( int picture[][size], int result[][size] ) {
        for (int i=0; i<size ; i++) {
                for (int j=0; j<size; j++) {
                        result[i][j] = picture[i][j];
                }
        }
}

// Function that outputs the array to standard output
void outputImage( int picture[][size] ) {
        for (int i=0; i<size; i++) {
                for (int j=0; j<size; j++) {
                        putchar((char)picture[i][j]);
                }
                putchar('\n');
        }
}

// Function that verifies the indices is in bounds of the array for redeye
bool inBounds( int row, int col ) {
        return (row >= 0 && row < size && col >=0 && col < size);
}

// Function that changes * to space and vice versa
void invert( int picture[][size], int result[][size] ) {
        for (int i=0; i<size ; i++) {
                for (int j=0; j<size; j++) {
                        if (picture[i][j] == ' ') result[i][j] = '*';
                        else result[i][j] = ' ';
                }
        }
}

// Function that rotates array 90 degrees
void rotate( int picture[][size], int result[][size] ) {
        for (int i=0; i<size ; i++) {
                for (int j=0; j<size; j++) {
                        result[j][size - 1 - i] = picture[i][j];
                }
        }
}

// Function that flips the array vertically
void flipVer( int picture[][size], int result[][size] ) {
        for (int i=0; i<size ; i++) {
                for (int j=0; j<size; j++) {
                        result[size - 1 - i][j] = picture[i][j];
                }
        }
}

// Function that removes all * that with all adjacent spaces
void removeRedEye( int picture[][size], int result[][size] ) {
        for (int i=0; i<size ; i++) {
                for (int j=0; j<size; j++) {
                        result[i][j] = picture[i][j];
	
			if (picture[i][j] == '*') {
				bool isolated = true;

				// Loop through the surroundings characters
				for (int k=-1; k<=1; k++) {
					for (int l=-1; l<=1; l++) {
						// Skip the current character being checked
						if (k == 0 && l == 0) continue;
						int indexChecker1 = i + k;
						int indexChecker2 = j + l;

						// Compare surrounding characters,
						// ignoring places out of bounds
						if (inBounds(indexChecker1, indexChecker2) 
						  && picture[indexChecker1][indexChecker2] == '*') {
							isolated = false;
						}
					}
				}
		
				// Change character to space if it is a red eye	
				if (isolated) {
					result[i][j] = ' ';
				}
			}
		}
	}
}
