void rbtree_transplant(rbtree *t, node_t *u, node_t *v)
{
  if(u->parent == t->nil)
  {
    t->root = v;
  }
  else if(u == u->parent->left)
  {
    u->parent->left = v;
  }
  else
  {
    u->parent->right = v;
  }

  v->parent = u->parent;
}
