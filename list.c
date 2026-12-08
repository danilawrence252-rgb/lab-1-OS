// list/list.c
// 
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

// Allocates memory for a new list and initializes head pointer to NULL.
list_t *list_alloc() { 
  list_t* mylist =  (list_t *) malloc(sizeof(list_t)); 
  
  if (mylist == NULL){
    return NULL;
  }

  mylist->head = NULL; 

  return mylist;
}


void list_free(list_t *l) {
  if (l == NULL){
    return;
  }

  node_t *curr = l->head;

  // Traverses through the list and frees each node one at a time.
  while (curr != NULL){
    node_t *temp = curr; 
    curr = curr->next;
    free(temp); // This frees the current node.
  }

  free(l);
}


void list_print(list_t *l) {
  if (l == NULL){
    return;
  }

  node_t *curr = l->head;

  while (curr != NULL){ // Traverses through list from the head.
    printf("%d->", curr->value); // Prints the element.
    curr = curr->next;
  }

  printf("NULL\n"); // Indicates the end of the list.
}

// Returns a dynamically allocated string representation of the list.
// The caller is responsible for freeing the returned string.
char * listToString(list_t *l) {
  if (l == NULL){
    return NULL;
  }

  int size = 5;
  node_t *curr = l->head;
  while (curr != NULL){
    size += snprintf(NULL, 0, "%d->", curr->value);
    curr = curr->next;
  }

  // This calculates the required buffer size.
  char *buf = malloc(size);

  if (buf == NULL){
    return NULL;
  }

  buf[0] = '\0';

  curr = l->head;
  // Builds string representation of the linked list.
  while (curr != NULL) { 
    char tbuf[20];
    sprintf(tbuf, "%d->", curr->value);
    strcat(buf, tbuf); // Builds the string.
    curr = curr->next; 
  }

  strcat(buf, "NULL");

  return buf;
}

// Counts the number of nodes while traversing.
int list_length(list_t *l) { 
  if (l == NULL){
    return 0;
  }
  int count = 0;
  node_t *curr = l->head;

  while (curr != NULL){
    count++; // Increments the count for each node found in the list.
    curr= curr->next;
  }
  return count; 
}


void list_add_to_back(list_t *l, elem value) {
  if (l == NULL){
    return;
  }
  node_t *new_node = getNode(value);

  if (new_node == NULL){
    return;
  }
  
  node_t *head = l->head;
  if (head == NULL){
    l->head = new_node;
    return;
  }
  
  while (head->next != NULL){
    head = head->next;
  }
  head->next = new_node;
}

void list_add_to_front(list_t *l, elem value) {
  if (l == NULL){
    return;
  }
    node_t *new_node = getNode(value);

    if (new_node == NULL){
      return;
    }

    /* Insert to front */
    node_t *head = l->head;  // Get heads of list.

    new_node->next = head;
    l->head = new_node;
}


node_t * getNode(elem value) {
  node_t *mynode;

  mynode = (node_t *) malloc(sizeof(node_t));

  if (mynode == NULL){
    return NULL;
  }

  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}


void list_add_at_index(list_t *l, elem value, int index) {
  if (l == NULL){
    return;
  }
  
  if (index < 1 || index > list_length(l) + 1){
    return;
  }

  if (index == 1) {
    list_add_to_front(l, value);
    return;
  }

  node_t *new_node = getNode(value);
  if (new_node == NULL){
    return;
  }
  
  node_t *curr = l->head;

  for (int i = 1; i < index - 1; i++) {
    curr = curr->next;
  }
  // Connects the new node to the rest of the list,
  // then updates the previous node to point to the new node.
  new_node->next = curr->next;
  curr->next = new_node;
}

elem list_remove_from_back(list_t *l) { 
  if (l == NULL){
    return -1;
  }
  
  if (l->head == NULL){
    return -1;
  }

  node_t *curr = l->head;

  if (curr->next == NULL){
    elem value = curr->value;
    free(curr);
    l->head = NULL;
    return value;
  }

  while (curr->next->next != NULL) {
    curr = curr->next;
  }

  node_t *temp = curr->next;
  elem value = temp->value;

  curr->next = NULL;
  free(temp);

  return value;
}



elem list_remove_from_front(list_t *l) { 
  if (l == NULL){
    return -1;
  }

  if (l->head == NULL) {
    return -1;
  }

  node_t *temp = l->head;
  elem value = temp->value;

  l->head = temp->next;
  free(temp);

  return value;
}


elem list_remove_at_index(list_t *l, int index) {
  if (l == NULL){
    return -1;
  }
  
  if (index < 1 || index > list_length(l)){
    return -1;
  }

  if (index == 1){
    return list_remove_from_front(l);
  }

  node_t *curr = l->head;
  for (int i = 1; i < index - 1; i++){
    curr = curr->next;
  }
  // Stores the node to remove, reconnects the list around it,
  // then frees the removed node's memory.
  node_t *temp = curr->next;
  elem value = temp->value;

  curr->next = temp->next;
  free(temp);

  return value;
 }


bool list_is_in(list_t *l, elem value) {
  if (l == NULL){
    return false;
  }

  node_t *curr = l->head;
  while (curr != NULL){
    if (curr->value == value){
      return true;
    }

    curr = curr->next;
  }

  return false;
}


elem list_get_elem_at(list_t *l, int index) { 
  if (l == NULL){
    return -1;
  }

  if (index < 1){
    return -1;
  }

  node_t *curr = l->head;
  for (int i=1; i < index; i++){
    if (curr == NULL){
      return -1;
    }
    curr = curr->next;
  }
  if (curr == NULL){
    return -1;
  }
  return curr->value;
}


int list_get_index_of(list_t *l, elem value) {
  if (l == NULL){
    return -1;
  }

  node_t *curr = l->head;
  int index = 1;

  while (curr!= NULL){
    if (curr->value == value){
      return index;
    }

    curr = curr->next;
    index++;
  }

  return -1;
}
