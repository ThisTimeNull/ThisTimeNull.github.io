int mm_init(void)
{
    if ((heap_listp = mem_sbrk((4 * WSIZE))) == (void *) - 1)
    {
        return -1;
    }

    PUT(heap_listp, 0); // 정렬 패딩
    PUT(heap_listp + (1*WSIZE), PACK(DSIZE, 1)); // 프롤로그 헤더
    PUT(heap_listp + (2*WSIZE), PACK(DSIZE, 1)); // 프롤로그 푸터
    PUT(heap_listp + (3*WSIZE), PACK(0, 1)); // 에필로그 헤더
    heap_listp += (2*WSIZE);

    if (extend_heap(CHUNKSIZE / WSIZE) == NULL)
    {
        return -1;
    }

    return 0;
}

static void* extend_heap(size_t words)
{
    char *bp; // 블록 포인터
    size_t size;

    /* 항상 더블 워드(8바이트) 정렬로 맞추기 위해 사이즈를 설정하고 힙을 확장 */
    size = (words % 2) ? (words + 1) * WSIZE : words * WSIZE;
    if((long)(bp = mem_sbrk(size)) == -1)
    {
        return NULL;
    }

    /* 블록 헤더/푸터를 메모리 할당 해제(free)하고 에필로그 헤더를 다시 설정 */
    PUT(HDRP(bp), PACK(size, 0));
    PUT(FTRP(bp), PACK(size, 0));
    PUT(HDRP(NEXT_BLKP(bp)), PACK(0, 1));

    return coalesce(bp);
}
