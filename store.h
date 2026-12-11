#ifndef STORE_H
#define STORE_H
typedef struct batch{
    int id;
    int unit_cost;
    int quantity;
    struct batch* next;
}batch;
typedef struct product{
    char id[16];
    char name[32];
    int price;
    batch* item;
    struct product *next;
}product;

typedef struct promo{
    int least;
    char a[32];
    char b[32];
    int  percent;
}promo;
typedef struct cartitem{
    char pid[16];
    product* new_prod;
    int quantity;
    struct cartitem* next;
}cartitem;
typedef struct cart{
    char id[16];
    cartitem* item;
    struct cart *next;
}cart;
int import(char* file);
void price(char *p,int n);
void PROMO(char *p, int m, char *q, int n);
void add_cart(const char *p);
void add_item(char *cid, char *pid,int qty);
void CHECKOUT(char* card_id);
int renew_stock(char* pid,int requires);
int find_stock(char* pid,int requires);
int find_promo(cart* cartcur);
void query(char* pid);
void report();
int save(char* file);
int load(char* file);
void free_all();

#endif