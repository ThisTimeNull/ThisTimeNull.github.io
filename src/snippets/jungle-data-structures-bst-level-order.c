void levelOrderTraversal(BSTNode *node);

void insertBSTNode(BSTNode **node, int value);

BSTNode* dequeue(QueueNode **head, QueueNode **tail);
void enqueue(QueueNode **head, QueueNode **tail, BSTNode *node);
int isEmpty(QueueNode *head);
void removeAll(BSTNode **node);

///////////////////////////// main() /////////////////////////////////////////////

int main()
{
	int c, i;
	c = 1;

	//Initialize the Binary Search Tree as an empty Binary Search Tree
	BSTNode *root;
	root = NULL;

	printf("1: Insert an integer into the binary search tree;\n");
	printf("2: Print the level-order traversal of the binary search tree;\n");
	printf("0: Quit;\n");


	while (c != 0)
	{
		printf("Please input your choice(1/2/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("Input an integer that you want to insert into the Binary Search Tree: ");
			scanf("%d", &i);
			insertBSTNode(&root, i);
			break;
		case 2:
			printf("The resulting level-order traversal of the binary search tree is: ");
			levelOrderTraversal(root); // You need to code this function
			printf("\n");
			break;
		case 0:
			removeAll(&root);
			break;
		default:
			printf("Choice unknown;\n");
			break;
		}

	}

	return 0;
}
void levelOrderTraversal(BSTNode* root)
{
    Queue queue = { NULL, NULL };
	BSTNode *currentNode;

	if (root == NULL) return;

	enqueue(&queue.head, &queue.tail, root);
	while (!isEmpty(queue.head))
	{
		currentNode = dequeue(&queue.head, &queue.tail);

		printf("%d ", currentNode->item);
		if (currentNode->left != NULL)
		{
			enqueue(&queue.head, &queue.tail, currentNode->left);
		}
		if (currentNode->right != NULL)
		{
			enqueue(&queue.head, &queue.tail, currentNode->right);
		}
	}
}
