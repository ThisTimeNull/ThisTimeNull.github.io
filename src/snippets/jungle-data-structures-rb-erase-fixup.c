void rbtree_erase_fixup(rbtree *t, node_t *x)
{
  // 블랙노드가 지워진 경우에 대한 fixup이니까
  while(x != t->root && x->color == RBTREE_BLACK)
  {
    // 대체 노드가 부모의 왼쪽 자식 노드인 경우
    if(x == x->parent->left)
    {
      node_t *sibling_node = x->parent->right;

      // 1) 형제 노드가 RED인 경우
      if(sibling_node->color == RBTREE_RED)
      {
        x->parent->color = RBTREE_RED;
        sibling_node->color = RBTREE_BLACK;
        rotate_left(t, sibling_node->parent);
        sibling_node = x->parent->right;
      }

      // 형제 노드가 BLACK인 경우만 존재
      // 2) 형제 노드의 두 자식 모두 BLACK인 경우
      if(((sibling_node->left->color) == RBTREE_BLACK) && ((sibling_node->right->color) == RBTREE_BLACK))
      {
        sibling_node->color = RBTREE_RED;
        x = x->parent;
      }
      else
      {
        // 자식 노드 둘 중 하나만 RED인 경우
        // 3) 형제 노드의 왼쪽 자식이 RED인 경우 -> 회전을 통해 우정렬 필요
        if((sibling_node->left->color) == RBTREE_RED)
        {
          sibling_node->color = RBTREE_RED;
          sibling_node->left->color = RBTREE_BLACK;
          rotate_right(t, sibling_node);
          sibling_node = x->parent->right;
        }
        // 4) 형제 노드의 오른쪽 자식이 RED인 경우
        sibling_node->color = x->parent->color;
        x->parent->color = RBTREE_BLACK;
        sibling_node->right->color = RBTREE_BLACK;
        rotate_left(t, x->parent);
        x = t->root; // while문 종료
      }
    }
    // 대체 노드가 부모의 오른쪽 노드인 경우
    else
    {
      node_t *sibling_node = x->parent->left;

      // 1) 형제 노드가 RED인 경우
      if(sibling_node->color == RBTREE_RED)
      {
        x->parent->color = RBTREE_RED;
        sibling_node->color = RBTREE_BLACK;
        rotate_right(t, x->parent);
        sibling_node = x->parent->left;
      }

      // 2) 형제, 형제의 두 자식 노드 모두 BLACK인 경우
      if(((sibling_node->left->color) == RBTREE_BLACK) && ((sibling_node->right->color) == RBTREE_BLACK))
      {
        sibling_node->color = RBTREE_RED;
        x = x->parent;
      }
      else
      {
        if((sibling_node->right->color) == RBTREE_RED)
        {
          sibling_node->color = RBTREE_RED;
          sibling_node->right->color = RBTREE_BLACK;
          rotate_left(t, sibling_node);
          sibling_node = x->parent->left;
        }
        sibling_node->color = x->parent->color;
        sibling_node->left->color = RBTREE_BLACK;
        x->parent->color = RBTREE_BLACK;
        rotate_right(t, x->parent);
        x = t->root; // while문 종료
      }
    }
  }

  x->color = RBTREE_BLACK;
}
