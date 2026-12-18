static bool load_segment(struct file* file, off_t ofs, uint8_t* upage,
                         uint32_t read_bytes, uint32_t zero_bytes,
                         bool writable) {
  ASSERT((read_bytes + zero_bytes) % PGSIZE == 0);
  ASSERT(pg_ofs(upage) == 0);
  ASSERT(ofs % PGSIZE == 0);

  while (read_bytes > 0 || zero_bytes > 0) {
    /* Do calculate how to fill this page.
     * We will read PAGE_READ_BYTES bytes from FILE
     * and zero the final PAGE_ZERO_BYTES bytes. */

    /*1. 페이지 계산*/
    size_t page_read_bytes = read_bytes < PGSIZE ? read_bytes : PGSIZE;
    size_t page_zero_bytes = PGSIZE - page_read_bytes;

    /*2. 정보 구조체 생성 및 채우기*/
    struct segment_info* info =
        (struct segment_info*)malloc(sizeof(struct segment_info));

    info->file = file;
    info->ofs = ofs;
    info->page_read_bytes = page_read_bytes;
    info->page_zero_bytes = page_zero_bytes;

    // 3. 페이지 타입이랑 생성한 info를 aux로 넘겨 페이지 등록
    if (!vm_alloc_page_with_initializer(VM_ANON, upage, writable,
                                        lazy_load_segment, info))
      return false;

    /* 다음 페이지 준비 */
    read_bytes -= page_read_bytes;
    zero_bytes -= page_zero_bytes;
    upage += PGSIZE;
    ofs += page_read_bytes;
  }
  return true;
}
