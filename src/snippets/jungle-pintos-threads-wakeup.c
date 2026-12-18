static void
timer_interrupt (struct intr_frame *args UNUSED) {
	ticks++;
	thread_tick ();

	/*
	* sleep_list에 있는 스레드들 중에서 깨워야 할 스레드가 있는지 확인
	* 타이머 인터럽트 : 1초에 100번 발생 -> 매 인터럽트마다 sleep_list에서 깨울 스레드가 있는지 확인
	*/
	struct list_elem* elem = list_begin(&sleep_list);
	while(elem != list_end(&sleep_list))
	{
		struct thread* td = list_entry(elem, struct thread, elem);

		if(td->wakeup_tick <= ticks)
		{
			elem = list_remove(elem); // 깨울 스레드는 리스트에서 제거하고 다음 엘리먼트로 이동
			thread_unblock(td); // 스레드 깨우기
		}
		// 오름차순 정렬 상태에서 ticks보다 큰 wakeup_tick을 가진 스레드부터는 볼 이유 없음
		else
		{
			break;
		}
	}
}

