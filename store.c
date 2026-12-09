#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "store.h"

// 全域變數

// for product
static Product *store_head = NULL;
static int batch_id = 1;
// for report
static int revenue = 0;
static int cogs = 0;
static int gift_cost = 0;
// for promotion
static char s_require_product[15];
static int s_least_qty;
static char s_promo_product[15];
static int s_discount;
static int s_promo_flag = 0;

Product *find_product(const char *pid)
{
    Product *cur = store_head;
    while (cur != NULL)
    {
        if (strcmp(cur->id, pid) == 0)
        {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

void add_batch(Product *p, int qty, int cost, int id_of_batch)
{
    Batch *new_batch = (Batch *)malloc(sizeof(Batch));
    if (new_batch == NULL)
    {
        exit(1);
    }
    new_batch->batch_id = id_of_batch;
    new_batch->qty = qty;
    new_batch->cost = cost;
    new_batch->next = NULL;

    if (p->tail == NULL)
    {
        p->head = new_batch;
    }
    else
    {
        p->tail->next = new_batch;
    }
    p->tail = new_batch;
}

Product *create_product(char *pid, char *name)
{
    Product *new_product = (Product *)malloc(sizeof(Product));
    if (new_product == NULL)
    {
        exit(1);
    }
    strcpy(new_product->id, pid);
    strcpy(new_product->name, name);
    new_product->head = new_product->tail = NULL;
    new_product->next = NULL;
    new_product->price = -1;

    Product *prev = NULL;
    Product *cur = store_head;

    while (cur != NULL && strcmp(new_product->id, cur->id) > 0)
    {
        prev = cur;
        cur = cur->next;
    }
    new_product->next = cur;
    if (prev == NULL)
    {
        store_head = new_product;
    }
    else
    {
        prev->next = new_product;
    }

    return new_product;
}

int import_file(const char *file_name)
{
    FILE *fin = fopen(file_name, "r");
    if (fin == NULL)
    {
        return -1;
    }

    int count = 0;
    char buf[256];
    while (fgets(buf, sizeof(buf), fin) != NULL)
    {
        buf[strcspn(buf, "\r\n")] = '\0';

        char *p1 = strstr(buf, "###");
        char *p2 = strstr(buf, "@@@");
        char *p3 = strstr(buf, "&&&");

        int len;

        char pid[16];
        len = p1 - buf;
        memcpy(pid, buf, len);
        pid[len] = '\0';

        char name[32];
        len = p2 - p1 - 3;
        memcpy(name, p1 + 3, len);
        name[len] = '\0';

        int qty = atoi(p2 + 3);
        int cost = atoi(p3 + 3);

        Product *p = find_product(pid);

        if (p == NULL)
        {
            p = create_product(pid, name);
        }
        add_batch(p, qty, cost, batch_id);
        batch_id++;

        count++;
    }
    fclose(fin);

    return count;
}

int save_file(const char *filename)
{
    FILE *fout = fopen(filename, "w");
    if (fout == NULL)
    {
        return -1; // ERR FILE_OPEN
    }

    // BATCH_ID
    fprintf(fout, "NEXT_BATCH %d\n", batch_id);

    // PRODUCT_LIST
    Product *cur = store_head;

    int product_count = 0;
    while (cur != NULL)
    {
        product_count++;
        cur = cur->next;
    }
    fprintf(fout, "PRODUCTS %d\n", product_count);

    cur = store_head;
    while (cur != NULL)
    {
        fprintf(fout, "%s %d\n", cur->id, cur->price);
        fprintf(fout, "%s\n", cur->name);

        cur = cur->next;
    }

    // PROMOTION
    if (s_promo_flag == 1)
    {
        fprintf(fout, "PROMO 1\n");
        fprintf(fout, "%s %d %s %d\n", s_require_product, s_least_qty, s_promo_product, s_discount);
    }
    else
    {
        fprintf(fout, "PROMO 0\n");
    }

    // REPORT OVERALL STATUS
    fprintf(fout, "TOTALS %d %d %d\n", revenue, cogs, gift_cost);

    // BATCHES LIST
    int batch_count = 0;
    cur = store_head;
    while (cur != NULL)
    {
        Batch *b_cur = cur->head;
        while (b_cur != NULL)
        {
            batch_count++;
            b_cur = b_cur->next;
        }
        cur = cur->next;
    }
    fprintf(fout, "BATCHES %d\n", batch_count);

    cur = store_head;
    while (cur != NULL)
    {
        Batch *b_cur = cur->head;
        while (b_cur != NULL)
        {
            fprintf(fout, "%s %d %d %d\n", cur->id, b_cur->batch_id, b_cur->qty, b_cur->cost);
            b_cur = b_cur->next;
        }
        cur = cur->next;
    }

    fclose(fout);

    return 0;
}

int load_file(const char *filename)
{
    FILE *fin = fopen(filename, "r");
    if (fin == NULL)
    {
        return -1; // ERR FILE_OPEN
    }

    free_all();

    char buf[256];

    // BATCH_ID
    fgets(buf, sizeof(buf), fin);
    sscanf(buf, "NEXT_BATCH %d", &batch_id);

    // LOAD PRODUCTS
    int product_qty;
    fgets(buf, sizeof(buf), fin);
    sscanf(buf, "PRODUCTS %d", &product_qty);

    for (int i = 0; i < product_qty; i++)
    {
        char L_pid[16], L_name[32];
        int L_price;

        fgets(buf, sizeof(buf), fin);
        sscanf(buf, "%15s %d", L_pid, &L_price);
        fgets(buf, sizeof(buf), fin);
        buf[strcspn(buf, "\r\n")] = '\0';
        strcpy(L_name, buf);

        create_product(L_pid, L_name);
        find_product(L_pid)->price = L_price;
    }

    // PROMOTION
    fgets(buf, sizeof(buf), fin);
    sscanf(buf, "PROMO %d", &s_promo_flag);
    s_promo_flag = 0;
    if (s_promo_flag == 1)
    {
        fgets(buf, sizeof(buf), fin);
        sscanf(buf, "%15s %d %15s %d", s_require_product, &s_least_qty, s_promo_product, &s_discount);
    }

    // LOAD OVERALL STATUS
    fgets(buf, sizeof(buf), fin);
    sscanf(buf, "TOTALS %d %d %d", &revenue, &cogs, &gift_cost);

    // LOAD BATCHES
    int batches_qty;
    char L_pid[16];
    fgets(buf, sizeof(buf), fin);
    sscanf(buf, "BATCHES %d", &batches_qty);

    for (int i = 0; i < batches_qty; i++)
    {
        int L_batch_qty, L_batch_cost, L_batch_id;

        fgets(buf, sizeof(buf), fin);
        sscanf(buf, "%15s %d %d %d", L_pid, &L_batch_id, &L_batch_qty, &L_batch_cost);

        add_batch(find_product(L_pid), L_batch_qty, L_batch_cost, L_batch_id);
    }

    fclose(fin);

    return 0;
}

int price_product(const char *pid, int price)
{
    Product *temp = find_product(pid);
    if (temp != NULL)
    {
        temp->price = price;

        printf("OK PRICE %s %d\n", pid, price);

        return 1;
    }
    else
    {
        return 0;
    }
}

int product_stock(Product *p)
{
    int stock = 0;
    Batch *cur = p->head;
    while (cur != NULL)
    {
        stock += cur->qty;
        cur = cur->next;
    }
    return stock;
}

int query_product(const char *pid)
{
    Product *temp = find_product(pid);
    int stock = product_stock(temp);

    if (temp != NULL)
    {
        // count the stat of product
        printf("QUERY %s %s price=", temp->id, temp->name);
        if (temp->price == -1)
        {
            printf("none ");
        }
        else
        {
            printf("%d ", temp->price);
        }
        printf("stock=%d\n", stock);

        // print the detail batches of product
        Batch *cur = temp->head;
        while (cur != NULL)
        {
            printf("  #%d qty=%d cost=%d\n", cur->batch_id, cur->qty, cur->cost);
            cur = cur->next;
        }

        return 0;
    }
    else
    {
        return 1;
    }
}

void report()
{
    Product *cur = store_head;
    printf("REPORT\n");

    while (cur != NULL)
    {
        int stock = 0, value = 0;
        Batch *bat_cur = cur->head;

        while (bat_cur != NULL)
        {
            stock += bat_cur->qty;
            value += bat_cur->qty * bat_cur->cost;

            bat_cur = bat_cur->next;
        }

        if (stock > 0)
        {
            printf("  %s stock=%d value=%d\n", cur->id, stock, value);
        }

        cur = cur->next;
    }

    printf("REVENUE %d\nCOGS %d\nGIFTCOST %d\nPROFIT %d\n", revenue, cogs, gift_cost, revenue - cogs - gift_cost);
}

int take_fifo(Product *p, int needed_qty)
{
    int total_cost = 0;
    while (needed_qty > 0)
    {
        if (p->head->qty > needed_qty)
        {
            p->head->qty -= needed_qty;
            total_cost += needed_qty * p->head->cost;

            break;
        }
        else
        {
            total_cost += p->head->qty * p->head->cost;
            needed_qty -= p->head->qty;

            Batch *b = p->head;
            p->head = b->next;
            if (p->head == NULL)
            {
                p->tail = NULL;
            }
            free(b);

            if (needed_qty == 0)
            {
                break;
            }
        }
    }

    return total_cost;
}

void add_total(int total, int cost, int cost_of_gift)
{
    revenue += total;
    cogs += cost;
    gift_cost += cost_of_gift;
}

void set_promo(char *A, int N, char *B, int P)
{
    strcpy(s_require_product, A);
    s_least_qty = N;
    strcpy(s_promo_product, B);
    s_discount = P;

    s_promo_flag = 1;
}

void get_promo(char *A, int *N, char *B, int *P, int *flag)
{
    if (s_promo_flag == 1)
    {
        strcpy(A, s_require_product);
        *N = s_least_qty;
        strcpy(B, s_promo_product);
        *P = s_discount;
        *flag = 1;
    }
    else
    {
        *flag = 0;
    }
}

Product *pick_gift(void)
{
    Product *cur = store_head;
    Product *chosen_gift = NULL;

    while (cur != NULL)
    {
        if (cur->price != -1 && cur->head != NULL)
        {
            if (chosen_gift == NULL)
            {
                chosen_gift = cur;
            }
            else if ((cur->price - cur->head->cost) < (chosen_gift->price - chosen_gift->head->cost))
            {
                chosen_gift = cur;
            }
        }
        cur = cur->next;
    }

    return chosen_gift;
}

void free_all()
{
    while (store_head != NULL) // free all mem
    {
        Product *next_product = store_head->next; // remember the next product

        while (store_head->head != NULL) // free batches of this product
        {
            Batch *cur_batch = store_head->head;
            if (cur_batch == NULL) // no batch
            {
                continue;
            }

            store_head->head = cur_batch->next; // prepare to free this batch so head to next
            if (store_head->head == NULL)       // last batch
            {
                store_head->tail = NULL;
            }
            free(cur_batch);
        }

        free(store_head); // free product after free all its batch
        store_head = next_product;
    }

    store_head = NULL;
}