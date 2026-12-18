static bool setup_stack(struct intr_frame* if_) {
  void* stack_bottom = (void*)(((uint8_t*)USER_STACK) - PGSIZE);

  /* 1. stack_bottom 주소에 익명 페이지를 할당 */
  if (!vm_alloc_page(VM_ANON, stack_bottom, true)) return false;

  /* 2. 페이지를 실제 물리 메모리에 할당(매핑) */
  if (!vm_claim_page(stack_bottom)) return false;

  /* 3. 페이지가 스택임을 표시 */
  struct page* page = spt_find_page(&thread_current()->spt, stack_bottom);
  if (page == NULL) return false;  // 페이지 찾기 실패 시 false 반환

  page->is_stack = true;

  /* 4. rsp 레지스터를 스택 최상단으로 설정 */
  if_->rsp = USER_STACK;

  return true;
}
#endif /* VM */