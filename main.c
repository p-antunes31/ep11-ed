#include <stdio.h>

#include "queue.h"

#define CHECKOUTS 3

// Use only the functions of queue.h to handle the queues.
static int shortest_queue(Queue *queues[], const int open[])
{
   int shortest = -1;
   for (int i = 0; i < CHECKOUTS; i++)
      if (open[i] &&
          (shortest == -1 || q_size(queues[i]) < q_size(queues[shortest])))
         shortest = i;
   return shortest;
}

static void place_customer(Queue *queues[], const int open[], int ticket)
{
   int checkout = shortest_queue(queues, open);
   q_enqueue(queues[checkout], ticket);
   printf("Cliente %d -> caixa %d\n", ticket, checkout);
}

int main(void)
{
   FILE *events = fopen("events.txt", "r");
   if (events == NULL)
   {
      fprintf(stderr, "Erro ao abrir events.txt.\n");
      return 1;
   }

   Queue *queues[CHECKOUTS] = {NULL};
   int open[CHECKOUTS] = {1, 1, 1};
   for (int i = 0; i < CHECKOUTS; i++)
   {
      queues[i] = q_create();
      if (queues[i] == NULL)
      {
         fprintf(stderr, "Erro ao alocar fila.\n");
         for (int j = 0; j < i; j++)
            q_free(queues[j]);
         fclose(events);
         return 1;
      }
   }

   char event;
   int valid = 1;
   while (fscanf(events, " %c", &event) == 1)
   {
      if (event == 'C')
      {
         int ticket;
         if (fscanf(events, "%d", &ticket) != 1)
         {
            valid = 0;
            break;
         }
         place_customer(queues, open, ticket);
      }
      else if (event == 'A')
      {
         for (int i = 0; i < CHECKOUTS; i++)
            if (open[i])
            {
               if (q_size(queues[i]) == 0)
                  printf("Caixa %d sem clientes\n", i);
               else
                  printf("Caixa %d atende %d\n", i, q_dequeue(queues[i]));
            }
      }
      else if (event == 'F')
      {
         int checkout;
         if (fscanf(events, "%d", &checkout) != 1 ||
             checkout < 0 || checkout >= CHECKOUTS || !open[checkout])
         {
            valid = 0;
            break;
         }
         open[checkout] = 0;
         if (shortest_queue(queues, open) == -1)
         {
            valid = 0;
            break;
         }
         printf("Caixa %d fechado\n", checkout);
         while (q_size(queues[checkout]) > 0)
            place_customer(queues, open, q_dequeue(queues[checkout]));
      }
      else
      {
         valid = 0;
         break;
      }
   }

   if (ferror(events))
      valid = 0;
   fclose(events);
   if (valid)
   {
      printf("Situação final\n");
      for (int i = 0; i < CHECKOUTS; i++)
      {
         printf("Caixa %d:", i);
         if (!open[i])
            printf(" fechado");
         else
         {
            int size = q_size(queues[i]);
            if (size == 0)
               printf(" vazio");
            // A complete rotation preserves the original FIFO order.
            for (int j = 0; j < size; j++)
            {
               int ticket = q_dequeue(queues[i]);
               printf(" %d", ticket);
               q_enqueue(queues[i], ticket);
            }
         }
         printf("\n");
      }
   }
   else
      fprintf(stderr, "Erro ao ler eventos.\n");

   for (int i = 0; i < CHECKOUTS; i++)
      q_free(queues[i]);
   if (!valid)
      return 1;
   return 0;
}
