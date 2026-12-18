int balanced(char *expression);

void push(Stack *s, int item);
int pop(Stack *s);
int peek(Stack *s);
int isEmptyStack(Stack *s);
void removeAllItemsFromStack(Stack *s);

void printList(LinkedList *ll);
void removeAllItems(LinkedList *ll);
ListNode * findNode(LinkedList *ll, int index);
int insertNode(LinkedList *ll, int index, int value);
int removeNode(LinkedList *ll, int index);

//////////////////////////// main() //////////////////////////////////////////////

int main()
{
	char ch, str[256];
	int c, i;
	c = 1;

	LinkedList ll;
	Stack s;

	// Initialize the linked list as an empty linked list
	ll.head = NULL;
	ll.size = 0;

	// Initalize the stack as an empty stack
	s.ll.head = NULL;
	s.ll.size = 0;

	printf("1: Enter a string:\n");
	printf("2: Check whether expressions comprised of the characters ()[]{} is balanced:\n");
	printf("0: Quit:\n");


	while (c != 0)
	{
		printf("Please input your choice(1/2/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("Enter expressions without spaces to check whether it is balanced or not: ");
			scanf("%s", str);
			break;
        case 2:
            if(!balanced(str))
                printf("not balanced!\n");
            else
                printf("balanced!\n");
			break;
		case 0:
			break;
		default:
			printf("Choice unknown;\n");
			break;
		}

	}

	return 0;
}
int balanced(char *expression)
{
	Stack s;
	s.ll.head = NULL;
	s.ll.size = 0;

	while (*expression != '\0')
	{
		if (*expression == '(' || *expression == '[' || *expression == '{')
		{
			push(&s, *expression);
		}
		else if (*expression == ')')
		{
			if (isEmptyStack(&s) || peek(&s) != '(')
			{
				return 0;
			}

			pop(&s);
		}
		else if (*expression == ']')
		{
			if (isEmptyStack(&s) || peek(&s) != '[')
			{
				return 0;
			}

			pop(&s);
		}
		else if (*expression == '}')
		{
			if (isEmptyStack(&s) || peek(&s) != '{')
			{
				return 0;
			}

			pop(&s);
		}

		expression++;
	}

	// 여전히 비어있지 않다면 균형이 안 맞는 것
	return isEmptyStack(&s) ? 1 : 0;
}
