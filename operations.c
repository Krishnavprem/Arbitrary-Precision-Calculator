#include "main.h"

/*addition function*/
int add(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3){
    DLL *temp1 = *tail1;
    DLL *temp2 = *tail2;
    int carry =0;
    while(temp1 != NULL || temp2 !=NULL){
        int digit1 = 0;
        int digit2= 0;
        if(temp1!=NULL){
            digit1 = temp1->data;
        }
        if(temp2 != NULL){
            digit2 =temp2->data;
        }
        int res = digit1+ digit2 + carry;
        if((res)>9){
            carry =1;
            res = res%10;
        }
        else{
            carry =0;
        }
        insert_at_first(head3,tail3,res);
        if(temp1 != NULL){
            temp1 = temp1->prev;
        }
        if(temp2 != NULL){
            temp2 = temp2->prev;
        }
    }
    if (carry ==1){
        insert_at_first(head3,tail3,1);
    }
    zeroes(head3,tail3);
    return SUCCESS;
}

/*subtraction function*/
int subtract(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3){
    DLL *temp1 = *tail1;
    DLL *temp2 = *tail2;
    int borrow =0;
    while(temp1 != NULL || temp2 != NULL){
        int digit1 = 0;
        int digit2= 0;
        if(temp1!=NULL){
            digit1 = temp1->data;
        }
        if(temp2 != NULL){
            digit2 =temp2->data;
        }
        digit1 = digit1 - borrow;
        borrow =0;
        if(digit1 < digit2){
            digit1 = digit1 + 10;
            borrow = 1;
        }    
        int res = digit1 - digit2;
        insert_at_first(head3,tail3,res);
        if(temp1 != NULL){
            temp1 = temp1->prev;
        }
        if(temp2 !=NULL){
            temp2 = temp2->prev;
        }

    }
    zeroes(head3,tail3);
    return SUCCESS;
}

/*multiplication function*/
int multiply(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3){
    DLL *temp2 = *tail2;
    *head3 = NULL;
    *tail3 = NULL;
    int i, zeroes=0;
    DLL *head4 = NULL;
    DLL *tail4 = NULL;
    while(temp2 != NULL){
        DLL *temp1 = *tail1;
        int carry =0;
        while(temp1 != NULL){
            int digit1 =0;
            int digit2 =0;
            if(temp1 != NULL){
                digit1 = temp1->data;
            }
            if(temp2 != NULL){
                digit2 = temp2->data;
            }
            int digit = digit1 * digit2 +carry;
            carry = digit/10;
            digit = digit%10;

            insert_at_first(&head4,&tail4,digit);
            temp1 = temp1->prev;
        }
        if(carry>0){
            insert_at_first(&head4,&tail4,carry);
        }
        for(i=0;i<zeroes;i++){
            insert_at_last(&head4,&tail4,0);
        }
        if(*head3 == NULL){
            DLL *temp = head4;
            while(temp != NULL){
                insert_at_last(head3,tail3,temp->data);
                temp = temp->next;
            }
        }
        else{
            DLL *head5 = NULL;
            DLL *tail5 = NULL;
            add(head3,tail3,&head4,&tail4,&head5,&tail5);
            delete_list(head3,tail3);
            DLL *t = head5;
            while(t !=NULL){
                insert_at_last(head3,tail3,t->data);
                t = t->next;
            }
            delete_list(&head5,&tail5);
        }
        delete_list(&head4,&tail4);
        zeroes++;
        temp2 = temp2->prev;
    }
    return SUCCESS;
}

/*division function*/
int divide(DLL **head1,DLL **tail1,DLL **head2,DLL **tail2,DLL **head3,DLL **tail3){
    if(*head2 == NULL || ((*head2)->data == 0 && (*head2)->next == NULL)){
        printf("Error: Division by zero\n");
        return FAILURE;
    }
    int cmp = compare(*head1, *head2);
    if(cmp <0){
        insert_at_first(head3, tail3, 0);
        return SUCCESS;
    }
    DLL *temp1 = *head1;
    DLL *d_head = NULL; // dividend head;
    DLL *d_tail = NULL; //dividend tail;
    
    // performing division on divident from left to right
    while(temp1 != NULL){
        insert_at_last(&d_head,&d_tail,temp1->data);
        zeroes(&d_head, &d_tail);
        int count =0;
        
        while(compare(d_head,*head2) >= 0){
            DLL *copy_head = NULL;
            DLL *copy_tail = NULL;
            copy_list(d_head,&copy_head,&copy_tail);

            DLL *res_head = NULL;
            DLL *res_tail = NULL;
            
            subtract(&copy_head,&copy_tail,head2,tail2,&res_head,&res_tail);
            delete_list(&copy_head,&copy_tail);
            d_head = res_head;
            d_tail = res_tail;
            
            count++;
        }
        insert_at_last(head3,tail3,count);
        temp1 = temp1->next;
    }
    
    delete_list(&d_head,&d_tail);
    zeroes(head3,tail3);
    return SUCCESS;
}