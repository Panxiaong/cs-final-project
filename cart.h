#ifndef CART_H
#define CART_H

// 購物車商品結構
typedef struct CartItem
{
    char id[16];
    int qty;
    struct CartItem *next;
} CartItem;

// 購物車結構
typedef struct Cart
{
    char cid[16];

    struct Cart *next;
    struct CartItem *head;
} Cart;

// cart.c函式
Cart *create_cart(char *cid);
Cart *find_cart(char *cid);
int add_item(char *cid, char *pid, int qty);
int checkout(char *cid, char *bad_pid);
void close_cart(Cart *c);
void close_all_carts(void);

#endif