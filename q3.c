#include <stdio.h>
#include <stdlib.h>



struct Book
{
    int id;
    char title[100];
    float price;
    int qty;
};

struct Book *allocateBooks(int n)
{
    struct Book *arr = malloc(n *sizeof(struct Book));
    return arr;
}

void inputBooks(struct Book *books,int n)
{
    for (int i=0;i<n;i++)
    {
        printf("Book %d:\n",i + 1);
        printf("ID: ");
        scanf("%d",&books[i].id);

        printf("Title: ");
        scanf(" %[^\n]",books[i].title);

        printf("Price: ");
        scanf("%f", &books[i].price);

        printf("Quantity: ");
        scanf("%d",&books[i].qty);
    }
}

void displayBooks(struct Book *books, int n)
{
    printf("\n%-8s %-25s %-12s %-8s\n","ID", "Title","Price", "Qty");
    for (int i = 0; i < n; i++)
    {
        printf("%-8d %-25s %-12.2f %-8d\n", books[i].id,books[i].title, books[i].price,books[i].qty);
    }
}

float calculateTotalValue(struct Book *books,int n)
{
    float total = 0;
    for (int i = 0; i < n; i++)
    {
        total = total + (books[i].price * books[i].qty);
    }
    return total;
}

int findMostExpensive(struct Book *books, int n)
{
    int max_idx = 0;
    for (int i = 1; i < n; i++)
    {
        if (books[i].price > books[max_idx].price)
        {
            max_idx = i;
        }
    }
    return max_idx;
}

float calculateMedianPrice(struct Book *books,int n)
{
    float *temp_prices = malloc(n * sizeof(float));
    if (temp_prices == NULL)
    {
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        temp_prices[i] = books[i].price;
    }

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (temp_prices[j] > temp_prices[j + 1])
            {
                float swap = temp_prices[j];
                temp_prices[j] = temp_prices[j + 1];
                temp_prices[j + 1] = swap;
            }
        }
    }

    float med;
    if (n % 2 == 1)
    {
        med = temp_prices[n / 2];
    }
    else
    {
        med = (temp_prices[n / 2 - 1] + temp_prices[n / 2]) / 2;
    }

    free(temp_prices);
    return med;
}

float calculateReorderCost(struct Book *books, int n,int *reorderCount)
{
    *reorderCount = 0;
    float total_cost = 0;

    printf("Reorder report (stock below 5, restock to 10 copies):\n");
    for (int i =0; i <n; i++)
    {
        if (books[i].qty<5)
        {
            int needed = 10 - books[i].qty;
            float cost = needed * (books[i].price * 0.8);
            printf("%s - order %d copies - Rs. %.2f\n", books[i].title,needed, cost);
            total_cost = total_cost + cost;
            (*reorderCount)++;
        }
    }

    return total_cost;
}



int main()
{
    int n = 0;
    while (n <= 0)
    {
        printf("Number of books: ");
        scanf("%d",&n);
        if (n <= 0)
        {
            printf("Please enter a valid number greater than 0.\n");
        }
    }

    struct Book *books = allocateBooks(n);
    if (books == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    inputBooks(books,n);
    displayBooks(books, n);

    float total_val = calculateTotalValue(books,n);
    int exp_idx = findMostExpensive(books, n);
    float med_price = calculateMedianPrice(books,n);

    printf("Total inventory value: Rs. %.2f\n", total_val);
    printf("Most expensive book: %s (Rs. %.2f)\n",books[exp_idx].title, books[exp_idx].price);
    printf("Median price: Rs. %.2f\n",med_price);

    int reorder_count = 0;
    float reorder_cost = calculateReorderCost(books, n,&reorder_count);

    if (reorder_count == 0)
    {
        printf("No books need to be reordered.\n");
    }
    else
    {
        printf("Books to reorder: %d\n",reorder_count);
        printf("Total reorder cost: Rs. %.2f\n", reorder_cost);
    }

    free(books);
    return 0;
}