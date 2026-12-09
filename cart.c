#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "store.h"
#include "cart.h"

// 全域變數
static Cart *cart_head = NULL;

Cart *create_cart(char *cid)
{
    Cart *new_cart = (Cart *)malloc(sizeof(Cart));

    if (new_cart == NULL)
    {
        exit(1);
    }
    strcpy(new_cart->cid, cid);
    new_cart->head = NULL;
    new_cart->next = NULL;

    if (cart_head == NULL)
    {
        cart_head = new_cart;
    }
    else
    {
        new_cart->next = cart_head;
        cart_head = new_cart;
    }

    return new_cart;
}

Cart *find_cart(char *cid)
{
    Cart *cur = cart_head;
    while (cur != NULL)
    {
        if (strcmp(cur->cid, cid) == 0)
        {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

int add_item(char *cid, char *pid, int qty)
{
    Cart *temp_c = find_cart(cid);
    if (temp_c == NULL)
    {
        return -1; // ERR NO_CART
    }
    Product *temp_p = find_product(pid);
    if (temp_p == NULL)
    {
        return -2; // ERR NO_PRODUCT
    }

    CartItem *prev = NULL;
    CartItem *cur = temp_c->head;

    while (cur != NULL && strcmp(pid, cur->id) > 0)
    {
        prev = cur;
        cur = cur->next;
    }

    if (cur != NULL && strcmp(pid, cur->id) == 0)
    {
        cur->qty += qty;

        return cur->qty;
    }

    CartItem *new_item = (CartItem *)malloc(sizeof(CartItem));
    if (new_item == NULL)
    {
        exit(1);
    }
    strcpy(new_item->id, pid);
    new_item->qty = qty;
    new_item->next = cur;

    if (prev == NULL)
    {
        temp_c->head = new_item;
    }
    else
    {
        prev->next = new_item;
    }

    return qty;
}

void close_cart(Cart *c)
{
    while (c->head != NULL)
    {
        CartItem *cur_item = c->head;
        c->head = cur_item->next;
        free(cur_item);
    }
    Cart *clear_cart = cart_head;
    if (c == cart_head)
    {
        cart_head = c->next;
        free(c);
    }
    else
    {
        while (clear_cart->next != c)
        {
            clear_cart = clear_cart->next;
        }
        clear_cart->next = c->next;
        free(c);
    }
}

void close_all_carts(void)
{
    while (cart_head != NULL)
    {
        close_cart(cart_head);
    }
}

int checkout(char *cid, char *bad_pid)
{
    Cart *this_cart = find_cart(cid);
    if (this_cart == NULL)
    {
        return -1; // ERR NO_CART
    }
    // check if items in cart are sufficient
    CartItem *check_stock = this_cart->head;
    while (check_stock != NULL)
    {
        Product *p = find_product(check_stock->id);
        if (p->price == -1)
        {
            close_cart(this_cart);

            return -2; // ERR NO_PRICE
        }
        if (check_stock->qty > product_stock(p))
        {
            strcpy(bad_pid, check_stock->id);
            close_cart(this_cart);

            return -3; // ERR INSUFFICIENT <pid>
        }
        check_stock = check_stock->next;
    }

    // legal cart->printing receipt
    printf("RECEIPT %s\n", cid);
    CartItem *final_checkout = this_cart->head;
    int total = 0, cost = 0;

    // check if promotion is success
    char required_product[16], promo_product[16];
    int least_qty, promo_discount, promo_flag, promo_success = 0;
    get_promo(required_product, &least_qty, promo_product, &promo_discount, &promo_flag);
    if (promo_flag == 1)
    {
        while (final_checkout != NULL)
        {
            if (strcmp(final_checkout->id, required_product) == 0 && final_checkout->qty >= least_qty)
            {
                promo_success = 1;
            }
            final_checkout = final_checkout->next;
        }
        final_checkout = this_cart->head;
    }

    // start counting and dealing the product
    int discount;
    while (final_checkout != NULL)
    {
        Product *p = find_product(final_checkout->id);
        if (promo_success == 1 && strcmp(final_checkout->id, promo_product) == 0)
        {
            discount = promo_discount;
        }
        else
        {
            discount = 100;
        }
        int sub_total = (final_checkout->qty * p->price * discount + 50) / 100;

        printf("  %s x%d @%d ", final_checkout->id, final_checkout->qty, p->price);
        if (discount == 100)
        {
            printf("= %d\n", sub_total);
        }
        else
        {
            printf("*%d%% = %d\n", discount, sub_total);
        }

        total += sub_total;
        cost += take_fifo(p, final_checkout->qty);

        final_checkout = final_checkout->next;
    }

    printf("TOTAL %d\nCOST %d\n", total, cost);

    // dealing gift
    int gift_to_give = total / 1000, gift_cost = 0, given_check = 0;

    if (gift_to_give == 0)
    {
        printf("GIFT none\n");
    }
    while (gift_to_give > 0)
    {
        Product *gift = pick_gift();
        if (gift == NULL)
        {
            if (given_check == 0)
            {
                printf("GIFT none\n");
            }
            break;
        }
        else
        {
            int unit_cost = take_fifo(gift, 1);
            gift_cost += unit_cost;
            printf("GIFT %s @%d\n", gift->id, unit_cost);
            given_check = 1;

            gift_to_give--;
        }
    }
    if (gift_to_give > 0)
    {
        printf("GIFT_SHORT %d\n", gift_to_give);
    }

    add_total(total, cost, gift_cost);
    printf("PROFIT %d\n", total - cost - gift_cost);

    close_cart(this_cart);

    return 0;
}