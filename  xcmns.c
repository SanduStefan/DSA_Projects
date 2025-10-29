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