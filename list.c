// list/list.c
// 
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

// Allocates memory for size of list
list_t *list_alloc() { 
  list_t* mylist =  (list_t *) malloc(sizeof(list_t)); 
  if (mylist == NULL){
    return NULL;
  }
  mylist->head = NULL;
  return mylist;
}

// frees memory allocated for list
void list_free(list_t *l) 
{
  if (l == NULL) {
    return;
  }
  node_t *current = l->head;
  node_t *next;
  while (current != NULL) {
    next = current->next; // Save the next node
    free(current);        // Free the current one
    current = next;       // Move to the next one
  }
  free(l); // Finally, free the list container itself
}

// outputs the list in a readable way
void list_print(list_t *l) 
{
  if (l == NULL || l->head == NULL) {
    printf("\n");
    return;
  }
  node_t *cur_node = l->head;
  while (cur_node != NULL){
    printf("%d->", cur_node->value);
    cur_node = cur_node->next;
  }
  printf("NULL \n");
  return;
}

char * listToString(list_t *l) 
{
  char* buf = (char *) malloc(sizeof(char) * 10024);
  buf[0] = '\0';
  char tbuf[20];

	node_t* curr = l->head;
  while (curr != NULL) {
    sprintf(tbuf, "%d->", curr->value);
    curr = curr->next;
    strcat(buf, tbuf);
  }
  strcat(buf, "NULL");
  return buf;
}

// returns length of linked list
int list_length(list_t *l) { 
  if (l == NULL || l->head == NULL) {
    return 0;
  }
  int count = 0;
  node_t* cur_node = l->head;
  while (cur_node !=NULL){
    count++;
    cur_node = cur_node->next;
  }
  return count;
}

void list_add_to_back(list_t *l, elem value) {
  if (l == NULL){
    return;
  }
  if (l->head == NULL) {
    list_add_to_front(l, value);
    return;
  }
  node_t *new_node = (node_t *) getNode(value);
  node_t *cur_node = l->head;

  // while there is a next node to point to, loop
  while (cur_node->next != NULL){
    cur_node = cur_node->next;
  }
  // add new node to the end of list
  cur_node->next = new_node;
}

void list_add_to_front(list_t *l, elem value) {
  // creates new node
     node_t *cur_node = (node_t *) getNode(value);

     /* Insert to front */
     node_t *head = l->head;  // get head of list

     cur_node->next = head;
     l->head = cur_node;
}

node_t * getNode(elem value) {
  node_t *mynode;

  mynode = (node_t *) malloc(sizeof(node_t));
  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}

void list_add_at_index(list_t *l, elem value, int index) {
  if (l == NULL || index <= 0) {
    return;
  }

  node_t *new_node = (node_t *) getNode(value);
  if (new_node == NULL) {
    return;
  }

  // adds new node as new head (l->head)
  if (index == 1) {
    new_node->next = l->head;
    l->head = new_node;
    return;
  }

  node_t* cur_node = l->head;
  // loop until we find the index then insert it
  for (int i = 1; i < index - 1 && cur_node != NULL; i++) {
    cur_node = cur_node->next;
  }

  if (cur_node == NULL) {
    free(new_node); 
    return;
  }

  new_node->next = cur_node->next;
  cur_node->next = new_node;
}

elem list_remove_from_back(list_t *l) { 
  if (l == NULL || l->head == NULL){
    return -1;
  }
  if (l->head->next == NULL){
    elem node_val = l->head->value;
    free(l->head);
    l->head = NULL;
    return node_val;
  }

  node_t* second_to_last_node = l->head;
  while (second_to_last_node->next->next != NULL){
    second_to_last_node = second_to_last_node->next;
  }

  node_t *last_node = second_to_last_node->next;
  // 1. Get node value
  elem last_node_val = last_node->value;
  // 2. Point the node's pointer to null
  second_to_last_node->next = NULL;
  // 3. Free space allocated for the node
  free(last_node);
  // 4. return the node value
  return last_node_val;
}

elem list_remove_from_front(list_t *l) {
  if (l == NULL || l->head == NULL){
    return -1;
  }

  node_t *front_node = l->head;
  elem front_node_val = front_node->value;
  l->head = front_node->next;
  free(front_node);
  return front_node_val;
  }

elem list_remove_at_index(list_t *l, int index) { 

  if (l == NULL || index < 0) {
    return -1;
  }
  if (index == 1) {
    return list_remove_from_front(l);
  }
  node_t* prev_node = l->head;
  for (int i = 1; i < index - 1 && prev_node != NULL; i++) {
    prev_node = prev_node->next;
  }

  // if the index is out of bounds
  if (prev_node == NULL || prev_node->next == NULL) {
    return -1; 
  }
  node_t *node_to_remove = prev_node->next;
  elem node_to_remove_val = node_to_remove->value;

  // unlink node to remove, and link previous node to node after
  prev_node->next = node_to_remove->next;
  free(node_to_remove);
  return node_to_remove_val;
}

bool list_is_in(list_t *l, elem value) { 
  if (l==NULL || l->head == NULL){
    return false;
  }

  node_t* cur_node = l->head;
  while (cur_node != NULL){
    if (cur_node->value == value){
      return true;
    }
    cur_node = cur_node->next;
  }
  return false; 
}

elem list_get_elem_at(list_t *l, int index) {
  if (l==NULL || l->head == NULL || index <=0){
    return -1;
  }

  node_t* cur_node = l->head;
  for (int i = 0; i < index -1 && cur_node != NULL; i++) {
    cur_node = cur_node->next;
  }
  // if the index is out of bounds
  if (cur_node != NULL) {
    return cur_node->value; 
  }
  else{
    return -1;
  }
}

int list_get_index_of(list_t *l, elem value) { 
  if (l==NULL || l->head == NULL){
    return -1;
  }

  node_t* cur_node = l->head;
  int count = 1;
  while (cur_node != NULL){
    if (cur_node->value == value){
      return count;
    }
    cur_node = cur_node->next;
    count++;
  }
  return -1; 
}

