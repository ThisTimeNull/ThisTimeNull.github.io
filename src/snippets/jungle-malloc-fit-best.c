static void* find_fit_best(size_t request_size)
{
    void* bp;
    void* best_bp = NULL;

    for(bp = heap_listp; GET_SIZE(HDRP(bp)) > 0; bp = NEXT_BLKP(bp))
    {
        if(!GET_ALLOC(HDRP(bp)) && (request_size <= GET_SIZE(HDRP(bp))))
        {
            if(!best_bp || GET_SIZE(HDRP(bp)) < GET_SIZE(HDRP(best_bp)))
            {
                best_bp = bp;
            }
        }
    }

    return best_bp;
}
