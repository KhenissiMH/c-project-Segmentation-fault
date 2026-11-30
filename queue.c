#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h> 
typedef struct {
    int id;
    float weight;
    char type[30];
    int toxic_score;
    char status[20];
} Waste;

typedef struct Node {
    Waste val;
    struct Node *suiv;
} Node;

typedef struct queue
{
    Node *front; 
    Node *rear;
}queue;


Node* createnode (Waste waste){
    Node * n = (Node*)malloc(sizeof(Node));
    n->val=waste;
    n->suiv=NULL;
    return n;
}

queue * createqueue(){
    queue *q=(queue*)malloc(sizeof(queue));
    q->front=NULL;
    q->rear=NULL;
    return q;
}

bool isempty(queue *q){
    return (q->front==NULL);
}

void enqueue(queue *q, Waste data){
    Node* n=createnode(data);
    if (q->rear==NULL) {
        q->rear=n;
        q->front=n;
        return;
    }
    else{
        q->rear->suiv=n;
        q->rear=n;
    }
}

Waste dequeue(queue *q){
    if (isempty(q)) {
        printf("the queue is empty");
        Waste nullwaste;
        nullwaste.id=0;
        return nullwaste;
    }
    Node *temp =q->front;
    q->front=q->front->suiv;
    if (q->front==NULL){q->rear=NULL;}
    Waste waste =temp->val;
    free(temp);
    return waste;
}

Waste peek_next(queue *q){
    if (isempty(q)){
        printf("the queue is empty");
        Waste nullwaste;
        nullwaste.id=0;
        return nullwaste;
    }
    return(q->rear->val);
}

void display_queue (queue *q){
    Node *temp = q->front;
    while(temp != NULL){
        printf("ID: %d, Weight: %.2f, Type: %s, Toxic Score: %d, Status: %s\n", temp->val.id, temp->val.weight, temp->val.type, temp->val.toxic_score, temp->val.status);
        temp = temp->suiv;
    }
    printf("NULL\n");
}


