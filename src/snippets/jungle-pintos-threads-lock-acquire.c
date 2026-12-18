void
lock_acquire (struct lock *lock) {
	ASSERT (lock != NULL);
	ASSERT (!intr_context ());
	ASSERT (!lock_held_by_current_thread (lock));

	// lock 소유 스레드가 있으면 우선순위 기부
	struct thread* current_thread = thread_current();
	if(lock->holder != NULL)
	{
		current_thread->waiting_lock = lock;
		donate_priority(current_thread, lock->holder);
	}

	sema_down (&lock->semaphore);
	
	// lock 획득 성공 후 정리
	current_thread->waiting_lock = NULL;
	lock->holder = thread_current ();
