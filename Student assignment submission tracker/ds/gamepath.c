#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

typedef struct Stack {
    Node* top;
} Stack;

typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

typedef struct Tree {
    char decision[30];
    struct Tree* left;
    struct Tree* right;
} Tree;

int graph[MAX][MAX], visited[MAX];
int n=5;

void push(Stack* s,int x,int y){
    Node* t=(Node*)malloc(sizeof(Node));
    t->x=x; t->y=y; t->next=s->top;
    s->top=t;
}

Node* pop(Stack* s){
    if(!s->top) return NULL;
    Node* t=s->top;
    s->top=s->top->next;
    return t;
}

void enqueue(Queue* q,int x,int y){
    Node* t=(Node*)malloc(sizeof(Node));
    t->x=x; t->y=y; t->next=NULL;
    if(!q->rear) q->front=q->rear=t;
    else { q->rear->next=t; q->rear=t; }
}

Node* dequeue(Queue* q){
    if(!q->front) return NULL;
    Node* t=q->front;
    q->front=q->front->next;
    if(!q->front) q->rear=NULL;
    return t;
}

void addEdge(int u,int v){
    graph[u][v]=1;
    graph[v][u]=1;
}

void bfs(int start){
    int q[MAX], front=0, rear=0;
    for(int i=0;i<n;i++) visited[i]=0;
    visited[start]=1; q[rear++]=start;
    while(front!=rear){
        int node=q[front++];
        printf("%d ",node);
        for(int i=0;i<n;i++){
            if(graph[node][i]&&!visited[i]){
                visited[i]=1; q[rear++]=i;
            }
        }
    }
}

Tree* newTreeNode(char* d){
    Tree* t=(Tree*)malloc(sizeof(Tree));
    strcpy(t->decision,d);
    t->left=t->right=NULL;
    return t;
}

void inorder(Tree* t){
    if(t){
        inorder(t->left);
        printf("%s ",t->decision);
        inorder(t->right);
    }
}

int main(){
    int playerX=0,playerY=0;
    Stack history={NULL};
    Queue moves={NULL,NULL};

    addEdge(0,1); addEdge(0,2); addEdge(1,3); addEdge(2,4);

    printf("Player initial position: (%d,%d)\n",playerX,playerY);
    enqueue(&moves,1,0);
    enqueue(&moves,1,1);
    enqueue(&moves,2,1);
    printf("Executing move queue:\n");
    Node* mv;
    while((mv=dequeue(&moves))){
        push(&history,playerX,playerY);
        playerX=mv->x; playerY=mv->y;
        printf("Moved to (%d,%d)\n",playerX,playerY);
    }
    printf("Undo last move:\n");
    Node* prev=pop(&history);
    if(prev){ playerX=prev->x; playerY=prev->y; }
    printf("Current position: (%d,%d)\n",playerX,playerY);

    printf("BFS traversal of map:\n");
    bfs(0);
    printf("\nAI decision tree:\n");
    Tree* root=newTreeNode("Move");
    root->left=newTreeNode("Attack");
    root->right=newTreeNode("Defend");
    inorder(root);
    printf("\n");

    Node* list=NULL,*tail=NULL;
    for(int i=0;i<3;i++){
        Node* temp=(Node*)malloc(sizeof(Node));
        temp->x=i; temp->y=i+1; temp->next=NULL;
        if(!list) list=tail=temp; else { tail->next=temp; tail=temp; }
    }
    printf("Game object list:\n");
    for(Node* p=list;p;p=p->next) printf("Obj(%d,%d) ",p->x,p->y);
    printf("\n");
    return 0;
}