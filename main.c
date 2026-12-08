#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "store.h"

int main()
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
            report(store_head);
        }
        else if (strcmp(operation, "QUIT") == 0)
        {
            free_all();
            free(store_head);
            printf("BYE\n");

            break;
        }
    }

    return 0;
}