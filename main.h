#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>

extern int neg;  

typedef enum {
    SUCCESS,
    FAILURE
}Status;

typedef struct node{
    int data;
    struct node* prev;
    struct node *next;
}DLL;

/*list operations*/
int print_list(DLL *head);
int delete_list(DLL **head, DLL **tail);
int insert_at_last(DLL **head, DLL **tail, int data);
void copy_list(DLL *head1, DLL **head2, DLL **tail2);
int insert_at_first(DLL **head, DLL **tail, int data);
int string_to_list(const char *str, DLL **head, DLL **tail);

/*helper functions*/
int get_sign(const char *str);
void zeroes(DLL **head,DLL **tail);
int compare(DLL *head1, DLL *head2);
int check_operator(const char *str1, DLL **head1, DLL **tail1, const char *str2,DLL **head2, DLL **tail2);

/*arithmetic operations*/
int add(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3);
int divide(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3);
int subtract(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3);
int multiply(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3);


#endif