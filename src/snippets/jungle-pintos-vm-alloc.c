bool vm_alloc_page_with_initializer(enum vm_type type, void *upage,
                                    bool writable, vm_initializer *init,
                                    void *aux) {
  ASSERT(VM_TYPE(type) != VM_UNINIT);

  struct supplemental_page_table *spt = &thread_current()->spt;

  /* 해당 가상 주소에 페이지가 존재하지 않으면 */
  if (spt_find_page(spt, upage) == NULL) {
    struct page *page = malloc(sizeof(struct page));
    if (page == NULL) return false;

    /*
     * 초기화 함수 포인터 설정
     * type에 따라 anon_initializer 또는 file_backed_initializer 설정
     * page_initializer는 uninit_new()에서 사용
     * 페이지가 swap-in될 때 호출되어 페이지를 초기화하는 역할
     */
    bool (*initializer)(struct page *, enum vm_type, void *kva);
    switch (VM_TYPE(type)) {
      case VM_ANON:
        initializer = anon_initializer;
        break;
      case VM_FILE:
        initializer = file_backed_initializer;
        break;
      default:
        free(page);
        return false;
    }

    /* uninit 페이지 생성 */
    uninit_new(page, upage, init, type, aux, initializer);

    // page 멤버 초기화
    page->writable = writable;
    page->is_stack = false;

    /* spt에 페이지 삽입 : 정보 저장 */
    if (!spt_insert_page(spt, page)) {
      free(page);
      return false;
    }

    return true;
  }

  /* 이미 해당 가상 주소에 페이지가 존재하면 실패 */
  return false;
}
