void rotate_left(rbtree *t, node_t *x)
{
  node_t *y = x->right;

  // y의 좌측 노드와 x 연결관계 설정
  x->right = y->left;
  if(y->left != t->nil)
  {
    y->left->parent = x;
  }

  // x의 부모 노드와 y 연결관계 설정
  y->parent = x->parent;
  if(x->parent == t->nil)
  {
    // x가 루트 노드라는 소리
    t->root = y;
  }
  else if(x == x->parent->left)
  {
    x->parent->left = y;
  }
  else
  {
    x->parent->right = y;
  }

  // x와 y 연결관계 설정
  y->left = x;
  x->parent = y;
}
