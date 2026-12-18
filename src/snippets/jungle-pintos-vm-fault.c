bool vm_try_handle_fault(struct intr_frame *f, void *addr, bool user,
                         bool write, bool not_present) {
  if (!addr || !is_user_vaddr(addr)) return false;

  void *va = pg_round_down(addr);
  if (!not_present) return false;  // WP 등은 여기서 false로 종료(테스트 요구)

  void *rsp = user ? (void *)f->rsp : thread_current()->user_rsp;

  if (rsp && va >= (void *)((uint8_t *)rsp - 32) && va < (void *)USER_STACK &&
      va >= (void *)(USER_STACK - (1 << 20))) {
    vm_stack_growth(va);
  }

  struct page *page = spt_find_page(&thread_current()->spt, va);
  if (!page) return false;
  if (write && !page->writable) return false;

  if (page->frame == NULL) return vm_do_claim_page(page);
  return true;
}
