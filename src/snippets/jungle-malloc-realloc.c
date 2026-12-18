void *mm_realloc(void *ptr, size_t size)
{
    if (ptr == NULL) 
    {
        return mm_malloc(size);
    }

    if (size == 0) 
    {
        mm_free(ptr); return NULL;
    }
    
    size_t old_size = GET_SIZE(HDRP(ptr));
    size_t asize = (size <= DSIZE) ? 2 * DSIZE : ALIGN(size + DSIZE);

    if (asize < old_size && (old_size - asize) >= (2 * DSIZE)) {
        PUT(HDRP(ptr), PACK(asize, 1));
        PUT(FTRP(ptr), PACK(asize, 1));
        char *next_blk = NEXT_BLKP(ptr);
        PUT(HDRP(next_blk), PACK(old_size - asize, 0));
        PUT(FTRP(next_blk), PACK(old_size - asize, 0));
        insert_free_block(next_blk);
        return ptr;
    }

    void *newptr = mm_malloc(size);
    if (newptr == NULL)
    {
        return NULL;
    }

    size_t copySize = (old_size < size) ? old_size : size;
    memcpy(newptr, ptr, copySize);
    mm_free(ptr);

    return newptr;
}