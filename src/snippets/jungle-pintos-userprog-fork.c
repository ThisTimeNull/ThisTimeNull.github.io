/* 현재 프로세스의 자식리스트를 검색하여 해당 tid에 맞는 디스크립터 반환 */
struct thread* get_child_with_pid(tid_t tid) {
  struct thread* parent = thread_current();
  struct list_elem* e;

  for (e = list_begin(&parent->child_list); e != list_end(&parent->child_list);
       e = list_next(e)) {
    struct thread* child = list_entry(e, struct thread, child_elem);
    if (child->tid == tid) {
      return child;
    }
  }
  return NULL;
}

/* Clones the current process as `name`. Returns the new process's thread id, or
 * TID_ERROR if the thread cannot be created. */
tid_t process_fork(const char* name, struct intr_frame* if_ UNUSED) {
  /* Clone current thread to new thread.*/
  struct thread* curr = thread_current();

  /* ✅ 인터럽트 프레임을 복사해서 사용 */
  struct intr_frame* if_copy = palloc_get_page(0);
  if (if_copy == NULL) return TID_ERROR;

  memcpy(if_copy, if_, sizeof(struct intr_frame));

  tid_t tid = thread_create(name, PRI_DEFAULT, __do_fork, if_copy);
  if (tid == TID_ERROR) {
    palloc_free_page(if_copy);
    return TID_ERROR;
  }

  // child_list안에서 만들어진 child thread를 찾음
  struct thread* child = get_child_with_pid(tid);
  child->parent_tid = curr->tid;

  // 자식이 메모리에 load될 때까지 기다림(blocked)
  sema_down(&child->fork_sema);

  return tid;
}

#ifndef VM
/* Duplicate the parent's address space by passing this function to the
