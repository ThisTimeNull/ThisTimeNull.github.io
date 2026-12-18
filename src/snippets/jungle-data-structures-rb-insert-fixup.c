void rbtree_insert_fixup(rbtree *t, node_t *node)
{
  // insert때 fixup이 발생하는 경우 : "double red" 상황일 때
  while(node->parent != t->nil && (node->parent->color) == RBTREE_RED)
  {
    // 크게 부모노드가 그 부모의 왼쪽 자식인 경우 & 오른쪽 자식인 경우로 갈림
    if((node->parent) == (node->parent->parent->left))
    {
      // 우선 삼촌 노드 지정
      node_t *uncle_node = (node->parent->parent->right);

      // 1) 삼촌 노드 & 부모 노드 모두 RED
      if((uncle_node->color) == RBTREE_RED)
      {
        (node->parent->color) = RBTREE_BLACK;
        (node->parent->parent->color) = RBTREE_RED;
        (uncle_node->color) = RBTREE_BLACK;
        node = node->parent->parent; // 이후 발생할 double red 상황 대응을 위해 노드 위치 이동
      }
      else
      {
        // 삼촌 노드가 BLACK인 경우
        // 2) 현재 노드가 부모의 우측 자식노드라면
        if(node == (node->parent->right))
        {
          node = node->parent;
          rotate_left(t, node);
        }
        // 3) Double Red가 좌정렬된 경우
        (node->parent->color) = RBTREE_BLACK;
        (node->parent->parent->color) = RBTREE_RED;
        rotate_right(t, node->parent->parent);
      }
    }
    // 오른쪽 자식인 경우
    else
    {
      // 우선 삼촌 노드 지정
      node_t *uncle_node = (node->parent->parent->left);

      // 1) 삼촌 & 부모 노드 모두 빨강인 경우
      if((uncle_node->color) == RBTREE_RED)
      {
        uncle_node->color = RBTREE_BLACK;
        node->parent->color = RBTREE_BLACK;
        node->parent->parent->color = RBTREE_RED;
        node = node->parent->parent;
      }
      else
      {
        // 삼촌 노드가 검정인 경우
        // 2) 부모 노드의 왼쪽 노드에 해당하는 경우
        if(node == (node->parent->left))
        {
          node = node->parent;
          rotate_right(t, node);
        }
        
        // 3) Double Red가 우정렬된 경우
        (node->parent->color) = RBTREE_BLACK;
        (node->parent->parent->color) = RBTREE_RED;
        rotate_left(t, node->parent->parent);
      }
    }
  }

  // 루트 노드의 색은 항상 BLACK을 보장
  t->root->color = RBTREE_BLACK;
}
