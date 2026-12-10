#include <stdio.h>
#include <string.h>

#include "store.h"
#include "cart.h"

int main(void)
{
    char buf[256], operation[20];
    while (fgets(buf, sizeof(buf), stdin) != NULL)
    {
        if (sscanf(buf, "%19s", operation) != 1)
        {
            continue;
        }

        if (strcmp(operation, "IMPORT") == 0)
        {
            char file[130];
            if (sscanf(buf, "IMPORT %129s", file) == 1)
            {
                int check = import_file(file);
                if (check == -1)
                {
                    printf("ERR FILE_OPEN\n");
                }
                else
                {
                    printf("OK IMPORT %d\n", check);
                }
            }
        }
        else if (strcmp(operation, "SAVE") == 0)
        {
            char file[130];
            if (sscanf(buf, "SAVE %129s", file) == 1)
            {
                int check = save_file(file);
                if (check == -1)
                {
                    printf("ERR FILE_OPEN\n");
                }
                else
                {
                    printf("OK SAVE\n");
                }
            }
        }
        else if (strcmp(operation, "LOAD") == 0)
        {
            char file[130];
            if (sscanf(buf, "LOAD %129s", file) == 1)
            {
                int check = load_file(file);
                if (check == -1)
                {
                    printf("ERR FILE_OPEN\n");
                }
                else
                {
                    close_all_carts();
                    printf("OK LOAD\n");
                }
            }
        }
        else if (strcmp(operation, "QUERY") == 0)
        {
            char pid[16];
            if (sscanf(buf, "QUERY %15s", pid) == 1)
            {
                int check = query_product(pid);
                if (check == 0)
                {
                    printf("ERR NO_PRODUCT\n");
                }
            }
        }
        else if (strcmp(operation, "PRICE") == 0)
        {
            char pid[16];
            int price;
            if (sscanf(buf, "PRICE %15s %d", pid, &price) == 2)
            {
                int check = price_product(pid, price);
                if (check == 0)
                {
                    printf("ERR NO_PRODUCT\n");
                }
            }
        }
        else if (strcmp(operation, "REPORT") == 0)
        {
            report();
        }
        else if (strcmp(operation, "CART") == 0)
        {
            char cid[16];
            if (sscanf(buf, "CART %15s", cid) == 1)
            {
                create_cart(cid);
                printf("OK CART %s\n", cid);
            }
        }
        else if (strcmp(operation, "ADD") == 0)
        {
            char cid[16], pid[16];
            int qty;
            if (sscanf(buf, "ADD %15s %15s %d", cid, pid, &qty) == 3)
            {
                int check = add_item(cid, pid, qty);
                if (check == -1)
                {
                    printf("ERR NO_CART\n");
                }
                else if (check == -2)
                {
                    printf("ERR NO_PRODUCT\n");
                }
                else
                {
                    printf("OK ADD %s %s %d\n", cid, pid, check);
                }
            }
        }
        else if (strcmp(operation, "PROMO") == 0)
        {
            char required_product[16], prom_product[16];
            int least_qty, discount;
            if (sscanf(buf, "PROMO %15s %d %15s %d", required_product, &least_qty, prom_product, &discount) == 4)
            {
                set_promo(required_product, least_qty, prom_product, discount);

                printf("OK PROMO\n");
            }
        }
        else if (strcmp(operation, "CHECKOUT") == 0)
        {
            char cid[16], bad_pid[16];
            if (sscanf(buf, "CHECKOUT %15s", cid) == 1)
            {
                int check = checkout(cid, bad_pid);
                if (check == -1)
                {
                    printf("ERR NO_CART\n");
                }
                else if (check == -2)
                {
                    printf("ERR NO_PRICE\n");
                }
                else if (check == -3)
                {
                    printf("ERR INSUFFICIENT %s\n", bad_pid);
                }
            }
        }
        else if (strcmp(operation, "QUIT") == 0)
        {
            free_all();
            close_all_carts();
            printf("BYE\n");

            break;
        }
    }

    return 0;
}