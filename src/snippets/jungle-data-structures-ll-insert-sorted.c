int insertSortedLL(LinkedList *ll, int item);

void printList(LinkedList *ll);
void removeAllItems(LinkedList *ll);
ListNode *findNode(LinkedList *ll, int index);
int insertNode(LinkedList *ll, int index, int value);
int removeNode(LinkedList *ll, int index);


//////////////////////////// main() //////////////////////////////////////////////

int main()
{
	LinkedList ll;
	int c, i, j;
	c = 1;

	//Initialize the linked list 1 as an empty linked list
	ll.head = NULL;
	ll.size = 0;

	printf("1: Insert an integer to the sorted linked list:\n");
	printf("2: Print the index of the most recent input value:\n");
	printf("3: Print sorted linked list:\n");
	printf("0: Quit:");

	while (c != 0)
	{
		printf("\nPlease input your choice(1/2/3/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("Input an integer that you want to add to the linked list: ");
			scanf("%d", &i);
			j = insertSortedLL(&ll, i);
			printf("The resulting linked list is: ");
			printList(&ll);
			break;
		case 2:
			printf("The value %d was added at index %d\n", i, j);
			break;
		case 3:
			printf("The resulting sorted linked list is: ");
			printList(&ll);
			removeAllItems(&ll);
			break;
		case 0:
			removeAllItems(&ll);
			break;
		default:
			printf("Choice unknown;\n");
			break;
		}


	}
	return 0;
}
int insertSortedLL(LinkedList *ll, int item)
{
	int insertedIndex = 0;
	ListNode *current = ll->head;

	while (current != NULL && current->item < item)
	{
		insertedIndex++;
		current = current->next;
	}

	if (current != NULL && current->item == item)
	{
		return -1; // 이미 존재하는 경우
	}

	insertNode(ll, insertedIndex, item);
	// int result = insertNode(ll, insertedIndex, item);
	// if (result == 0)
	// {
	// 	// 삽입 성공 시, 삽입된 인덱스 반환
	// 	return insertedIndex;
	// }
	
	return insertedIndex;
}
