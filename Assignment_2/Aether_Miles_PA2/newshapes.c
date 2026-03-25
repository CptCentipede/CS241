/* A template for simple C programs */

#include <stdio.h>

#define SHIFT -9

int main()
{
    char top[] = "   +++++++\n  /       \\\n /  CS241  \\\n/___________\\\n\n";
    char bottom[] = "\\           /   \n \\   ***   /    \n  \\  ***  /     \n   \\_/~\\_/      \n\n";
    char shield[] = "   +++++++\n  /       \\\n /  CS241  \\\n/___________\\\n\\           /   \n \\   ***   /    \n  \\  ***  /     \n   \\_/~\\_/      \n\n";

    for (int i=0;  i<51; i++) {
	    if (top[i] != '\n' && top[i] != ' ') {
		    printf("%c", top[i] + SHIFT);
	    } else {
		    printf("%c", top[i]);
	    }
    }
    for (int i=0; i<69; i++) {
	    if (bottom[i] != '\n' && bottom[i] != ' ') {
		    printf("%c", bottom[i] + SHIFT);
	    } else {
		    printf("%c", bottom[i]);
	    }
    }
    for (int i=0; i<119; i++) {
	    if (shield[i] != '\n' && shield[i] != ' ') {
		    printf("%c", shield[i] + SHIFT);
	    } else {
		    printf("%c", shield[i]);
	    }
    }

    return 0;
}
