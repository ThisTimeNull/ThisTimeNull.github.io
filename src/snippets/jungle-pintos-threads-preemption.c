void thread_preemption() {
  if (intr_context()) {
    intr_yield_on_return();
  } else {
    thread_yield();
  }
}

/* Transitions a blocked thread T to the ready-to-run state.
   This is an error if T is not blocked.  (Use thread_yield() to
   make the running thread ready.)

   This function does not preempt the running thread.  This can
   be important: if the caller had disabled interrupts itself,
   it may expect that it can atomically unblock a thread and
   update other data. */
void thread_unblock(struct thread *t) {
  enum intr_level old_level;

  ASSERT(is_thread(t));

  old_level = intr_disable();
  ASSERT(t->status == THREAD_BLOCKED);
  list_insert_ordered(&ready_list, &t->elem, priority_compare, NULL);
  t->status = THREAD_READY;

  // 새로 unblocked된 스레드의 우선순위가 현재 스레드보다 높으면 선점
  if (t != idle_thread && t->priority > thread_current()->priority) {
    thread_preemption();
  }

  intr_set_level(old_level);
}

