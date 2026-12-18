void update_load_avg(void) {
  int ready_threads = list_size(&ready_list);
  if (thread_current() != idle_thread) {
    ready_threads += 1;
  }
  // load_avg = (59/60) * load_avg + (1/60) * ready_threads
  load_avg =
      FP_MUL(FP_DIV(INT_TO_FP(59), INT_TO_FP(60)), load_avg) +
      FP_MUL(FP_DIV(INT_TO_FP(1), INT_TO_FP(60)), INT_TO_FP(ready_threads));
}

void update_recent_cpu(struct thread *t) {
  if (t == idle_thread) return;
  // recent_cpu = (2*load_avg) / (2*load_avg + 1) * recent_cpu + nice
  int64_t load_avg_2 = FP_MUL(INT_TO_FP(2), load_avg);
  t->recent_cpu =
      FP_DIV(load_avg_2, load_avg_2 + INT_TO_FP(1)) * t->recent_cpu / F +
      INT_TO_FP(t->nice);
}

void update_priority(struct thread *t) {
  if (t == idle_thread) return;
  // priority = PRI_MAX - (recent_cpu / 4) - (nice * 2)
  int new_priority =
      FP_TO_INT_ROUND(INT_TO_FP(PRI_MAX) - FP_DIV_INT(t->recent_cpu, 4)) -
      (t->nice * 2);
  if (new_priority > PRI_MAX) new_priority = PRI_MAX;
  if (new_priority < PRI_MIN) new_priority = PRI_MIN;
  t->base_priority =
      new_priority;  // 기존 우선순위 업데이트(donation 고려 전 우선순위)

  calculate_and_set_priority_with_donation(
      t, new_priority);  // donation 고려한 우선순위 계산 및 설정
}
