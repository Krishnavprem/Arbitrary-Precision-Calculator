#include "main.h"

int neg =0;

int string_to_list(const char *str, DLL **head, DLL **tail){    //function to convert string input from command line to list
    int i=0;
    if(str[0] == '-'){
        i=1;
    }
    int len = strlen(str);
    while(i <len){
        if(!(isdigit(str[i]))){
            return FAILURE;
        }
        int digit = str[i] - 48;
        insert_at_last(head,tail,digit);
        i++;
    }
    return SUCCESS;
}

int print_list(DLL *head){      //function for printing the list
    if(head == NULL){
        printf("List is Empty\n");
        return FAILURE;
    }
    else{
        if(neg ==1){
            printf("-");
        }
        while(head->next != NULL){
            printf("%d", head->data);
            head = head->next;
        }
        printf("%d\n",head->data);
        return SUCCESS;
    }
}

int delete_list(DLL **head, DLL **tail){        //function for deleting the list
    DLL *temp = *head;
    while(temp !=NULL){
        *head = temp->next;
        free(temp);
        temp = *head;
    }
    *head  =NULL;
    *tail = NULL;
    return SUCCESS;
}

int insert_at_last(DLL **head, DLL **tail, int data){   //function to insert digit at last
    DLL *new = malloc(sizeof(DLL));
        if(new == NULL){
            return FAILURE;
    }
    new->prev = NULL;
    new->next = NULL;
    new->data = data;
    if(*head == NULL){
        *head = new;
        *tail = new;
    }
    else{
        (*tail)->next = new;
        new->prev = *tail;
        *tail = new;
    }
    return SUCCESS;
}

int insert_at_first(DLL **head, DLL **tail, int data){  //function to insert digit at last
    DLL *new = malloc(sizeof(DLL));
    if(new == NULL){
        return FAILURE;
    }
    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    if(*head == NULL){
        *head = new;
        new->next = NULL;
        *tail = new;

    }
    else{
        (*head)->prev = new;
        new->next = *head;
        *head = new;
    }
    return SUCCESS;
}

/*function to check whether the argument is negative or not and accordingly adjust lengths and make the arguments ready for performing operations*/
int check_operator(const char *str1, DLL **head1, DLL **tail1, const char *str2,DLL **head2, DLL **tail2){  
    int cmp = compare(*head1,*head2);
    if(cmp>0){
        return SUCCESS;
    }
    else{
        neg = 1;
        DLL *temp = *head1;
        *head1 = *head2;
        *head2 = temp;
        temp = *tail1;
        *tail1 = *tail2;
        *tail2 = temp;
        return SUCCESS;
    }
}

void zeroes(DLL **head,DLL **tail){     //function to eliminate preceding zeroes
    if(*head == NULL){
        return;
    }
    while((*head)->data ==0 && (*head)->next !=NULL){
        DLL *temp = *head;
        *head = temp->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

int get_sign(const char *str){  //to get the sign of the output 
    if(str[0] == '-'){
        return -1;
    }
    return 1;
}

int compare(DLL *head1,DLL *head2){ //function used to compare values in division
    if(head1 == NULL && head2 == NULL){
        return 0;
    }
    if(head1 == NULL){
        return -1;
    }
    if(head2 == NULL){
        return 1;
    }

    int len1=0;
    int len2=0;
    DLL *temp1 = head1;
    DLL *temp2 = head2;
    while(temp1 != NULL){
        len1++;
        temp1 = temp1->next;
    }
    while(temp2 != NULL){
        len2++;
        temp2 = temp2->next;
    }
    if(len1 > len2){
        return 1;
    }
    if(len1 < len2){
        return -1;
    }

    temp1 = head1;
    temp2 = head2;
    while(temp1 != NULL){
        if(temp1->data > temp2->data){
            return 1;
        }
        if(temp1->data < temp2->data){
            return -1;
        }
        temp1 = temp1->next;
        temp2 = temp2->next;
    }
    return 0; 
}

void copy_list(DLL *head1, DLL **head2, DLL **tail2){ //function used to create temporary duplicate
    while(head1 != NULL){
        insert_at_last(head2,tail2,head1->data);
        head1 = head1->next;
    }
}