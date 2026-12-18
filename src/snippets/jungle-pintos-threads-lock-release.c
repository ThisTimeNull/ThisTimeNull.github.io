void remove_donations(struct lock *lock)
{
	struct thread* current_thread = thread_current();
	struct list_elem* elem = list_begin(&current_thread->donation_list);

	while(elem != list_end(&current_thread->donation_list))
	{
		struct thread* td = list_entry(elem, struct thread, donation_elem);

		// td가 기다리는 lock이 인자로 받은 lock과 같다면, donation_list에서 제거
		if(td->waiting_lock == lock)
		{
			elem = list_remove(elem);
		} 
		else
		{
			// 기다리던 lock이 아니면, 다음 원소로 이동
			elem = list_next(elem);
		}
	}
}

void update_priority_of_thread(struct thread* t)
{
	// donation_list가 우선순위 순으로 정렬되어 있으므로, 첫 번째 요소가 가장 높은 우선순위를 가짐
	if(!list_empty(&(t->donation_list)))
	{
		struct thread* highest_donor = list_entry(list_front(&t->donation_list), struct thread, donation_elem);
		t->priority = (highest_donor->priority > t->base_priority) ? highest_donor->priority : t->base_priority;
	}
	else
	{
		// donation이 없으면 기본 우선순위로 복원
		t->priority = t->base_priority;
	}
}

/* Releases LOCK, which must be owned by the current thread.
   This is lock_release function.

   An interrupt handler cannot acquire a lock, so it does not
   make sense to try to release a lock within an interrupt
   handler. */
void
lock_release (struct lock *lock) {
	ASSERT (lock != NULL);
	ASSERT (lock_held_by_current_thread (lock));

	// donation 정리 및 우선순위 업데이트
	remove_donations(lock);
	update_priority_of_thread(thread_current());
	
	lock->holder = NULL;
	sema_up (&lock->semaphore);
}
