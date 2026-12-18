static void place(void* bp, size_t size)
{
    size_t full_size = GET_SIZE(HDRP(bp));

    // 할당하고 남는 블록의 전체 크기가 16바이트(최소 블록 크기)인 경우라면
    if((full_size - size) >= (2 * DSIZE))
    {
        PUT(HDRP(bp), PACK(size, 1));
        PUT(FTRP(bp), PACK(size, 1));

        bp = NEXT_BLKP(bp);
        PUT(HDRP(bp), PACK(full_size - size, 0));
        PUT(FTRP(bp), PACK(full_size - size, 0));
    }
    else
    {
        // 분할할 수는 없는 경우
        PUT(HDRP(bp), PACK(full_size, 1));
        PUT(FTRP(bp), PACK(full_size, 1));
    }
}
