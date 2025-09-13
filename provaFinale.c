#include <stdio.h>
#include <stdlib.h>         
#include <string.h>   

#define SLOT 32

//dichiarazione delle strutture
struct macchina{               //serve per la lista di auto presenti in una stazione
    int autonomia;      
    struct macchina* next;     
};

struct hash_table{          //le operazioni sulle macchine sono insert search and delate, 
    struct macchina* v[SLOT];           //uso quindi una tabella hash per abbassarne la complessità
};

struct nodo{               //questa serve perchè definisce la lista delle stazioni raggiungibili
    int dist;                       //è la chiave nella tabella hash
    struct stazione *key;
    struct nodo* next;
};

struct stazione{            //è la struct che definisce una singola stazione
    int dist;                       //è la chiave
    int count;
    int index;
    struct stazione* order;
    int n_auto;                     //indica il numero delle auto
    int max_dist_auto;              //indica la massima autonomia
    struct hash_table* parco;       //è la tabella di hash che contine tutte le auto
    struct nodo* ragg;              //stazioni raggiungibili in ordine
    struct stazione* next;          //la prossima stazione che si incontra
    struct stazione* prec;          //la stazione precedente
};

struct queue{
    struct stazione* key;
    struct queue* last;
    struct queue* next;
};

struct pila_struttura{
    struct stazione* key;
    struct pila_struttura* prec;
};

typedef struct macchina* cat;           //serve per dichiarare il puntatore per la lista delle auto
typedef struct stazione* staz;      //serve per creare il puntatore alla prima stazione
typedef char* string;
typedef struct hash_table* hash_t;  //punta alla struttura "tabella di hash"
typedef struct nodo* lista;
typedef struct queue* coda;
typedef struct pila_struttura* pila;

//dichiarazione dei prototipi delle funzioni principali
int inserisci_stazione(staz *st);
void demolisci_stazione(staz *st);
void inserisci_auto(staz st);
void rottama_auto(staz st);
void pianifica_percorso(staz st_p); //trova il percorso minimo e migliore* dalla stazione stp alla stazione sta       

//prototipi funzioni ausiliarie
void insert_hash(int hf, int i, hash_t t); //inserisce un valore i con rispettiva fh(i)=fh nella tabella puntata da t
int cerca_max(hash_t t);    //cerca il massimo nella tabella puntata da t che per costruzione è nell'array
int hash_search(hash_t t, int a);  //cerca se c'è il valore 'auto' nella stazione st e se c'è lo cancella
int scegli_fun(char *s);    //sceglie la funzione da chiamare
void inserisci_lista_stazioni(staz st, staz *st0, int key);    //inserisce la stazione creata nella lista 
void completa(staz st);   //completa la stazione con la tabella hash di auto e l'auto con autonomia massima 
void gestisci_grafo(staz st, staz new);   //completa la stazione con le destinazioni raggiungibili e completa le dest. ragg. delle altre con l'eventuale stazione appena inserita.
void raggiungi(staz st, staz new);       // serve per capire se la stazione st è raggiungibile da new
void togli_ragg(staz st); //sistema il grafo dopo un abbassamento del max
void togli(staz st, lista l);   //data una stazione ne rimuove una che non è piu raggiungibile
void aggiungi_ragg(staz st0, staz st, int a);

coda enqueue(coda q, staz st);
staz dequeue(coda *q);
pila impila(pila p, staz st);
staz spila(pila *p);

void pulisci(staz st);   //repristina gli indici di infinito
void stampa_percorso(staz st,int key_a);    //stampa il percorso leggendo i precedenti, impilandoli, spilandoli con una stampa

//main function ....................................................................................................
int main()
{
    string s=malloc(20*sizeof(char)); 
    int k;
    staz station=NULL;      //andrà passato l'indirizzo altrimenti punterà sempre a NULL.

    scanf("%s",s);
    
    while(1)     //scorre il file a righe fino a che non se ne è letto tutto il contenuto
    {
        k=scegli_fun(s);

        if(k==1)
            inserisci_stazione(&station);
        if(k==2)
            demolisci_stazione(&station);
        if(k==3)
            inserisci_auto(station);
        if(k==4)
            rottama_auto(station);
        if(k==5)
            pianifica_percorso(station);
        if(k==6)
            break;

        scanf("%s",s);
    }
    return 0;
}
//--------------------------------------------------------------------------------------------------------------------------
//other functions 
int inserisci_stazione(staz *st)
{   
    int key;
    scanf("%d",&key);
    staz st1=(*st);

    if((*st) == NULL) //se il grafo è vuoto
    {
        (*st)=calloc(1,sizeof(struct stazione));
        st1=*st;
        st1->dist=key;
        st1->prec=NULL;
        st1->next=NULL;
        completa(st1);
        printf("aggiunta\n");
        return 1;
        
    }
    else    //se st!=NULL devo accertarmi che la stazione non esista
    {
        while(st1 != NULL)
        {
            if(st1->dist==key)    
            {
                printf("non aggiunta\n");
                return 0;
            }
            if(st1->dist > key || st1->next==NULL)
                break;
            st1=st1->next;
        }
        //se arrivo a questo punto vuol dire che la stazione non è presente
        inserisci_lista_stazioni(st1, st, key);
        
        printf("aggiunta\n");
        return 1;
    }
}

void demolisci_stazione(staz *s)
{
    int key;
    lista l = NULL;
    lista l1=NULL;
    staz s0=*s;
    staz st=*s;
    int var=0;

    scanf("%d",&key);
    
    if(st->dist == key && st->next !=NULL)
    {
        (*s)=(*s)->next;
        free(s0);
        printf("demolita\n");
    }
    else if(st->dist == key && st->next == NULL)
    {
        free(*s);
        *s=NULL;
        printf("demolita\n");
    }
    else
    {
        while(st != NULL)
        {
            l = st->ragg;

            if(l->dist==key)
            {
                st->ragg=l->next;
                free(l);
            }
            else
            {
                while(l!=NULL)
                {
                    if(l->next != NULL && (l->next)->dist==key)
                    {
                        l1=l->next;
                        l->next=l1->next;
                        free(l1);
                        break;
                    }
                    l=l->next;
                }
            }

            //c'è da raccordare il prec con il succ
            if(st->dist == key)
            {
                st=st->next;

            }
            else if(st->next != NULL && (st->next)->dist==key)
            {
                s0=st->next;     //s andrà eliminata
                st->next=s0->next;
                (st->next)->prec = st;
                free(s0);
                var=1;
            }
            st=st->next;
        }

        if(var=0)
            printf("non demolita\n");
        else
            printf("demolita\n");
    }
}

void inserisci_auto(staz st)
{
    staz st0= st;
    int key;
    scanf("%d",&key);
    int aut=0;
    int aut_prec=0;
    scanf("%d",&aut);
    int hf = aut % SLOT;

    while(st != NULL)                                   //ciclo con stampe: ok
    {
        if(st->dist == key && st->n_auto < 512) //posso inserire
        {
            st->n_auto+=1;
            insert_hash(hf, aut, st->parco);
            
            if(st->max_dist_auto < aut)
            {
                aut_prec = st->max_dist_auto;
                st->max_dist_auto = aut;
                //vanno ricontrollate le raggiungibilità
                aggiungi_ragg(st0, st, aut_prec);   //nota che solo a partire da st si potranno raggiungere nuovi posti le altre rimangono invariate
            }
            printf("aggiunta\n");
            break;
        }
        st=st->next;
    }

    if(st==NULL)
        printf("non aggiunta\n");
}

void rottama_auto(staz st)
{ 
    staz st0 = st;
    int key;
    scanf("%d",&key);
    int aut=0; 
    scanf("%d",&aut);
    int var=0;

    while(st != NULL)
    {
        if(st->dist == key)
            break;
        st= st->next;
    }
    //st == key o st == NULL
    if(st == NULL)
        {
            printf("non rottamata1\n");
        }
    else
    {   
        var = hash_search(st->parco, aut);
        if(var == 1)
            printf("rottamata\n");
        else
            printf("non rottamata\n");

        if(aut == st->max_dist_auto)        //in questo caso aut è gia il massimo precedente
        {
            st->max_dist_auto = cerca_max(st->parco);
            if(aut != st->max_dist_auto)    //evito una chiamata in più.
                togli_ragg(st);
        }
    }
}
void pianifica_percorso(staz st)    //passo "l'inizio" del grafo!!!!
{
    int key_p, key_a;
    int trovato = 0;
    staz st0 = st;
    scanf("%d",&key_p);    //leggo le due distanze che sono di fatto la chiave per la stazione.
    scanf("%d",&key_a);
    while(st != NULL)
    {
        if(st->dist == key_p)
                break;
        st=st->next;
    }
    //a questo punto st==st_p
    if(st == NULL)
        printf("nessun percorso\n");
    else if(st->dist == key_p && key_p == key_a)
        printf("%d\n", key_p);
    else   
    {
        //qui ci sta l'algoritmo di ricerca del percorso
        staz u=NULL;
        coda q=NULL;
        staz v=NULL;
        lista l=NULL; 
        q=enqueue(q,st);
        while(q != NULL)
        {
            u = dequeue(&q);
            l = u->ragg;
            while(l != NULL)
            {
                v = l->key;
                if(v->index == 1)
                {
                    v->count = u->count + 1;
                    v->index = 0;
                    v->order = u;
                    if(v->dist == key_a)
                    {
                        trovato=1;
                    }
                    q = enqueue(q,v);
                    l=l->next;
                    continue;
                }

                if(u->count + 1 < v->count)
                {
                    v->count = u->count + 1;
                    v->prec = u;
                    if(v-> dist == key_a)
                    {
                        trovato =1;
                    }
                    q = enqueue(q, v);
                    l=l->next;
                    continue;
                }

                if(u->count + 1 == v->count && u->dist <= (v->order)->dist)
                {
                    v->order = u;
                    if(v->dist == key_a)
                    {    
                        trovato = 1;
                    }
                    q = enqueue(q, v);
                    l=l->next;
                }
            }
            //a questo punto ho visitato tutti i nodi a distanza x, se ho trovato key_a mi fermo.
            if(trovato)
                break;
        }
        if(trovato)
            stampa_percorso(st0, key_a);
        else
            printf("nessun percorso\n");
    }
    pulisci(st0);

}

//prototipi funzioni ausiliarie
void insert_hash(int hf, int i, hash_t t)
{   
    cat a=calloc(1,sizeof(struct macchina));     //alloca lo spazio per inserire l'auto con i relativi dati
    cat p=NULL;

    //devo calcolare la cella dove metterla, se è NULL, allora metto la macchina
    if(t->v[hf]==NULL)
    {
        t->v[hf]=a;
        a->autonomia=i;
        a->next = NULL;
    }
    else
    {
        p=t->v[hf];

        if(p->autonomia > i)
        {
            while(p->autonomia > i)    //le tengo ordinate dalla piu grande alla piu piccola.
            {
                if(p->next==NULL || (p->next)->autonomia < i)
                    break;
                p= p->next;
            }
            //il nodo su cui sono ha come succ. un nodo con autonomia minore di auto
        
            a->next=p->next;
            p->next=a;
            a->autonomia=i;
        }
        else    //viene messo al primo posto, bisogna fare uno swapp: è un inserisci in testa
        {
            t->v[hf]=a;
            a->next=p;
            a->autonomia=i;
            
        }
    }
        
}

int hash_search(hash_t t, int a) //restituisce 1 se è presente, 0 altrimenti.
{
    int hf= a % SLOT;
    cat c = t->v[hf];

    if(c->autonomia == a)     //nel caso sia il primo elemento
    {
        t->v[hf] = c->next;
        free(c);
        return 1;
    }
    else
    {
        while(c != NULL)
        {
            if(c->next != NULL && (c->next)->autonomia == a) //l'auto next va rimossa
            {
                cat c1=c->next;
                c->next=c1->next;
                free(c1);
                return 1;
            }
        }
    }
    return 0;
}

int cerca_max(hash_t t)
{
    cat c = t->v[0];
    int max = c->autonomia;
    
    for(int i=0; i< SLOT; i++)
    {
        if(t->v[i] !=NULL)
        {
            c = t->v[i];
            if(c->autonomia > max)
                max= c->autonomia;
        }
    }

    return max;
}

int scegli_fun(char *s)
{
    string d1="aggiungi-stazione";
    string d2="demolisci-stazione";
    string d3="aggiungi-auto";
    string d4="rottama-auto";
    string d5="pianifica-percorso";

    if(strcmp(s,d1)==0)
        return 1;
    if(strcmp(s,d2)==0)
        return 2;
    if(strcmp(s,d3)==0)
        return 3;
    if(strcmp(s,d4)==0)
        return 4;
    if(strcmp(s,d5)==0)
        return 5;
    else    //leggo qualcosa di weirdo il programma termina
        return 6;
}

void inserisci_lista_stazioni(staz st, staz *st0, int key)     //chiami questa quando c'è da inserire una nuova stazione nella lista. st=stazione successiva, st0 prima stazione ...
{
    staz new = calloc(1, sizeof(struct stazione));
    if(st->dist > key) //se mi ero fermato ad una stazione con chiave maggiore inserisco la nuova prima di st
    {
        if(st->prec == NULL)
        {
            staz s1=*st0;
            *st0 = new;
            new->prec= NULL;
            new->next=s1;
            s1->prec=new;
            new->dist=key;
        }
        
        else
        {   staz pred=st->prec;
            pred->next=new;
            new->prec=pred;
            new->next=st;
            st->prec=new;
            new->dist=key;
        }
    }
    else if(st->next == NULL)   //se mi ero fermato per un NULL la aggiungo in coda a tutte
    {
        st->next = new;
        new->next = NULL;
        new-> prec = st;
    }
    
    completa(new);

    gestisci_grafo(*st0, new);
}

void completa(staz st)   //completa la stazione con la tabella hash di auto e l'auto con autonomia massima 
{   
    int num_auto; //numero di auto
    int a; //contine l'autonomia della macchina letta
    int hf; //contiene il valore di hash_function()
    int j=0;

    st->count=0;
    st->index=1;

    scanf("%d",&num_auto);
    st->n_auto=num_auto;

    //bisogna allocare spazio per la tabella hash
    hash_t t=calloc(1,sizeof(struct hash_table));
    while(j<SLOT)   //inizializzo la tabella di hash
    {
        t->v[j]=NULL;
        j++;
    }
    st->parco=t;
    st-> ragg = NULL;   //le raggiungibili le matto a NULL, verranno gestite dopo
    st->max_dist_auto=0;
    st->order= NULL;

    for(int i=1; i<=num_auto; i++)
    {
        scanf("%d", &a);

        if(st->max_dist_auto < a)    //setta il massimo
            st->max_dist_auto=a;

        hf= a % SLOT;
        insert_hash(hf, a, st->parco);
    }
}

void gestisci_grafo(staz st, staz new)   //completa la stazione con le destinazioni raggiungibili e completa le dest. ragg. delle altre con l'eventuale stazione appena inserita.
{
    //st è il puntatore al primo elemento della prima lista del grafo
    int d=0;

    while(st != NULL)       //si possono mettere dei continue per migliorare l'efficienza alle costanti
    {   
        d=st->dist - new->dist;
        
        if(d>0 && st->max_dist_auto > d)
            raggiungi(st, new);     //rende visibile il collegamento st-->new
        if(d>0 && new->max_dist_auto > d)
            raggiungi(new, st);     //new-->st
        if(d<0 && st->max_dist_auto > (-d))
            raggiungi(st, new);     //st-->new
        if(d<0 && new->max_dist_auto > (-d))   
            raggiungi(new, st);     //new-->st

        st=st->next;      
    }
}

void raggiungi(staz st, staz new)   //aggiunge la stazione new alle raggiungibili di st
{
    lista l = calloc(1,sizeof(struct nodo));
    l->key = new;
    l->dist = new->dist;
    l->next = st->ragg;
    st->ragg = l;
}

void togli_ragg(staz st) 
{
    //devo eliminare le stazioni non piu raggiungibili
    int d=0;
    int d0= st-> dist;
    lista l= st->ragg;

    while(l != NULL)
    {
        d=l->dist - d0;
        if(d>0 && st->max_dist_auto < d)
        {
            togli(st, l);
            break;
        }

        if(d<0 && st->max_dist_auto <(-d))
        {
            togli(st,l);
            break;
        }

        l=l->next;
    }
}

void togli(staz st, lista l)
{
    lista s=st->ragg;
    if(s == l)
    {
        st->ragg = l->next;
        free(l);
    }
    else
    {
        while(s->next == l)
            s=s->next;
        //s->next==l
        s->next = l->next;
        free(l);
    }
}
//simile a gestisci grafo
void aggiungi_ragg(staz st0, staz st, int a)  //st0 è la prima stazione, st è la stazione da sistemare, auto è l'autonomia prec.
{
    int d=0;
    int distanza = st->dist;
    int autonomia = st->max_dist_auto;
    while(st0 != NULL)
    {
        d= st0->dist - distanza;
        if(d>0 && d > a && d <= autonomia)
        {
            raggiungi(st, st0); //posso utilizzare la funzione raggiungi
        }
        else if(d<0 && (0-d) > a && (0-d) <= autonomia)
        {
            raggiungi(st, st0);
        }
        st0=st0->next;
    }
}

coda enqueue(coda q, staz st)
{
    if(q==NULL)
    {
        q=calloc(1,sizeof(struct queue));
        q->next=NULL;
        q->last=q;
        q->key=st;
        return q;
    }
    else
    {
        coda q1 = calloc(1,sizeof(struct queue));
        coda q2=q->last;
        q2->next=q1;
        q1->next=NULL;
        q1->key=st;
        q->last=q1;
        return q;
    }
}

staz dequeue(coda *q)    //riceve la testa di una cosa
{
    coda q0=*q;
    staz st=q0->key;
    coda q1=q0;
    *q=(*q)->next;
    free(q1);
    return st;
}

pila impila(pila p, staz st)
{
    if(p==NULL)
    {
        p=calloc(1,sizeof(struct pila_struttura));
        p->prec=NULL;
        p->key=st;
        return p;
    }
    else
    {
        pila p1=calloc(1,sizeof(struct pila_struttura));
        p1->prec=p1;
        p1->key=st;
        return p1;
    }
}

staz spila(pila *p)
{  
    pila p0=*p;
    staz st=p0->key;
    pila p1= p0;
    *p=(*p)->prec;
    free(p1);
    return st;
}

void pulisci(staz st)  //prende l'inizio del grafo e repristina  index=1 ad ogni nodo.
{
    while(st != NULL)
    {
        st->index = 1;
        st=st->next;
    }
}

void stampa_percorso(staz st, int key_a) //un'idea banale è trasformare la coda i una pila e stampare tutti gli elementi spilando O(n^2).
{
    staz u=NULL;
    pila p=NULL;
    while(st->dist != key_a)
        st = st->next;
    //st->dist = key_a
    while(st->order!=NULL)
    {
        p=impila(p,st);
        st=st->order;
    }
    printf("%d ",st->dist);
    while(p != NULL)
    {
        u=spila(&p);
        if(p!=NULL)
            printf("%d ",u->dist);
        else
            printf("%d\n",u->dist);
    }
}