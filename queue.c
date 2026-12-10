#include "queue.h"

#include <stdlib.h>
#include <stdio.h>

struct queue_node
{
   int info;
   QueueNode *next;
};

struct queue
{
   QueueNode *first;
   QueueNode *last;
   int size;
};

Queue *q_create(void)
{
   Queue *q = malloc(sizeof(Queue));
   if (q == NULL)
      return NULL;

   q->first = NULL;
   q->last = NULL;
   q->size = 0;
   return q;
}

void q_enqueue(Queue *q, int x)
{
   QueueNode *node = malloc(sizeof(QueueNode));
   if (node == NULL)
   {
      fprintf(stderr, "Erro ao alocar cliente.\n");
      exit(EXIT_FAILURE);
   }

   node->info = x;
   node->next = NULL;
   if (q->last == NULL)
      q->first = node;
   else
      q->last->next = node;
   q->last = node;
   q->size++;
}

int q_dequeue(Queue *q)
{
   QueueNode *node = q->first;
   int x = node->info;
   q->first = node->next;
   q->size--;
   if (q->first == NULL)
      q->last = NULL;
   free(node);
   return x;
}

int q_size(Queue *q)
{
   return q->size;
}

void q_free(Queue *q)
{
   if (q == NULL)
      return;
   while (q->first != NULL)
   {
      QueueNode *node = q->first;
      q->first = node->next;
      free(node);
   }
   free(q);
}
