void donate_priority(struct thread* giver, struct thread* receiver)
{
	if(receiver == NULL || giver == NULL) 
		return;

	int depth = 0; // 8단계 이상 기부 방지
	struct thread* current_giver = giver;
	struct thread* current_receiver = receiver;
	
	// 체인을 따라가면서 기부 수행
	while(current_receiver != NULL && depth < 8)
	{
		// 기부할 필요가 없으면 중단
		if(current_giver->priority <= current_receiver->priority)
		{
			break;
		}
			
		// 우선순위 기부
		current_receiver->priority = current_giver->priority;
		
		// 중복 방지 : receiver의 donation_list에 이미 giver가 있으면 제거
		if(!list_empty(&current_receiver->donation_list))
		{
			struct list_elem* element = list_begin(&current_receiver->donation_list);
			while(element != list_end(&current_receiver->donation_list))
			{
				struct thread* td = list_entry(element, struct thread, donation_elem);
				if(td == current_giver)
				{
					// 이미 기부한 기록이 있으면 제거
					list_remove(element);
					break;
				}
				element = list_next(element);
			}
		}
		// receiver의 donation_list에 giver 추가 (receiver가 giver로부터 기부받았다는 기록)
		list_insert_ordered(&current_receiver->donation_list, &current_giver->donation_elem, donation_priority_compare, NULL);
		
		// 다음 단계로 진행 (nested donation)
		if(current_receiver->waiting_lock != NULL && current_receiver->waiting_lock->holder != NULL)
		{
			current_giver = current_receiver;  // 현재 receiver가 다음 giver
			current_receiver = current_receiver->waiting_lock->holder;
			depth++;
		}
		else
		{
			break; // 더 이상 진행할 곳이 없음
		}
	}
}
