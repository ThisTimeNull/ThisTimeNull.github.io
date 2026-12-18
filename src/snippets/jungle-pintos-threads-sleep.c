void
timer_sleep (int64_t ticks) {
	struct thread* current_thread;
	enum intr_level old_level;

	ASSERT(intr_get_level() == INTR_ON);

	// negative, zero 테스트에 대한 처리(예외 처리)
	if(ticks <= 0)
	{
		return;
	}

	// 먼저 인터럽트 끄기(핸들러와의 레이스 컨디션 방지)
	old_level = intr_disable();

	current_thread = thread_current();
	current_thread->wakeup_tick = (timer_ticks()) + ticks; // ticks만큼 후에 깨우기
	list_insert_ordered(&sleep_list, &current_thread->elem, wakeup_tick_compare, NULL); // sleep_list에 현재 스레드 추가(오름차순 정렬)
	thread_block(); // 현재 스레드를 block 상태로 바꾸기

	intr_set_level(old_level); // 인터럽트 다시 켜주기
}
