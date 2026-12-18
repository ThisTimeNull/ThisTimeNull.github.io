int rbtree_erase(rbtree *t, node_t *p) {
  // 삭제할 노드 & 삭제 노드의 대체 노드
  node_t *deleted_node = p;
  int original_color_deleted_node = deleted_node->color;
  node_t *replacing_node;

  // 1) 자식 노드가 1개인 경우 (왼쪽 자식이 nil)
  if(p->left == t->nil)
  {
    replacing_node = p->right;
    rbtree_transplant(t, p, p->right);
  }
  // 2) 자식 노드가 1개인 경우 (오른쪽 자식이 nil)
  else if(p->right == t->nil)
  {
    replacing_node = p->left;
    rbtree_transplant(t, p, p->left);
  }
  // 3) 자식 노드가 2개인 경우
  else
  {
    // 다시 노드 설정
    deleted_node = rbtree_minimum(t, p->right); // 우측 서브트리에서의 최소값 찾기
    original_color_deleted_node = deleted_node->color;
    replacing_node = deleted_node->right;

    // 후계자가 삭제할 노드의 바로 오른쪽 자식이 아닌 경우
    if(deleted_node != p->right)
    {
      rbtree_transplant(t, deleted_node, deleted_node->right);
      deleted_node->right = p->right;
      deleted_node->right->parent = deleted_node;
    }
    else
    {
      // 후계자가 삭제할 노드의 바로 오른쪽 자식인 경우
      replacing_node->parent = deleted_node;
    }

    rbtree_transplant(t, p, deleted_node);
    deleted_node->left = p->left;
    deleted_node->left->parent = deleted_node;
    deleted_node->color = p->color;
  }

  // 지워지는 노드의 색이 BLACK이라면 fixup 진행
  if(original_color_deleted_node == RBTREE_BLACK)
  {
    rbtree_erase_fixup(t, replacing_node);
  }

  free(p);

  return 0;
}
