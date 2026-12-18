static void insert_free_block(void *bp)
{
    PRED(bp) = NULL;
    SUCC(bp) = free_listp;
    if (free_listp != NULL)
        PRED(free_listp) = bp;
    free_listp = bp;
}

static void delete_free_block(void *bp)
{
    if (bp == free_listp)
    {
        free_listp = SUCC(bp);
        if (free_listp != NULL)
            PRED(free_listp) = NULL;
    }
    else
    {
        if (PRED(bp) != NULL)
            SUCC(PRED(bp)) = SUCC(bp);
        if (SUCC(bp) != NULL)
            PRED(SUCC(bp)) = PRED(bp);
    }
}
