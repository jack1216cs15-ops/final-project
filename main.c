#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"
int main(){
    while(1){
        char op[30];
        if(scanf("%29s",op) != 1) return 0;
        if(strcmp(op,"IMPORT")==0){
            char file[130];
            if(scanf("%129s",file)!=1) return 1;
            int t = import(file);
            if(t == -1){
                printf("ERR FILE_OPEN\n");
            }
            else{
                printf("OK IMPORT %d\n",t);
            }
        }
        else if(strcmp(op,"PRICE") == 0){
            char id[16];
            int n;
            if(scanf("%15s %d",id,&n)!=2) return 1;
            price(id,n);
        }
        else if(strcmp(op,"PROMO") == 0){
            char id_a[16];
            char id_b[16];
            int m,n;
            if(scanf("%15s %d %15s %d",id_a,&m,id_b,&n)!=4) return 1;
            PROMO(id_a,m,id_b,n);
        }
        else if(strcmp(op,"CART") == 0){
            char id[16];
            if(scanf("%15s",id)!=1) return 1;
            add_cart(id);
        }
        else if(strcmp(op,"ADD") == 0){
            char cart_id[16];
            char product_id[16];
            int product_qty;
            if(scanf("%15s %15s %d",cart_id,product_id,&product_qty)!=3) return 1;
            add_item(cart_id,product_id,product_qty);
        }
        else if(strcmp(op,"CHECKOUT") == 0){
            char cart_id[16];
            if(scanf("%15s",cart_id)!=1) return 1;
            CHECKOUT(cart_id);
        }
        else if(strcmp(op,"QUERY") == 0){
            char id[16];
            if(scanf("%15s",id)!=1) return 1;
            query(id);
        }
        else if(strcmp(op,"REPORT") == 0){
            report();
        }
        else if(strcmp(op,"SAVE") == 0){
            char file[130];
            if(scanf("%129s",file)!=1) return 1;
            if(save(file) == -1){
                printf("ERR FILE_OPEN\n");
            }
            else{
                printf("OK SAVE\n");
            }
        }
        else if(strcmp(op,"LOAD") == 0){
            char file[130];
            if(scanf("%129s",file)!=1) return 1;
            if(load(file) == -1){
                printf("ERR FILE_OPEN\n");
            }
            else{
                printf("OK LOAD\n");
            }
        }
        else if(strcmp(op,"QUIT") == 0){
            free_all();
            printf("BYE\n");
            return 0;
        }
    }
    return 0;
}
