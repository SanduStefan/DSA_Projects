//Sandu Bogdan-Stefan - 311CC
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct satelit{
    int frecventa;
    char nume[1501];
}Satelit;

typedef struct nod{
    Satelit sat; //satelitul din nodul curent
    struct nod *st, *dr; //legaturiile cu fiii
}Nod;

typedef int (*CompF)(Nod *, Nod *); //formatul pentru functia de comparare pentru heap

typedef struct heap{
	int memorie, nrElem;
	Nod **v;
	CompF comp;
}Heap;

typedef struct queue{
    Nod *nod;
    struct queue *next;
}queue, *Queue;

Heap* InitHeap(int memorie, CompF comp){ //functia pentru initializarea heap-ului
    Heap *h = (Heap *)malloc(sizeof(Heap));
    if (h != NULL){ //verific daca a resusit alocarea de memorie
        h -> memorie = memorie; //initializez campurile
        h -> nrElem = 0;
        h -> comp = comp;
        h -> v = (Nod **)malloc(memorie * sizeof(Nod*));
        if (h -> v == NULL) //verific alocarea
            return NULL;
        return h; //returnez heap-ul
    }
    return NULL;
}

int minHeap(Nod *x, Nod *y){ //functia de comparare pt heap(min)
    if ((*x).sat.frecventa < (*y).sat.frecventa) //compar frecventele
        return 1;
    if ((*x).sat.frecventa == (*y).sat.frecventa &&
        strcmp((*x).sat.nume, (*y).sat.nume) < 0) //daca frecv sunt egale, compar numele lexicografic
        return 1;
    return 0;
}

void InsertHeap(Heap *h, Nod *elem){ //functia pt inserarea unui nou element in heap
    Nod *x;
    if (h -> nrElem == h -> memorie){ //verific daca mai am spatiu alocat
        h -> v = (Nod **)realloc(h -> v, h -> memorie * 2 * sizeof(Nod*));
        h -> memorie *= 2;//daca nu, dublez spatiul existent
    }
    h -> v[h -> nrElem++] = elem; //adaug elementul in vector
    int i = h -> nrElem - 1;
    while (h -> comp(h -> v[i], h -> v[(i - 1) / 2])){ //"reasez" elementele in heap(arbore binar de cautare)
        x = h -> v[(i - 1) / 2]; 
        h -> v[(i - 1) / 2] = h -> v[i];
        h -> v[i] = x;
        i = (i - 1) / 2;
    }
}

Nod* ExtractHeap(Heap *h){ //functia pentru extragerea primului nod din heap(frecventa minima)
    Nod *x;
    x = h -> v[h -> nrElem - 1]; 
    h -> v[h -> nrElem - 1] = h -> v[0];
    h -> v[0] = x;
    int i = 0, min;
    while (1){ //"reasez" numele in heap(arbore binar de cautare)
        min = i;
        if ((2 * i + 1) < h -> nrElem - 1 && h -> comp(h -> v[2 * i + 1], h -> v[i]))
            min = 2 * i + 1;
        if ((2 * i + 2) < h -> nrElem - 1 && h -> comp(h -> v[2 * i + 2], h -> v[min]))
            min = 2 * i + 2;
        if (min == i)
            break;
        x = h -> v[min]; 
        h -> v[min] = h -> v[i];
        h -> v[i] = x;
        i = min;
    }
    //returnez cel mai de "jos" element din arbore(minimul)
    return h -> v[--h -> nrElem];
}

void *newNode(Nod *nod, Nod *n1, Nod *n2){ //aici plasez datele in parintele nodurilor n1 si n2
    (*nod).sat.frecventa = (*n1).sat.frecventa + (*n2).sat.frecventa; //adun frecventele fiilor
    char s[1501];
    strcpy(s, (*n1).sat.nume);
    strcat(s, (*n2).sat.nume); //concatenez numele celor doi fii
    strcpy((*nod).sat.nume, s);
    (*nod).st = n1; //creez legaturile cu acestia(stiu ca n1 are frecvneta mai mica, adica este fiu stang)
    (*nod).dr = n2;
}

void printHeap(Heap *h){ //functie pentru afisarea elementelor din heap
    int i, niv = 0, nr = 0;
    for (i = 0; i < h -> nrElem; i++){
        printf("%d %s\n", h -> v[i] -> sat.frecventa, h -> v[i] -> sat.nume);
    }
}

void enqueue(Queue *head, Nod *nod){ //functia pentru adaugarea unui element intr-o coada(pentru BFS)
    Queue q = (Queue)malloc(sizeof(queue));
    q -> nod = nod;
    q -> next = NULL;
    if (*head != NULL){
        Queue t = *head;
        while (t -> next != NULL)
            t = t -> next;
        t -> next = q;
    }
    else
        *head = q;
}

Nod *dequeue(Queue *head){ //functia pentru eliminarea unui element dintr-o coada(pentru BFS)
    Queue s = *head;
    Nod *x = s -> nod;
    *head = (*head) -> next;
    free(s); //eliberez si memoria elementului
    return x;
}

int isEmpty_q(Queue q){ //verficare pentru coada vida
    if (q == NULL)
        return 1;
    return 0;
}

/*
void freeQueue(Queue *q){
    while (*q != NULL){
        Queue temp = *q;
        *q = (*q)->next;
        free(temp);
    }
}
*/

void afisareNod(Nod *rad, FILE *g){ //functie pentru afisarea datelor unui satelit de pe linie in formatul cerut
    fprintf(g, "%d-%s ", (*rad).sat.frecventa, (*rad).sat.nume);
}

void BFS(Nod *rad, FILE *g){ //functia pentru afisare a nodurilor din arbore pe niveluri
    //am folosit algoritmul de parcurgere pe latime pentru a afisa satelitii
    int i;
    Nod *nod = rad; //plecam din nodul radacina
    Queue q = NULL;
    enqueue(&q, nod); //adaugam radacina in coada
    Nod *bariera = NULL; //acesta va reprezenta un nod "fantoma", pentru a sta ca "bariera"
    //intre doua niveluri, un fel de "dummy"
    enqueue(&q, bariera); //adaugam bariera in coada(doar radacina se afla pe primul nivel)
    while (!isEmpty_q(q)){ //cat timp coada este nevida, parcurgem
        nod = dequeue(&q); //extragem primul element din coada
        if (nod == NULL){ //daca nodul curent este "bariera", trecem pe linia urmatoare la afisare(\n)
            fprintf(g, "\n");
            if (!isEmpty_q(q)) //am ajuns la finalul nivelului, iar toti fiii nodurilor au fost adaugati
                               //=> adaugam inca o bariera
                               //doar daca e nevida, ca sa nu avem ciclu infinit
                enqueue(&q, bariera);
        }
        else{
            afisareNod(nod, g); //afisez satelitul pe linie
            if (nod -> st != NULL){ //verific daca nodul curent este frunza
                enqueue(&q, nod -> st); //daca are fii, ii adaugam in coada
                enqueue(&q, nod -> dr);
            }
        }
    }
}

void decodificare(Nod *rad, char s[], FILE *g){ //functia pentru decodificarea sirului
    int curr = 0, len = strlen(s);
    Nod *nod = rad; //pornesc cautarea din radacina
    while (curr < len){ //cat timp nu epuizez caracterele din sir
        if (s[curr] == '1') //daca valoarea curenta e 1, cobor in dreapta in arbore
            nod = nod -> dr;
        else //daca valoarea curenta e 0, cobor in stanga in arbore
            nod = nod -> st;
        curr++; //trec la urmatorul caracter din codificare
        if (!nod -> st && !nod -> dr){ //daca nodul urmator este frunza, atunci afisez numele satelitului aferent
            fprintf(g,"%s ", nod -> sat.nume);
            nod = rad; //ne intoarcem sus, la radacina, pentru urmatoarea codificare
        }
    }
}

int strstr_pers(char *s, char *s1){ //functie auxiliara pentru cel de-al treilea si al patrulea task
    //scopul acestei functii este pentru a evita posibilele erori ce ar fi putut aparea 
    //in implementarea mea, intr-un exemplu de tipul: vreau sa ajung la S1 si verific daca
    //S2S11 ii este parinte, ceea ce este gresit, pentru ca acesta ii e parinte lui S11, nu S1
    //dar functia "strstr" l-ar fi gasit ca apartinand sirului, deci subarborelui, fapt eronat
    //practic, aceasta functie delimiteaza numele fiecarui satelit, verificand daca urmatorul
    //caracter dupa sirul cautat este cifra(ceea ce inseamna ca este o coincidenta S1 - S11)
    //sau litera, ceea ce inseamna ca satelitul cautat este in subarborele respectiv
    int i, x = strlen(s), y = strlen(s1), idx = 0;
    for (i = 0; i < x; i++){
        if (s[i] == s1[idx]){
            idx++;
            if (idx == y){ //am gasit sirul de caractere cautat in sirul mare
                if (s[i + 1] >= '0' && s[i + 1] <= '9')
                //daca e urmat de alte cifre, inseamna ca s-a produs o confuzie
                //spre exemplu: S11 il contine pe S1, dar nu inseamna ca S1 se afla in 
                //subarborele respectiv
                    idx = 0; //repornim cautarea
                else return 1;
            }
        }
        else
            idx = 0; //repornim cautarea
    }
    return 0;
}

void codificare(Nod *rad, char *s, char *cod, int *curr){ //functia pentru cerinta a 3-a unde returnam codificarile
    //pentru anumiti sateliti
    Nod *nod = rad; //plecam de la radacina
    int c;
    while (strcmp(nod -> sat.nume, s)){ //parcurg pana cand ajung in nodul cu satelitul cautat
        if (strstr_pers(nod -> st -> sat.nume, s)){
            //daca numele satelitului cautat se regaseste in numele fiului stang, inseamna ca acesta se afla in subarborele stang
            nod = nod -> st;
            cod[(*curr)++] = '0'; //adaug codificarea pentru stanga, 0
        }
        else{
            //daca numele satelitului cautat se regaseste in numele fiului drept, inseamna ca acesta se afla in subarborele drept
            nod = nod -> dr;
            cod[(*curr)++] = '1'; //adaug codificarea pentru dreapta, 1
        }
    }
}

void tata_comun(Nod *rad, char *s, char *s1, char *s2){ //functia pentru task-ul 4
    //aceasta functie returneaza cel mai de "jos" parinte comun a doua noduri
    Nod *nod = rad; //plecam tot din radacina, care e sigur parinte comun
    strcpy(s, nod -> sat.nume); //in s voi pastra numele celui mai de "jos" parinte
    while (1){
        //daca numele celor 2 sateliti se regasesc in numele satelitului curent, inseamna
        //ca acesta este un descendent al amandurora
        if (strstr_pers(nod -> st -> sat.nume, s1) &&
            strstr_pers(nod -> st -> sat.nume, s2)){ //"coboram" in subarborele stang
            nod = nod -> st;
            strcpy(s, nod -> sat.nume);
        }
        else if (strstr_pers(nod -> dr -> sat.nume, s1) &&
            strstr_pers(nod -> dr -> sat.nume, s2)){ //"coboram" in subarborele drept
            nod = nod -> dr;
            strcpy(s, nod -> sat.nume);
        }
        else break; //daca nu mai avem nicun stramos comun, inseamna ca l-am gasit deja si parasim bucla
    }
}

void freetree(Nod *rad){ //functie pentru eliberarea arborelui
    if (rad != NULL){
        freetree(rad -> st); //eliberam subarborii stang si drept
        freetree(rad -> dr);
        free(rad);
    }
}

void freeHeap(Heap **h){ //functie pentru eliberarea heap-ului
    free((*h) -> v);
    free(*h);
}

int main(int argc, char *argv[]){
    FILE *fin = fopen(argv[2], "r"),    //deschid fisierele
         *fout = fopen(argv[3], "w");
    int n, i;
    fscanf(fin,"%d", &n); //citesc numarul initial de sateliti
    Heap *h = NULL;
    h = InitHeap(n, minHeap); //initializez heap-ul(initial, cu n "elemente")
    for (i = 0; i < n; i++){ 
        Nod *nod = (Nod *)malloc(sizeof(Nod));//fiecare nod din arbore va contine 
                                                   //cate o structura de satelit si legaturile cu cei doi fii
        fscanf(fin,"%d %s", &nod -> sat.frecventa, nod -> sat.nume); //citesc datele satelitului
        (*nod).st = (*nod).dr = NULL; //initializez fiii nodului curent
        InsertHeap(h, nod); //adaug nodul curent la heap
    }
    Nod *n1, *n2;
    while (h -> nrElem > 1){
        //in n1 si n2 extrag primele doua noduri din heap, ale caror sateliti au cele mai mici frecvente
        n1 = ExtractHeap(h);
        n2 = ExtractHeap(h);
        Nod *nod = (Nod *)malloc(sizeof(Nod)); //creez nodul ce va fi adaugat, "tatal" lui n1 si n2
        newNode(nod, n1, n2); //aici "umplu" nodul cu date si creez legaturile cu fiii
        InsertHeap(h, nod); //adaug nodul nou obtinut la heap
    }
    Nod *rad = ExtractHeap(h); //extrag si ultimul element, radacina, care imi ofera acces la toate
    freeHeap(&h); //eliberez heap-ul, pentru ca nu il mai folosesc, acum ca am arborele
    if (!strcmp(argv[1], "-c1")) //verific daca trebuie sa rezolv prima cerinta
        BFS(rad, fout); //aplic un Breadth First Search pentru a afisa toate nodurile din arbore pe niveluri
    if (!strcmp(argv[1], "-c2")){ //verific daca trebuie sa rezolv a doua cerinta
        fscanf(fin, "%d", &n); //numarul de codificari
        fgetc(fin); //elimin '\n' din buffer
        char s[1001];
        while (n--){
            fgets(s, 1000, fin); //citesc codificarea
            s[strcspn(s, "\n")] = '\0'; //elimin '\n'-ul de la finalul codificarii
            decodificare(rad, s, fout); //decodific sirul
            fprintf(fout, "\n"); //trec pe linia urmatoare
        }
    }
    if (!strcmp(argv[1], "-c3")){ //verific daca trebuie sa rezolv a treia cerinta
        fscanf(fin, "%d", &n); //citesc numarul satelitilor
        fgetc(fin); //elimin '\n' din buffer
        char s[1501], cod[1001];
        int curr = 0; //indexul curent in codificare
        while (n--){
            fgets(s, 1500, fin); //citesc satelitul de codificat
            s[strcspn(s, "\n")] = '\0'; //elimin '\n'-ul de la finalul sirului
            codificare(rad, s, cod, &curr); //codific satelitul
        }
        cod[curr] = '\0'; //adaug terminator la finalul codificarii
        fprintf(fout,"%s", cod); //afisare codificare
    }
    if (!strcmp(argv[1], "-c4")){ //verific daca trebuie sa rezolv a patra cerinta
        fscanf(fin, "%d", &n); //citesc numarul satelitilor
        fgetc(fin); //elimin '\n' din buffer
        char s[1501], s1[1501], s2[1501];
        fgets(s1, 1501, fin); //citesc primul satelit
        s1[strcspn(s1, "\n")] = '\0'; //elimin '\n'
        fgets(s2, 1501, fin); //citesc al doilea satelit
        s2[strcspn(s2, "\n")] = '\0'; //elimin '\n'
        tata_comun(rad, s, s1, s2); //le gasesc parintele comun primilor 2
        strcpy(s1, s); //parintele devine acum primul satelit
        n -= 2;
        while (n--){
            fgets(s2, 1500, fin); //citesc satelitul curent
            s2[strcspn(s2, "\n")] = '\0'; //elimin '\n'
            tata_comun(rad, s, s1, s2); //gasesc parintele comun al parintelui tuturor celor anteriori si al celui curent
            strcpy(s1, s); //inlocuiesc parintele vechi cu cel curent
        }
        fprintf(fout,"%s", s); //afisez parintele comun
    }
    freetree(rad); //eliberez memoria de nodurile arborelui
    fclose(fin); //inchid cele doua fisiere
    fclose(fout);
    return 0;
}