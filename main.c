/*
Name : Krishna V Prem
Date : 9 - 12 -2025
Description : The Arbitrary Precision Calculator (APC) is designed to perform addition, subtraction, multiplication, and division on integers 
              of unrestricted size using doubly linked list representations. Each digit is stored as an individual node, enabling efficient 
              bidirectional traversal and precise digit-level manipulation. All operations replicate manual arithmetic methods, ensuring accurate 
              results without relying on built-in numeric limits. This approach allows the APC to handle extremely large values reliably, 
              demonstrating a scalable and robust implementation of high-precision computation using core DSA concepts.
*/

#include "main.h"

int main(int argc, char *argv[]){
    if(argc<4){
        printf("Insufficient arguments!");
        return FAILURE;
    }
    if (strlen(argv[2]) != 1){
        return FAILURE;
    }
    DLL *head1 = NULL;
    DLL *head2 = NULL;
    DLL *head3 = NULL;
    DLL *tail1 =NULL;
    DLL *tail2 =NULL;
    DLL *tail3 =NULL;
    //get sign of the result
    int sign1 = get_sign(argv[1]);
    int sign2 = get_sign(argv[3]);
    int result_sign =1;

    /*string is convert arguments into list to perform */
    string_to_list(argv[1],&head1,&tail1);
    string_to_list(argv[3],&head2,&tail2);
    zeroes(&head1,&tail1);
    zeroes(&head2,&tail2);
    char operator = *argv[2];

    switch(operator){
        case '+':{
            
            if(sign1 ==1 && sign2 == 1){ 
                add(&head1,&tail1,&head2,&tail2,&head3,&tail3);  
                result_sign = 1;
            }
            else if((sign1 == 1 && sign2 == -1)){
                check_operator(argv[1],&head1,&tail1,argv[3],&head2,&tail2);
                subtract(&head1,&tail1,&head2,&tail2,&head3,&tail3);
                if(neg == 1){
                    result_sign = -1;
                }
                else{
                    result_sign =1;
                }
                neg =0;
            } 
            else if((sign1 == -1 && sign2 ==1)){
                check_operator(argv[1],&head1,&tail1,argv[3],&head2,&tail2);
                subtract(&head1,&tail1,&head2,&tail2,&head3,&tail3);
                if(neg == 1){
                    result_sign = 1;
                }
                else{
                    result_sign = -1;
                }
                neg =0;
            } 
            else if(sign1 == -1 && sign2 == -1){
                add(&head1,&tail1,&head2,&tail2,&head3,&tail3);  
                result_sign = -1;
            }
            break;
        }
        case '-':{
            if(sign1 ==1 && sign2 == 1){ 
                check_operator(argv[1],&head1,&tail1,argv[3],&head2,&tail2);
                subtract(&head1,&tail1,&head2,&tail2,&head3,&tail3);  
                if(neg == 1){
                    result_sign = -1;
                }
                else{
                    result_sign =1;
                }
                neg =0;
            }
            else if(sign1 == 1 && sign2 == -1){
                //check_operator(argv[1],&head1,&tail1,argv[3],&head2,&tail2);
                add(&head1,&tail1,&head2,&tail2,&head3,&tail3);
                result_sign = 1;
            } 
            else if(sign1 == -1 && sign2 ==1){
                //check_operator(argv[1],&head1,&tail1,argv[3],&head2,&tail2);
                add(&head1,&tail1,&head2,&tail2,&head3,&tail3);
                result_sign = -1;  
            } 
            else if(sign1 == -1 && sign2 == -1){
                check_operator(argv[1],&head1,&tail1,argv[3],&head2,&tail2);
                subtract(&head1,&tail1,&head2,&tail2,&head3,&tail3);  
                if(neg == 1){
                    result_sign = 1;
                }
                else{
                    result_sign = -1;
                }
                neg =0;
            }
            break;
        }
        case 'x':{
            if((sign1 ==1 && sign2 == 1) || (sign1 == -1 && sign2 == -1)){
                multiply(&head1,&tail1,&head2,&tail2,&head3,&tail3);
                zeroes(&head3,&tail3);
                result_sign = 1;

            }
            else if((sign1 == 1 && sign2 == -1) || (sign1 == -1 && sign2 ==1)){
                multiply(&head1,&tail1,&head2,&tail2,&head3,&tail3);
                zeroes(&head3,&tail3);
                result_sign = -1;
            }
            break;
        }
        case '/':{
            if((sign1 ==1 && sign2 == 1) || (sign1 == -1 && sign2 == -1)){
                if(divide(&head1,&tail1,&head2,&tail2,&head3,&tail3)== FAILURE){
                    return FAILURE;
                }
                zeroes(&head3,&tail3);
                result_sign = 1;
            }
            else if((sign1 == 1 && sign2 == -1) || (sign1 == -1 && sign2 ==1)){
                if(divide(&head1,&tail1,&head2,&tail2,&head3,&tail3)== FAILURE){
                    return FAILURE;
                }
                zeroes(&head3,&tail3);
                result_sign = -1;
            }
            break;
            
        }
        default : {
            printf("Invalid operator\n");
            break;
        }
    }
    if(head3 == NULL){
        printf("0\n");
        return SUCCESS;
    }
    if(head3->data == 0 && head3->next == NULL){
        printf("0\n");
        return SUCCESS;
    }
    if(result_sign == -1){
        printf("-");
    }
    print_list(head3);

    delete_list(&head1,&tail1);
    delete_list(&head2,&tail2);
    delete_list(&head3,&tail3);
    
}
