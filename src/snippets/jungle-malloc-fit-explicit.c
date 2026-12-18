static void *find_fit(size_t asize)
{
    // first-fit 방식
    void *bp = free_listp;
    while (bp != NULL)
    {
        if (GET_SIZE(HDRP(bp)) >= asize)
            return bp;
        bp = SUCC(bp);
    }
    return NULL;
}

static void place(void *bp, size_t asize)
{
    size_t totalsize = GET_SIZE(HDRP(bp));
    delete_free_block(bp);
    if ((totalsize - asize) >= (2 * DSIZE))
    {
        PUT(HDRP(bp), PACK(asize, 1));
        PUT(FTRP(bp), PACK(asize, 1));
        char *next_bp = NEXT_BLKP(bp);
        PUT(HDRP(next_bp), PACK(totalsize - asize, 0));
        PUT(FTRP(next_bp), PACK(totalsize - asize, 0));
        insert_free_block(next_bp);
    }
    else
    {
        PUT(HDRP(bp), PACK(totalsize, 1));
        PUT(FTRP(bp), PACK(totalsize, 1));
    }
}
