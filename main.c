#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct page {
	int id;
	char url[50];
	char *description;
}page, *Page;

typedef struct stack {
	struct page *elem;
	struct stack *next; 
}stack, *Stack;

typedef struct tab {
	int id;
	struct page *currentPage;
	struct stack *backwardStack;
	struct stack *forwardStack;
}tab, *Tab;

typedef struct tabsList {
	struct tab *elem;
	struct tabsList *next;
	struct tabsList *prev;
}tabs, *Tabs;

typedef struct browser {
	struct tab *current;
	struct tabsList *list;
}browser, *Browser;

void prelucrare(char s[]){
    if (strchr(s, '\n')){
        int i;
        for (i = 0; s[i] != '\n'; i++);
        s[i] = '\0';
    }
}

void eroare(FILE *g){
    fprintf(g, "403 Forbidden\n");
}

int Id(char s[]){
	int i, id = 0;
	for (i = 5; s[i] != '\0'; i++)
		id = id * 10 + (s[i] - '0');
	return id;
}

int Id_h(char s[]){
	int i, id = 0;
	for (i = 14; s[i] != '\0'; i++)
		id = id * 10 + (s[i] - '0');
	return id;
}

void push(Stack *head, Page p){
    Stack s = (Stack)malloc(sizeof(stack));
    s -> elem = p;
    s -> next = *head;
    *head = s;
}

void pop(Stack *head){
    Stack s = *head;
    *head = (*head) -> next;
    free(s);
}

void init_browser(Browser chrome, Page p) {
    Tab t0 = (Tab)malloc(sizeof(tab));
    t0 -> id = 0;
	t0 -> currentPage = p;
	t0 -> backwardStack = t0 -> forwardStack = NULL;
    chrome -> current = t0;
	Tabs t = (Tabs)malloc(sizeof(tabs));
    chrome -> list = (Tabs)malloc(sizeof(tabs));
    t -> elem = t0;
	t -> next = chrome -> list;
    t -> prev = chrome -> list;
    chrome -> list -> elem = NULL; 
	chrome -> list -> next = t;
    chrome -> list -> prev = t;
}

void new_tab(Browser chrome, Page p, int id) {
	Tab t = (Tab)malloc(sizeof(tab));
	t -> currentPage = p;
	t -> backwardStack = t -> forwardStack = NULL;
	Tabs l = chrome -> list -> prev, nou = (Tabs)malloc(sizeof(tabs));
	nou -> elem = t;
    nou -> elem -> id = id;
	nou -> next = chrome -> list;
	nou -> prev = l;
	l -> next = nou;
    chrome -> list -> prev = nou;
    chrome -> current = nou -> elem;
}

void close(Browser chrome, FILE *g){
	Tabs l = chrome -> list -> next;
    if (chrome -> current == l -> elem)
        eroare(g);
    else{
        l = l -> next;
	    do{
		    if (l -> elem == chrome -> current)
			    break;
		    l = l -> next;
	    }while (l != chrome -> list);
	    chrome -> current = l -> prev -> elem;
	    l -> prev -> next = l -> next;
        l -> next -> prev = l -> prev;
	    free(l);
    }
}

void open(Browser chrome, int id, FILE *g){
	Tabs l = chrome -> list -> next;
	do{
		if (l -> elem -> id == id){
			chrome -> current = l -> elem;
			break;
		}
		l = l -> next;
	}while (l != chrome -> list);
    if (l == chrome -> list)
        eroare(g);
}

void next(Browser chrome){
	Tabs l = chrome -> list -> next;
	do{
		if (l -> elem == chrome -> current){
            if (l -> next == chrome -> list)
                l = l -> next;
			chrome -> current = l -> next -> elem;
			break;
		}
		l = l -> next;
	}while (l != chrome -> list -> next);
}

void prev(Browser chrome){
	Tabs l = chrome -> list -> next;
	do{
		if (l -> elem == chrome -> current){
            if (l -> prev == chrome -> list)
                l = l -> prev;
			chrome -> current = l -> prev -> elem;
			break;
		}
		l = l -> next;
	}while (l != chrome -> list -> next);
}

void pageid(Browser chrome, Page p){
	push(&(chrome -> current -> backwardStack), chrome -> current -> currentPage);
    //printf("DEBUG: Pushed %s to backwardStack\n", chrome->current->backwardStack->elem->url);
    chrome -> current -> currentPage = p;
    while (chrome -> current -> forwardStack != NULL)
        pop(&(chrome -> current -> forwardStack));
}

void backward(Browser chrome, FILE *g){
    if (chrome -> current -> backwardStack == NULL)
        eroare(g);
    else{
        push(&(chrome -> current -> forwardStack), chrome -> current -> currentPage);
        chrome -> current -> currentPage = chrome -> current -> backwardStack -> elem;
        pop(&(chrome -> current -> backwardStack));
    }
}

void forward(Browser chrome, FILE *g){
    if (chrome -> current -> forwardStack == NULL)
        eroare(g);
    else{
        push(&(chrome -> current -> backwardStack), chrome -> current -> currentPage);
        chrome -> current -> currentPage = chrome -> current -> forwardStack -> elem;
        pop(&(chrome -> current -> forwardStack));
    }
}

void print(Browser chrome, FILE *g) {
	Tabs l = chrome -> list -> next;
	while (l != chrome -> list){
		if (l -> elem == chrome -> current)
			break;
		l = l -> next;
	}
    do{
        if (l != chrome -> list)
            fprintf(g, "%d", l -> elem -> id);
        l = l -> next;
        if (l -> elem != chrome -> current)
            fprintf(g, " ");
    }while (l -> elem != chrome -> current);
	fprintf(g,"\n%s\n", chrome -> current -> currentPage -> description);
}

void print_history(Browser chrome, int id, FILE *g){
    Tabs l = chrome -> list -> next;
	do{
		if (l -> elem -> id == id)
			break;
		l = l -> next;
	}while (l != chrome -> list);
    if (l == chrome -> list)
        eroare(g);
    else{
        Stack s = l -> elem -> forwardStack, s1 = NULL;
        while (s != NULL){
            push(&s1, s -> elem);
            s = s -> next;
        }
        while (s1 != NULL){
            fprintf(g, "%s\n", s1 -> elem -> url);
            pop(&s1);
        }
        fprintf(g, "%s\n", l -> elem -> currentPage -> url);
        s = l -> elem -> backwardStack;
        while (s != NULL){
            fprintf(g, "%s\n", s -> elem -> url);
            s = s -> next;
        }
    }
}

int main() {
	FILE *f = fopen("tema1.in", "r");
	FILE *g = fopen("tema1.out", "w");
	int nr_pag, nr_op, i, pg = 0, id_tab = 0;
	char op[20], s[500];
	fscanf(f, "%d", &nr_pag);
    fgetc(f);
	Page p = (Page)malloc((nr_pag + 1) * sizeof(page));
	p[0].id = 0;
	strcpy(p[0].url, "https://acs.pub.ro/");
	p[0].description = (char *)malloc(20 * sizeof(char));
	strcpy(p -> description, "Computer Science");
    for (i = 1; i <= nr_pag; i++){
		fscanf(f, "%d", &p[i].id);
        fgetc(f);
		fgets(p[i].url, 50, f);
        prelucrare(p[i].url);
        fgets(s, 500, f);
        p[i].description = (char *)malloc((strlen(s) + 1) * sizeof(char));
        strcpy(p[i].description, s);
	}
    Browser chrome = (Browser)malloc(sizeof(browser));
    init_browser(chrome, &p[0]);
	fscanf(f, "%d", &nr_op);
    fgetc(f);
	while (nr_op--){
		fgets(op, 20, f);
        prelucrare(op);
		if (!strcmp(op, "NEW_TAB"))
            new_tab(chrome, &p[0], ++id_tab);
		else if (!strcmp(op, "CLOSE"))
			close(chrome, g);
		else if (strstr(op, "OPEN"))
			open(chrome, Id(op), g);
		else if (!strcmp(op, "NEXT"))
			next(chrome);
		else if (!strcmp(op, "PREV"))
			prev(chrome);
		else if (strstr(op, "PAGE")){
            if (Id(op) > nr_pag)
                eroare(g);
            else
                pageid(chrome, &p[Id(op)]);
        }
		else if (!strcmp(op, "BACKWARD"))
			backward(chrome, g);
		else if (!strcmp(op, "FORWARD"))
			forward(chrome, g);
		else if (!strcmp(op, "PRINT")){
            print(chrome, g);
        }
		else
			print_history(chrome, Id_h(op), g);
	}
    for (i = 0; i <= nr_pag; i++)
		free(p[i].description);
    free(p);
    Tabs l = chrome -> list -> next;
    while (l != chrome -> list){
        Tab t = l -> elem;
        while (t -> backwardStack != NULL)
            pop(&(t -> backwardStack));
        while (t -> forwardStack != NULL)
            pop(&(t -> forwardStack));
        free(t);
        Tabs t1 = l;
        l = l -> next;
        free(t1);
    }
    free(chrome -> list);
    free(chrome);
    fclose(f);
    fclose(g);
	return 0;
}