node_t *rbtree_insert(rbtree *t, const key_t key) {
  // 노드 생성
  node_t *node = (node_t *)calloc(1, sizeof(node_t));
  node->color = RBTREE_RED; // 처음 삽입시 색깔은 레드
  node->key = key;
  node->parent = node->left = node->right = t->nil;
  
  // 삽입할 위치 찾기(탐색)
  node_t *compare_node = t->root;
  node_t *parent_node = t->nil;
  
  while(compare_node != t->nil)
  {
    parent_node = compare_node;

    // 내려가면서 탐색
    if((node->key) < (compare_node->key))
    {
      compare_node = (compare_node->left);
    }
    else
    {
      compare_node = (compare_node->right);
    }
  }

  // 삽입 위치를 찾았으니, 링크
  node->parent = parent_node;
  if(parent_node == t->nil)
  {
    // 삽입할 위치가 루트 노드인 경우
    t->root = node;
  }
  else if((node->key) < (parent_node->key))
  {
    // 부모의 키값보다 작은 경우
    parent_node->left = node;
  }
  else
  {
    // 부모의 키값보다 큰 경우
    parent_node->right = node;
  }

  //fixup
  rbtree_insert_fixup(t, node);

  return t->root;
}
