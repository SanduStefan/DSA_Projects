/*Sandu Bogdan-Stefan - 311CC*/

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

void prelucrare(char s[]) //functie pentru eliminarea de spatii in plus si newline la finalul linei
{    
    if (strchr(s, '\n')) { //pentru comparea comenzii('PRINT', 'PAGE', etc.)
        int i, car;
        for (i = 0; s[i] != '\n'; i++)
            if (s[i] != ' ')
                car = i;
        s[car + 1] = '\0';
    }
}

void eroare(FILE *g) //functia pentru eroarea la operatiunile interzise
{    
    fprintf(g, "403 Forbidden\n");
}

int Id(char s[]) //pentru instructiunile de tipul 'PAGE ID'
{
    int i, id = 0;
	for (i = 5; s[i] != '\0'; i++) //5 - nr de caractere din "PAGE "
		id = id * 10 + (s[i] - '0');
	return id;
}

int Id_h(char s[]) //pentru instructiunile de tipul 'PRINT HISTORY ID'
{
    int i, id = 0;
	for (i = 14; s[i] != '\0'; i++) //14 - nr de caractere din "PRINT HISTORY "
		id = id * 10 + (s[i] - '0');
	return id;
}

int verificare(Page p, int n, int id) //pentru determinarea daca id-ul paginii introduse exista in lista
{
    int i;
    for (i = 1; i <= n; i++)
        if (p[i].id == id)
            return i;
    return -1;
}

void push(Stack *head, Page p) //adaugam un nou element in "top-ul" stivei
{
    Stack s = (Stack)malloc(sizeof(stack));
    s -> elem = p;
    s -> next = *head;
    *head = s;
}

void pop(Stack *head) //eliminam "top-ul" stivei
{
    Stack s = *head;
    *head = (*head) -> next;
    free(s);
}

void init_browser(Browser chrome, Page p) //initializarea browserului
{    
    Tab t0 = (Tab)malloc(sizeof(tab));//tab-ul initial(0)
    t0 -> id = 0;
	t0 -> currentPage = p;
	t0 -> backwardStack = t0 -> forwardStack = NULL;
    chrome -> current = t0;
	Tabs t = (Tabs)malloc(sizeof(tabs));//initializare lista tab-uri(cu tab initial 0)
    chrome -> list = (Tabs)malloc(sizeof(tabs));
    t -> elem = t0;//tab 0
	t -> next = chrome -> list;
    t -> prev = chrome -> list;
    chrome -> list -> elem = NULL; //chrome -> list este santinela listei
	chrome -> list -> next = t;
    chrome -> list -> prev = t;
}

void new_tab(Browser chrome, Page p, int id) //adaugam un nou tab la lista de tab-uri
{	
    Tab t = (Tab)malloc(sizeof(tab)); //initializare tab
	t -> currentPage = p;
	t -> backwardStack = t -> forwardStack = NULL;
	Tabs l = chrome -> list -> prev, nou = (Tabs)malloc(sizeof(tabs));
	nou -> elem = t; //initializare element
    nou -> elem -> id = id;
	nou -> next = chrome -> list; //adaugare la lista de tab-uri
	nou -> prev = l;
	l -> next = nou;
    chrome -> list -> prev = nou;
    chrome -> current = nou -> elem;
}

void close(Browser chrome, FILE *g) //stergem tab-ul curent din lista
{
    Tabs l = chrome -> list -> next; //incepem cautarea cu primul tab din lista
    if (chrome -> current == l -> elem) //verificam sa nu stergem santinela
        eroare(g);
    else{
        l = l -> next;
	    do{
		    if (l -> elem == chrome -> current) //cautam tab-ul curent
			    break;
		    l = l -> next;
	    }while (l != chrome -> list);
	    chrome -> current = l -> prev -> elem;
	    l -> prev -> next = l -> next;
        l -> next -> prev = l -> prev;
        while (l -> elem -> backwardStack != NULL) //dezalocam stivele elementului curent(tab) 
            pop(&(l->elem->backwardStack));
        while (l -> elem -> forwardStack != NULL)
            pop(&(l->elem->forwardStack));
        free(l->elem); //dezalocam tab-ul in sine
	    free(l); //dezalocam elementul din lista corespunzator tab-ului
    }
}

void open(Browser chrome, int id, FILE *g) //deschidem tab-ul cu id-ul cerut - devine curent
{
    Tabs l = chrome -> list -> next;
	do {
		if (l -> elem -> id == id) {
			chrome -> current = l -> elem;
			break;
		}
		l = l -> next;
	}while (l != chrome -> list);
    if (l == chrome -> list) //verificam sa nu fie santinela = tab-ul cautat nu exista
        eroare(g);
}

void next(Browser chrome) //urmatorul tab devine cel curent
{
    Tabs l = chrome -> list -> next;
	do {
		if (l -> elem == chrome -> current) {
            if (l -> next == chrome -> list) //daca urmatorul tab este santinela, o sarim si trecem la urmatorul(primul)
                l = l -> next;
			chrome -> current = l -> next -> elem;
			break;
		}
		l = l -> next;
	}while (l != chrome -> list -> next); //cautam pana ajungem din nou la primul element(tab) al listei
}

void prev(Browser chrome) //anteriorul tab devine cel curent
{	
    Tabs l = chrome -> list -> next;
	do {
		if (l -> elem == chrome -> current) { //daca anteriorul tab e santinela, o sarim si trecem la ultimul element(tab) al listei
            if (l -> prev == chrome -> list)
                l = l -> prev;
			chrome -> current = l -> prev -> elem;
			break;
		}
		l = l -> next;
	}while (l != chrome -> list -> next);
}

void pageid(Browser chrome, Page p) //deschidem pagina cu id-ul cerut in tab-ul curent
{
	push(&(chrome -> current -> backwardStack), chrome -> current -> currentPage); //adaugam elementul curent la stiva backward
    chrome -> current -> currentPage = p; //actualizam pagina curenta
    while (chrome -> current -> forwardStack != NULL) //dezalocam stiva forward
        pop(&(chrome -> current -> forwardStack));
}

void backward(Browser chrome, FILE *g) //prima pagina deschisa anterior paginii curente devine din nou cea curenta
{
    if (chrome -> current -> backwardStack == NULL) //nu mai avem ce sa extragem din backward => eroare
        eroare(g);
    else {
        push(&(chrome -> current -> forwardStack), chrome -> current -> currentPage); //pagina curenta -> forward
        chrome -> current -> currentPage = chrome -> current -> backwardStack -> elem; //actualizam pagina curenta
        pop(&(chrome -> current -> backwardStack)); //scoatem pagina din "varf"
    }
}

void forward(Browser chrome, FILE *g) //prima pagina deschisa ulterior paginii curente devine din nou cea curenta
{
    if (chrome -> current -> forwardStack == NULL) //nu mai avem ce sa extragem din forward => eroare
        eroare(g);
    else {
        push(&(chrome -> current -> backwardStack), chrome -> current -> currentPage); //pagina curenta -> backward
        chrome -> current -> currentPage = chrome -> current -> forwardStack -> elem; //actualizam pagina curenta
        pop(&(chrome -> current -> forwardStack)); //scoatem pagina din "varf"
    }
}

void print(Browser chrome, FILE *g) //functia de afisare a listei de tab-uri
{
    Tabs l = chrome -> list -> next;
	while (l != chrome -> list) { //cautam in lista tab-ul curent, de la care incepe afisarea
		if (l -> elem == chrome -> current)
			break;
		l = l -> next;
	}
    do {
        if (l != chrome -> list)
            fprintf(g, "%d ", l -> elem -> id); //afisam id-ul tab-ului "vizitat"
        l = l -> next;
    }while (l -> elem != chrome -> current);
	fprintf(g,"\n%s", chrome -> current -> currentPage -> description); //afisam descrierea paginii din tab-ul curent
}

void print_history(Browser chrome, int id, FILE *g) //istoricul paginilor active din tab-ul cu id-ul cautat
{
    Tabs l = chrome -> list -> next;
	do { //cautam tab-ul
		if (l -> elem -> id == id)
			break;
		l = l -> next;
	}while (l != chrome -> list);
    if (l == chrome -> list) //nu gasim tab-ul => eroare
        eroare(g);
    else {
        Stack s = l -> elem -> forwardStack, s1 = NULL;
        while (s != NULL) { //cream un stack intermediar, pentru a afisa valorile din forward stack in ordinea ceruta(inversa)
            push(&s1, s -> elem);
            s = s -> next;
        }
        while (s1 != NULL) { //afisarea in ordine inversa + golire stiva
            fprintf(g, "%s\n", s1 -> elem -> url);
            pop(&s1);
        }
        fprintf(g, "%s\n", l -> elem -> currentPage -> url);
        s = l -> elem -> backwardStack;
        while (s != NULL) { //afisam backward stack-ul in ordine normala(top -> bottom)
            fprintf(g, "%s\n", s -> elem -> url);
            s = s -> next;
        }
    }
}

int main() 
{
	FILE *f = fopen("tema1.in", "r");
	FILE *g = fopen("tema1.out", "w");
	int nr_pag, nr_op, i, pg = 0, id_tab = 0;
	char op[20], s[500];
	fscanf(f, "%d", &nr_pag);
    fgetc(f); //"sarim" '\n'-ul de la finalul liniei
	Page p = (Page)malloc((nr_pag + 1) * sizeof(page)); //initializare vector pagini
	p[0].id = 0; //pe pozitia 0 vom avea pagina default, deschisa in fiecare tab nou
	strcpy(p[0].url, "https://acs.pub.ro/");
	p[0].description = (char *)malloc(20 * sizeof(char));
	strcpy(p -> description, "Computer Science\n");
    for (i = 1; i <= nr_pag; i++) { //citim lista cu pagini
		fscanf(f, "%d", &p[i].id);
        fgetc(f); //"sarim" '\n'-ul de la finalul liniei 
		fgets(p[i].url, 50, f);
        prelucrare(p[i].url); //stergem '\n'-ul de la finalul url-ului
        fgets(s, 500, f); //nu am mai facut "fgetc", deoarece fgets citeste si '\n'-ul de la final
        p[i].description = (char *)malloc((strlen(s) + 1) * sizeof(char));
        strcpy(p[i].description, s);
	}
    Browser chrome = (Browser)malloc(sizeof(browser));
    init_browser(chrome, &p[0]); //initializam browser-ul
	fscanf(f, "%d", &nr_op);
    fgetc(f); //"sarim" '\n'-ul de la finalul liniei 
	while (nr_op--) {
		fgets(op, 20, f);
        prelucrare(op); //stergem trailing backspaces(pentru ca "strcpy" sa functioneze) si '\n'
		if (!strcmp(op, "NEW_TAB")) //identificam operatia ceruta
            new_tab(chrome, &p[0], ++id_tab); //vedem al catelea tab intrdous este pertotal(prin incrementarea id_tab)
		else if (!strcmp(op, "CLOSE"))
			close(chrome, g);
		else if (strstr(op, "OPEN")) //verificam daca apare "OPEN" in nume, nestiind id-ul introdus
			open(chrome, Id(op), g);
		else if (!strcmp(op, "NEXT"))
			next(chrome);
		else if (!strcmp(op, "PREV"))
			prev(chrome);
		else if (strstr(op, "PAGE")) { //verificam daca apare "PAGE" in nume, nestiind id-ul introdus
            int v = verificare(p, nr_pag, Id(op)); //verificam existenta paginii in lista
            if (v == -1)
                eroare(g);
            else
                pageid(chrome, &p[v]);
        }
		else if (!strcmp(op, "BACKWARD"))
			backward(chrome, g);
		else if (!strcmp(op, "FORWARD"))
			forward(chrome, g);
		else if (!strcmp(op, "PRINT")) 
            print(chrome, g);
		else //daca sirul nu este "PRINT", dar apare "PRINT", atunci operatia este "PRINT HISTORY"
			print_history(chrome, Id_h(op), g);
	}
    //sectiunea pentru dezalocarea memoriei
    for (i = 0; i <= nr_pag; i++)
		free(p[i].description); //eliberam fragmentul de descrierea a fiecarei pagini
    free(p); //eliminam vectorul de pagini in sine
    Tabs l = chrome -> list -> next;
    while (l != chrome -> list) {
        Tab t = l -> elem;
        while (t -> backwardStack != NULL) //eliminam toate tab-urile ramase in lista
            pop(&(t -> backwardStack)); //mai intai stack-urile, apoi tab-ul in sine, pagina curenta fiind deja eliberata mai sus
        while (t -> forwardStack != NULL)
            pop(&(t -> forwardStack));
        free(t); //elimina tab-ul
        Tabs t1 = l;
        l = l -> next;
        free(t1); //eliminam elementul din lista unde a fost plasat tab-ul
    }
    free(chrome -> list); //eliminam santinela listei de tab-uri
    free(chrome); //eliminam browser-ul
    fclose(f); //inchidem fisierele
    fclose(g);
	return 0;
}