#include<stdio.h>
#include<stdlib.h>

typedef struct {
    int id;
    float weight;
    char type[30];
    int toxic_score;
    char status[20];
} Waste;


typedef struct node {
    Waste val;
    struct node *suiv;
} node;


typedef struct queue
{
    node *front; 
    node *end;
}queue;




void display_types(char type[30]){
    printf("Type,%s",type);

}




float weight_per_type(queue *q, char *type)
{
    float sum=0.0;
    node *aux;
    if (q == NULL){
        return 0.0;}
    aux = (*q).front;
    while (aux !=NULL){
        if (strcmp((*aux).val.type, type)==0){
            sum =sum +(*aux).val.weight;}
        aux= (*aux).suiv;}
    return sum;
}

float recovery_rate_per_type(char *type)
{
    int i;
    for (i = 0; i < NUM_TYPES; i++) {
        if (strcmp(type, type_names[i]) == 0) {
            return type_yields[i];}}
return 0.0;
}

float recycled_weight(queue *q)
{
    float sum = 0.0;
    node *aux;
    if (q == NULL) {
        return 0.0; }
    aux = (*q).front;
    while (aux != NULL) {
        if (strcmp((*aux).val.status, "treated") == 0) {
            sum =sum +(*aux).val.weight * recovery_rate_per_type((*aux).val.type);
     }
        aux = (*aux).suiv;}
    return sum;
}


int toxic_count(queue *q) //t7sb 9adch mn w7da toxiccount akber m 7
{
    int count = 0;
    node *aux;

    if (q == NULL) {
        return 0;
    }

    aux = (*q).front;
    while (aux != NULL) {
        if ((*aux).val.toxic_score >= 7) {
            count++;
        }
        aux = (*aux).suiv;
    }
    return count;
}