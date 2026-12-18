void* mm_malloc(size_t size)
{
    size_t adjusted_size; // 조정된 "블록 크기"
    size_t extend_size; // 확장된 힙 크기
    char *bp;

    // 가짜 요청은 무시
    if(size == 0)
    {
        return NULL;
    }

    // 블록 크기를 조정
    if(size <= DSIZE)
    {
        // 헤더(4바이트) + 푸터(4바이트) + 최소 페이로드 = 16바이트(최소 블록 크기)
        adjusted_size = (2 * DSIZE);
    }
    else
    {
        /* 
            우선, 결과값은 DSIZE의 배수가 되어야함(DSIZE = 정렬 단위)
            (DSIZE - 1)을 더하고 나눗셈해야, 나눗셈 연산 결과가 실수의 "올림 처리"됨 : (13/8 = 1) -> ((13+7)/8 = 2)
            size(사용자가 요청한 페이로드 크기), DSIZE(정렬 단위)
        */
        adjusted_size = DSIZE * ((size + DSIZE + (DSIZE - 1)) / DSIZE);
    }

    // 가용 리스트 찾기
    // bp = find_fit_first(adjusted_size);
    bp = find_fit_best(adjusted_size);
    if(bp != NULL)
    {
        place(bp, adjusted_size);
        return bp;
    }

    // fit한 공간 못 찾으면, 추가 메모리를 얻어 블록 배치
    extend_size = MAX(adjusted_size, CHUNKSIZE);
    if((bp = extend_heap(extend_size / WSIZE)) == NULL)
    {
        return NULL;
    }

    place(bp, adjusted_size);

    return bp;
}
