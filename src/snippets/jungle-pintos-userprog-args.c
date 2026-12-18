void setup_arguments(struct intr_frame* if_, int argc, char** argv) {
  // 1) 스택 프레임 초기화
  char* stack_ptr = (char*)if_->rsp;

  // 2) 각 인자 문자열을 스택에 역순으로 복사
  char* argv_addresses[argc];
  for (int i = argc - 1; i >= 0; i--) {
    size_t arg_len = strlen(argv[i]) + 1;  // 널 문자('\0') 포함

    stack_ptr -= arg_len;  // 문자열 길이만큼 스택 포인터 감소
    memcpy(stack_ptr, argv[i], arg_len);
    argv_addresses[i] = stack_ptr;  // 주소 기록
  }

  // 3) 워드 정렬
  while ((uintptr_t)stack_ptr % 8 != 0) {
    stack_ptr--;
    *stack_ptr = 0;  // 패딩 바이트로 0 채우기
  }

  // 4) NULL 포인터 추가(배열의 끝 표시) : 표준 규약을 지키기 위해서
  stack_ptr -= sizeof(char*);  // 8바이트 감소
  *(char**)stack_ptr = NULL;   // NULL 포인터 저장

  // 5) argv 포인터들을 역순으로 저장
  for (int i = (argc - 1); i >= 0; i--) {
    stack_ptr -= sizeof(char*);              // 포인터 크기(8바이트)만큼 감소
    *(char**)stack_ptr = argv_addresses[i];  // 앞서 저장한 주소를 포인터로 저장
  }

  // 6) argv 주소 저장
  char** argv_ptr = (char**)stack_ptr;  // 현재 argv 배열의 시작 주소 저장
  stack_ptr -= sizeof(char**);          // 포인터 크기(8바이트)만큼 감소
  *(char***)stack_ptr = argv_ptr;       // argv 배열의 주소를 스택에 저장

  // 7) argc 저장 (4바이트 정렬을 위해 8바이트 공간 사용)
  stack_ptr -= sizeof(uint64_t);  // 8바이트 감소로 정렬 유지
  *(int*)stack_ptr = argc;        // argc 값을 스택에 저장

  // 8) 가짜 반환 주소 저장
  stack_ptr -= sizeof(void*);  // 포인터 크기(8바이트)만큼 감소
  *(void**)stack_ptr = 0;      // 가짜 반환 주소(0)를 스택에 저장

  // 9) 최종 rsp(스택 포인터) 업데이트
  if_->rsp = (uint64_t)stack_ptr;

  // 10) 레지스터 설정 : 인자 전달
  if_->R.rdi = argc;                // 첫 번째 인자 : argc
  if_->R.rsi = (uint64_t)argv_ptr;  // 두 번째 인자 : argv
}
