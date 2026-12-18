static void* find_fit_first(size_t request_size)
{
    // first fit
    void *bp;

    for(bp = heap_listp; GET_SIZE(HDRP(bp)) > 0; bp = NEXT_BLKP(bp))
    {
        // 1) 현재 블록의 헤더를 통해 가용 블록인지 확인
        // 2) 현재 블록의 크기가 요청한 크기(request_size)보다 크거나 같은지 확인
        if(!GET_ALLOC(HDRP(bp)) && (request_size <= GET_SIZE(HDRP(bp))))
        {
            return bp;
        }
    }

    // fit한 블록이 없는 경우
    return NULL;
}
