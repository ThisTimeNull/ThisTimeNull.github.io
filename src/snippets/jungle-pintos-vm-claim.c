bool vm_claim_page(void *va) {
  ASSERT(va != NULL);

  // va로 페이지 찾기
  struct supplemental_page_table *spt = &thread_current()->spt;
  struct page *page = spt_find_page(spt, va);

  // 해당하는 페이지가 없으면 실패(false)
  if (page == NULL) return false;

  return vm_do_claim_page(page);
}

static bool vm_do_claim_page(struct page *page) {
  struct frame *frame = vm_get_frame();
  frame->page = page;
  page->frame = frame; /* 서로 연결 */

  struct thread *curr = thread_current();
  if (!pml4_set_page(curr->pml4, page->va, frame->kva, page->writable)) {
    frame->page = NULL;
    page->frame = NULL;
    palloc_free_page(frame->kva);
    free(frame);
    return false;
  }

  return swap_in(page, frame->kva);
}

