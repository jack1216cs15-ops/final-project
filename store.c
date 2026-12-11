#include <stdio.h>
#include "store.h"
#include <string.h>
#include <stdlib.h>
static product* prodhead = NULL;
static promo* PROMOTION = NULL;
static cart* carthead = NULL;
int total = 0;
int cost = 0;
int giftcost = 0;
int next_batch = 1;

void insert_product(product* new_prod){
    if(prodhead == NULL || strcmp(new_prod->id,prodhead->id) < 0){
        new_prod->next = prodhead;
        prodhead = new_prod;
        return;
    }
    product* p = prodhead;
    while(p->next != NULL && strcmp(p->next->id,new_prod->id) < 0){
        p = p->next;
    }
    new_prod->next = p->next;
    p->next = new_prod;
}

product* find_product(char* pid){
    product* prodcur = prodhead;
    while(prodcur != NULL){
        if(strcmp(prodcur->id,pid) == 0){
            return prodcur;
        }
        prodcur = prodcur->next;
    }
    return NULL;
}

int import(char *file){
    FILE * in = fopen(file,"r");
    if(in == NULL) return -1;
    char str[140];
    char temp_id[16];
    char temp_name[32];
    int counter = 0;
    while(fgets(str,140,in) != NULL){
        
        if (strstr(str, "###") == NULL) continue;
        int m = strstr(str,"###")-str;
        strncpy(temp_id,str,m);
        temp_id[m] = '\0';
        
        int n = strstr(str,"@@@")-str;
        strncpy(temp_name,str+m+3,n-m-3);
        temp_name[n-m-3] = '\0';
    
        int t = strstr(str,"&&&")-str;
        char *x = malloc((t-n-2)*sizeof(char));
        strncpy(x,str+n+3,t-n-3);
        x[t-n-3] = '\0';
        
        char *y = malloc(strlen(str)-t-2);
        strncpy(y,str+t+3,strlen(str)-t-3);
        y[strlen(str)-t-3] = '\0';
        
        batch *new_batch = malloc(sizeof(batch));
        new_batch->id = next_batch;
        next_batch++;
        new_batch->quantity = atoi(x);
        new_batch->unit_cost = atoi(y);
        new_batch->next = NULL;
        
        int l = 0;
        product * prodcur = prodhead;
        while(prodcur != NULL){
            if(strcmp(prodcur->id,temp_id)==0){
                if(prodcur->item == NULL){
                    prodcur->item = new_batch;
                }
                else{
                    batch *b = prodcur->item;
                    while(b->next != NULL){
                        b = b->next;
                    }
                    b->next = new_batch;
                }
            l = 1;
            break;
            }
            prodcur = prodcur->next;
        }
        
        if(!l){
            product* new_prod = malloc(sizeof(product));
            strcpy(new_prod->id,temp_id);
            strcpy(new_prod->name,temp_name);
            new_prod->price = -1;
            new_prod->item = new_batch;
            new_prod->next = NULL;
            insert_product(new_prod);
        }
        free(x);
        free(y);
        counter++;
    }
    
    fclose(in);
    return counter;
}

void price(char* p,int n){
    product *prodcur = prodhead;
    while(prodcur != NULL){
        if(strcmp(prodcur->id,p) == 0){
            prodcur->price = n;
            printf("OK PRICE %s %d\n",p,n);
            return;
        }
        prodcur = prodcur->next;
    }
    printf("ERR NO_PRODUCT\n");
}

void PROMO(char *p, int m, char *q, int n){
    if(PROMOTION!=NULL) free(PROMOTION);
    
    promo* promotion = malloc(sizeof(promo));
    
    promotion->least = m;
    
    strcpy(promotion->a,p);
    
    strcpy(promotion->b,q);
    
    promotion->percent = n;
    
    PROMOTION = promotion;
    
    printf("OK PROMO\n");
}
void add_cart(const char* p){
    
    if(p == NULL) return;
    
    cart* new_cart = calloc(1,sizeof(cart));
    
    strcpy(new_cart->id,p);
    new_cart->item = NULL;
    new_cart->next = NULL;

    if (carthead == NULL) {
        carthead = new_cart;
    } else {
        cart *cartcur = carthead;
        while (cartcur->next != NULL) {
            cartcur = cartcur->next;
        }
        cartcur->next = new_cart;
    }
    printf("OK CART %s\n",p);
}

void add_item(char *cid, char *pid,int pty){
    
    if(carthead == NULL){
        printf("ERR NO_CART\n");
        return ;
    }
    
    cart * cartcur = carthead;
    int found_cart = 0;
    while(cartcur != NULL){
        if(strcmp(cartcur->id,cid) == 0){
            found_cart =1;
            break;
        }
        cartcur = cartcur->next;
    }
    if(!found_cart){
        printf("ERR NO_CART\n");
        return;
    }

    int found = 0;
    product* prodcur = prodhead;
    while(prodcur != NULL){
        if(strcmp(prodcur->id,pid) == 0){
            found = 1;
        } 
        prodcur = prodcur->next;
    }
    if(!found){
        printf("ERR NO_PRODUCT\n");
        return;
    }
   
    cartitem* new_item = malloc(sizeof(cartitem));
    strcpy(new_item->pid,pid);
    new_item->quantity = pty;
    new_item->next = NULL;
    new_item->new_prod = NULL;
    
    if(cartcur->item == NULL){
        cartcur->item = new_item;
        printf("OK ADD %s %s %d\n",cid,pid,pty);
            return;
    }
    cartitem* new_cartitem = cartcur->item;
            
    while(new_cartitem->next != NULL){
        if(strcmp(new_cartitem->pid,pid)==0){
            new_cartitem->quantity += pty;
            printf("OK ADD %s %s %d\n",cid,pid,new_cartitem->quantity);
            free(new_item);
            return ;
        }
            new_cartitem = new_cartitem->next;
        }
        
        if(strcmp(new_cartitem->pid,pid)==0){
            new_cartitem->quantity += pty;
            printf("OK ADD %s %s %d\n",cid,pid,new_cartitem->quantity);
            free(new_item);
            return ;
        }
        else{
            new_cartitem->next = new_item;
            printf("OK ADD %s %s %d\n",cid,pid,pty);
        }
}
int renew_stock(char* pid,int requires){
    product* prodcur = prodhead;
    int c = 0;
    int temp_requires = requires;
    batch* batchcur = NULL;
    while(prodcur != NULL){
        if(strcmp(prodcur->id,pid) == 0){
            batchcur = prodcur->item;
            break;
        }
        prodcur = prodcur->next;
    }
    while(batchcur != NULL){
        if(batchcur->quantity >= temp_requires){
            c += (temp_requires)*batchcur->unit_cost;
            if(batchcur->quantity==temp_requires){
                batch* now = prodcur->item;
                prodcur->item = prodcur->item->next;
                batchcur = prodcur->item;
                free(now);
                return c;
            }
            else{
                batchcur->quantity -= temp_requires;
                return c;
            }
            
        }
        else{
            c += batchcur->quantity*batchcur->unit_cost;
            temp_requires -= batchcur->quantity;
            batch* now = prodcur->item;
            prodcur->item = prodcur->item->next;
            batchcur = prodcur->item;
            free(now);
            continue;
        }
        batchcur = batchcur->next;
    }
    return c;
}
int find_stock(char* pid,int requires){
    int stock = 0;
    product *prodcur = prodhead;
    while(prodcur != NULL){
        batch* batchcur = prodcur->item;
        while(strcmp(prodcur->id,pid) == 0 && batchcur != NULL){
            stock += batchcur->quantity;
            if(stock >= requires){
                return 1;
            }     
            batchcur = batchcur->next;
        }
        if(strcmp(prodcur->id,pid) == 0 && batchcur == NULL){
            
            return 0 ;
        }
        
    prodcur = prodcur->next;
   }
   return 0;
}


int find_promo(cart* cartcur){
    if(PROMOTION == NULL){
        return 0;
    }
    int condition1 = 0;
    int condition2 = 0;
    int condition3 = 0;
    int promo = 0;
    cartitem* cartitem_now = cartcur->item;
    while(cartitem_now != NULL){
        if(strcmp(cartitem_now->pid,PROMOTION->a) ==0){
            condition1 = 1;
            if(cartitem_now->quantity >= PROMOTION->least){
                condition3 = 1;
            }
        }
        else if(strcmp(cartitem_now->pid,PROMOTION->b) == 0){
            condition2 = 1;
        }
        
        if(condition1 == 1 && condition2 == 1 && condition3 == 1){
            promo = 1;
            return promo;
        }
        cartitem_now = cartitem_now->next;;
    }
    return promo;
}
void close_cart(cart* cart_target, cart* cart_prev){
    if(cart_prev == NULL){
        carthead = cart_target->next;
    }
    else{
        cart_prev->next = cart_target->next;
    }
    cartitem* it = cart_target->item;
    while(it != NULL){
        cartitem* now = it;
        it = it->next;
        free(now);
    }
    free(cart_target);
}
cartitem* find_cartitem(cart* cart_target, char* pid){
    cartitem* it = cart_target->item;
    while(it != NULL){
        if(strcmp(it->pid,pid) == 0){
            return it;
        }
        it = it->next;
    }
    return NULL;
}
product* findgift(){
    int min = 0;
    product* prodcur = prodhead;
    product* min_profit = NULL;
    while(prodcur != NULL){
        if(prodcur->price != -1 && prodcur->item != NULL){
            int t = prodcur->price-prodcur->item->unit_cost;
            if(min_profit == NULL || t<min || (t == min && strcmp(min_profit->id,prodcur->id)>0 )){
                min_profit = prodcur;
                min = t;
            }
        }
        prodcur = prodcur->next;
    }
    return min_profit;
}
void CHECKOUT(char* cart_id){
    cart* cartcur = carthead;
    cart* cart_target = NULL;
    cart* cart_prev = NULL;
    cartitem* cartitemcur = NULL;
    product* prodcur = NULL;
    int promo = 0;
    while(cartcur != NULL){
        if(strcmp(cartcur->id,cart_id) == 0){
            cart_target = cartcur;
            break;
        }
        cart_prev = cartcur;
        cartcur = cartcur->next;
    }
    
    if(cart_target == NULL){
        printf("ERR NO_CART\n");
        return ;
    }
    prodcur = prodhead;
    while(prodcur != NULL){
        cartitemcur = find_cartitem(cart_target,prodcur->id);
        if(cartitemcur != NULL){
            if(prodcur->price == -1){
                printf("ERR NO_PRICE\n");
                close_cart(cart_target,cart_prev);
                return;
            }
            if(!find_stock(prodcur->id,cartitemcur->quantity)){
                printf("ERR INSUFFICIENT %s\n",prodcur->id);
                close_cart(cart_target,cart_prev);
                return ;
            }
        }
        prodcur = prodcur->next;
    }
    promo = find_promo(cart_target);
    int receipt_total = 0;
    int receipt_cost = 0;
    int gift_cost = 0;
    printf("RECEIPT %s\n", cart_id);

    prodcur = prodhead;
    while(prodcur != NULL){
        cartitemcur = find_cartitem(cart_target,prodcur->id);
        if(cartitemcur != NULL){
            int P = 100;
            if(promo == 1 && strcmp(prodcur->id, PROMOTION->b) == 0){
                P = PROMOTION->percent;
            }
            int subtotal = (prodcur->price * cartitemcur->quantity * P + 50) / 100;

            if(P != 100){
                printf("  %s x%d @%d *%d%% = %d\n", prodcur->id, cartitemcur->quantity, prodcur->price, P, subtotal);
            }
            else{
                printf("  %s x%d @%d = %d\n", prodcur->id, cartitemcur->quantity, prodcur->price, subtotal);
            }

            receipt_total += subtotal;
            receipt_cost += renew_stock(prodcur->id, cartitemcur->quantity);
        }
        prodcur = prodcur->next;
    }
    printf("TOTAL %d\n", receipt_total);
    printf("COST %d\n", receipt_cost);
    int count = receipt_total/1000;
    int given = 0;

    for(int i=0;i<count;i++){
        product* gift = findgift();
        if(gift == NULL){
            break;
        }
        int t = renew_stock(gift->id,1);
        gift_cost += t;
        given++;
        printf("GIFT %s @%d\n",gift->id,t);
    }
    if(given == 0){
        printf("GIFT none\n");
    }
    if(given < count){
        printf("GIFT_SHORT %d\n",count-given);
    }
    printf("PROFIT %d\n",receipt_total-receipt_cost-gift_cost);
    total += receipt_total;
    cost += receipt_cost;
    giftcost += gift_cost;
    close_cart(cart_target,cart_prev);
}

void query(char* pid){
    product* p = find_product(pid);
    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }
    int stock = 0;
    batch* b = p->item;
    while(b != NULL){
        stock += b->quantity;
        b = b->next;
    }
    if(p->price == -1){
        printf("QUERY %s %s price=none stock=%d\n",p->id,p->name,stock);
    }
    else{
        printf("QUERY %s %s price=%d stock=%d\n",p->id,p->name,p->price,stock);
    }
    b = p->item;
    while(b != NULL){
        printf("  #%d qty=%d cost=%d\n",b->id,b->quantity,b->unit_cost);
        b = b->next;
    }
}

void report(){
    printf("REPORT\n");
    product* p = prodhead;
    while(p != NULL){
        int stock = 0;
        int value = 0;
        batch* b = p->item;
        while(b != NULL){
            stock += b->quantity;
            value += b->quantity*b->unit_cost;
            b = b->next;
        }
        if(stock > 0){
            printf("  %s stock=%d value=%d\n",p->id,stock,value);
        }
        p = p->next;
    }
    printf("REVENUE %d\n",total);
    printf("COGS %d\n",cost);
    printf("GIFTCOST %d\n",giftcost);
    printf("PROFIT %d\n",total-cost-giftcost);
}

int save(char* file){
    FILE* out = fopen(file,"w");
    if(out == NULL) return -1;
    int count = 0;
    product* p = prodhead;
    while(p != NULL){
        count++;
        p = p->next;
    }
    fprintf(out,"NEXT_BATCH %d\n",next_batch);
    fprintf(out,"PRODUCTS %d\n",count);
    p = prodhead;
    while(p != NULL){
        fprintf(out,"%s %d\n",p->id,p->price);
        fprintf(out,"%s\n",p->name);
        p = p->next;
    }
    if(PROMOTION == NULL){
        fprintf(out,"PROMO 0\n");
    }
    else{
        fprintf(out,"PROMO 1\n");
        fprintf(out,"%s %d %s %d\n",PROMOTION->a,PROMOTION->least,PROMOTION->b,PROMOTION->percent);
    }
    fprintf(out,"TOTALS %d %d %d\n",total,cost,giftcost);
    count = 0;
    p = prodhead;
    while(p != NULL){
        batch* b = p->item;
        while(b != NULL){
            count++;
            b = b->next;
        }
        p = p->next;
    }
    fprintf(out,"BATCHES %d\n",count);
    p = prodhead;
    while(p != NULL){
        batch* b = p->item;
        while(b != NULL){
            fprintf(out,"%s %d %d %d\n",p->id,b->id,b->quantity,b->unit_cost);
            b = b->next;
        }
        p = p->next;
    }
    fclose(out);
    return 0;
}

void free_all(){
    while(prodhead != NULL){
        product* p = prodhead;
        prodhead = prodhead->next;
        while(p->item != NULL){
            batch* now = p->item;
            p->item = p->item->next;
            free(now);
        }
        free(p);
    }
    while(carthead != NULL){
        close_cart(carthead,NULL);
    }
    if(PROMOTION != NULL){
        free(PROMOTION);
        PROMOTION = NULL;
    }
}

int load(char* file){
    FILE* in = fopen(file,"r");
    if(in == NULL) return -1;
    free_all();
    char line[200];
    char pid[16];
    int n = 0;
    fgets(line,200,in);
    sscanf(line,"NEXT_BATCH %d",&next_batch);
    fgets(line,200,in);
    sscanf(line,"PRODUCTS %d",&n);
    for(int i=0;i<n;i++){
        product* new_prod = malloc(sizeof(product));
        fgets(line,200,in);
        sscanf(line,"%15s %d",new_prod->id,&new_prod->price);
        fgets(line,200,in);
        line[strcspn(line,"\r\n")] = '\0';
        strncpy(new_prod->name,line,31);
        new_prod->name[31] = '\0';
        new_prod->item = NULL;
        new_prod->next = NULL;
        insert_product(new_prod);
    }
    fgets(line,200,in);
    sscanf(line,"PROMO %d",&n);
    if(n == 1){
        promo* promotion = malloc(sizeof(promo));
        fgets(line,200,in);
        sscanf(line,"%31s %d %31s %d",promotion->a,&promotion->least,promotion->b,&promotion->percent);
        PROMOTION = promotion;
    }
    fgets(line,200,in);
    sscanf(line,"TOTALS %d %d %d",&total,&cost,&giftcost);
    fgets(line,200,in);
    sscanf(line,"BATCHES %d",&n);
    for(int i=0;i<n;i++){
        batch* new_batch = malloc(sizeof(batch));
        fgets(line,200,in);
        sscanf(line,"%15s %d %d %d",pid,&new_batch->id,&new_batch->quantity,&new_batch->unit_cost);
        new_batch->next = NULL;
        product* p = find_product(pid);
        if(p->item == NULL){
            p->item = new_batch;
        }
        else{
            batch* b = p->item;
            while(b->next != NULL){
                b = b->next;
            }
            b->next = new_batch;
        }
    }
    fclose(in);
    return 0;
}
