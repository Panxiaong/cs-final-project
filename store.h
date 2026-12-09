#ifndef STORE_H
#define STORE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 批次結構
typedef struct Batch
{
    int batch_id;
    int qty;
    int cost;

    struct Batch *next;
} Batch;

// 商店商品結構
typedef struct Product
{
    char id[16];
    char name[32];
    int price;

    struct Product *next;
    struct Batch *head, *tail;
} Product;

// store.c函式
Product *find_product(const char *pid);
void add_batch(Product *p, int qty, int cost,int id_of_batch);
Product *create_product(char *pid, char *name);
int import_file(const char *file_name);
int save_file(const char *filename);
int load_file(const char *filename);
int price_product(const char *pid, int price);
int product_stock(Product *p);
int query_product(const char *pid);
void report();
int take_fifo(Product *p, int needed_qty);
void add_total(int total, int cost, int gift_cost);
void set_promo(char *A, int N, char *B, int P);
void get_promo(char *A, int *N, char *B, int *P, int *flag);
Product *pick_gift(void);
void free_all();

#endif