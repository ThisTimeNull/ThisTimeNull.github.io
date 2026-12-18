rbtree *new_rbtree(void) {
  rbtree *p = (rbtree *)calloc(1, sizeof(rbtree));
  // TODO: initialize struct if needed
  p->nil = (node_t *)calloc(1, sizeof(node_t));
  p->nil->color = RBTREE_BLACK;
  p->nil->left = NULL;
  p->nil->parent = NULL;
  p->nil->right = NULL;

  p->root = p->nil;
  return p;
}

void free_node(rbtree* t, node_t* node)
{
  if(node == t->nil)
  {
    return;
  }
  
  free_node(t, node->left);
  free_node(t, node->right);
  free(node);
}

void delete_rbtree(rbtree *t) {
  // TODO: reclaim the tree nodes's memory
  node_t *node = t->root;

  free_node(t, node);
  free(t->nil);
  free(t);
}
