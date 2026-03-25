/* *************************************************************
* Name: Miles Aether
* Class: CS241
* Assignment: PA6
* Description: This program allows the user to perform the following functions 
               on a linked list: add to the end, delete at position, add to 
               first element of list, remove the first element of the list
               swap positions of two elements, and change value of specified 
               element in list.
************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {   // represents one node in a Linked List

  void         *data;   // pointer to data associated with this node
  struct node  *next;   // pointer to next node in List
  struct node  *prev;   // pointer to previous node in List

} Node;

typedef struct {   // represents a Linked List

  Node  *header;   // pointer to the "dummy header node" of
                   // the Linked List
  int   size;      // number of nodes in the Linked List

} LinkedList;


// function proto-types
void createList ( LinkedList *someList );
void addEnd( LinkedList *someList, void *newData );
void *delete( LinkedList *someList, int position );
void outputList( LinkedList *someList );
void addFirst( LinkedList *someList, void *newElement );
void *removeFirst( LinkedList *someList );
void swap( LinkedList *someList, unsigned int i, unsigned int j );
void *change( LinkedList *someList, int position, void *newElement );
void cleanAll(LinkedList *someList);

#define MAX_NAME_LENGTH 20

int main() {

  LinkedList   myList;    

  LinkedList  *roster = &myList;

  createList ( roster );  // initialize the fields of the list

  // process a sequence of List operations from stdin
  char command;
  int pos, j;
  char name[MAX_NAME_LENGTH];

  while (scanf(" %c", &command) != EOF) {
    switch (command) {
      case 'a': {
        if (scanf("%19s", name) != 1) {
          cleanAll(&myList);
          exit(1);
        }
        char *copy = malloc(MAX_NAME_LENGTH);
        strcpy(copy, name);
        addEnd(&myList, copy);
        break;
      }

      case 'f': {
        if (scanf("%19s", name) != 1) {
          cleanAll(&myList);
          exit(1);
        }
        char *copy = malloc(MAX_NAME_LENGTH);
        strcpy(copy, name);
        addFirst(&myList, copy);
        break;
      }

      case 'd':
        if (scanf("%d", &pos) != 1) {
          cleanAll(&myList);
          exit(1);
        }
        free(delete(&myList, pos));
        break;
      
      case 'r':
        free(removeFirst(&myList));
        break;
      
      case 'o':
        outputList(&myList);
        break;

      case 's':
        if (scanf("%d %d", &pos, &j) != 2) {
          cleanAll(&myList);
          exit(1);
        }
        swap(&myList, pos, j);
        break;

      case 'c': {
        if (scanf("%d %19s", &pos, name) != 2) {
          cleanAll(&myList);
          exit(1);
        }
        char *copy = malloc(MAX_NAME_LENGTH);
        strcpy(copy, name);
        free(change(&myList, pos, copy));
        break;
      }

      default:
        cleanAll(&myList);
        exit(1);
    }
  }

  cleanAll(&myList);
  return 0;

} 


// Initially the List is empty
// We must create memory for the "dummy header node"
void createList ( LinkedList *someList )
{
  someList->size = 0; 

  someList->header = malloc ( sizeof (Node) );

  someList->header->data = NULL;
  someList->header->next = someList->header;
  someList->header->prev = someList->header;
}

// add the new data element to the end of the List
void addEnd( LinkedList *someList, void *newData )
{
  //Node *lastNode = someList->header->prev;

  Node *newNode = malloc ( sizeof ( Node ) );
 
  newNode->data = newData;          // set the fields of the new Node
  newNode->next = someList->header;
  newNode->prev = someList->header->prev;

  someList->header->prev->next = newNode;  // splice-in the newNode
  someList->header->prev = newNode;        // into the List

  someList->size++;
}



// remove the item in the given positionn in the List, and
// return that data
void *delete ( LinkedList *someList, int position )
{
  if ( position < 0  ||  position >= someList->size ) 
    exit(2);

  // walk down the list until we reach the node to be removed
  Node *temp = someList->header;
  for ( int i=0; i <= position; i++ )
     temp = temp->next;

  void *removedData = temp->data;

  temp->prev->next = temp->next;   // splice-out the Node
  temp->next->prev = temp->prev; 
 
  someList->size--;

  free( temp );   // free-up the memory of the deleted Node

  return ( removedData );
}


// output the contents of the List
// it is assumed that the elements in the list are strings
void outputList( LinkedList *someList )
{
  if ( someList == NULL  )
     return;

  if ( someList->size == 0 )  {
     printf ( "[]\n" );
     return;
  }

  printf ( "[" );

  Node *temp = someList->header->next;

  for ( int num = 0; num < someList->size; num++ ) {

     printf("%s%s", (char *) temp->data,
                    (num < someList->size-1) ? " " : "" );
     temp =  temp->next;
  }
  printf ( "]\n" );
}


// add the newElement to position 0 in the List
// that is, the newElement precedes all other elements in the list
void addFirst( LinkedList *someList, void *newElement )
{
  Node *newNode = (Node *)malloc(sizeof(Node));

  newNode->data = newElement;

  Node *first = someList->header->next;

  newNode->next = first;
  newNode->prev = someList->header;
  someList->header->next = newNode;
  first->prev = newNode;

  someList->size++;
}


// remove the first element in the list, and return a pointer
// to that data item.
// if the list is empty, exit the program with status 2
void *removeFirst( LinkedList *someList )
{
  if (someList->size == 0) {
    cleanAll(someList);
    exit(2);
  }

  Node *first = someList->header->next;
  void *data = first->data;

  someList->header->next = first->next;
  first->next->prev = someList->header;

  free(first);
  someList->size--;

  return data;
}

// swap the two elements in the list as indicated by their indices
// if one or both of the positions/indices specified in the input
// are not on the list, exit the program with status 2
void swap( LinkedList *someList, unsigned int i, unsigned int j )
{
  if (i >= someList->size || j >= someList->size) {
    cleanAll(someList);
    exit(2);
  }

  if (i == j) return;

  Node *nodeI, *nodeJ;
  Node *currentNode;
  int k;

  if (i < someList->size / 2) {
    currentNode = someList->header->next;
    for (k = 0; k < i; k++) currentNode = currentNode->next;
  } else {
    currentNode = someList->header->prev;
    for (k = someList->size - 1; k > i; k--) currentNode = currentNode->prev;
  }
  nodeI = currentNode;

  if (j < someList->size / 2) {
    currentNode = someList->header->next;
    for (k = 0; k < j; k++) currentNode = currentNode->next;
  } else {
    currentNode = someList->header->prev;
    for (k = someList->size - 1; k > j; k--) currentNode = currentNode->prev;
  }
  nodeJ = currentNode;

  void *temp = nodeI->data;
  nodeI->data = nodeJ->data;
  nodeJ->data = temp;
}


// modify the data in the given position in the List to
// be the newElement.  Return a pointer to the data that
// was over-written and deleted from the list
// if the position is illegal then exit the program with status 2
void *change( LinkedList *someList, int position, void *newElement )
{
  if (position < 0 || position >= someList->size) {
    cleanAll(someList);
    exit(2);
  }

  Node *target = someList->header->next;
  for (int i = 0; i < position; i++) {
    target = target->next;
  }

  void *oldData = target->data;
  target->data = newElement;
  return oldData;
}

void cleanAll(LinkedList *someList)
{
  if (someList == NULL || someList->header == NULL)
    return;

  Node *current = someList->header->next;
  Node *nextNode;

  while (current != someList->header) {
    nextNode = current->next;
    free(current->data);
    free(current);
    current = nextNode;
  }

  free(someList->header);

  someList->header = NULL;
  someList->size = 0;
}

