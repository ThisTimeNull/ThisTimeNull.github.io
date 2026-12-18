int process_exec(void* f_name) {
  char* file_name = f_name;
  bool success;

  // ⭐️⭐️⭐️ 프로세스 교체 함수 ⭐️⭐️⭐️

  /* We cannot use the intr_frame in the thread structure.
   * This is because when current thread rescheduled,
   * it stores the execution information to the member. */
  // 👇👇👇 사용자 모드 실행을 위한 인터럽트 프레임 설정
  struct intr_frame _if;
  _if.ds = _if.es = _if.ss = SEL_UDSEG;  // 사용자 데이터 세그먼트
  _if.cs = SEL_UCSEG;  // 사용자 코드 세그먼트 : 사용자 모드로 설정
  _if.eflags = FLAG_IF | FLAG_MBS;
  // 👆👆👆

  // 👇👇👇 기존 프로세스 자원(메모리, 페이지 테이블) 정리
  process_cleanup();

  // 🏁🏁🏁 Project 2 : argument passing 🏁🏁🏁
  // 2.1) 파일 이름 복사(원본 보호)
  char* file_name_cpy = palloc_get_page(0);
  if (file_name_cpy == NULL) {
    palloc_free_page(file_name);
    return -1;
  }
  strlcpy(file_name_cpy, file_name, PGSIZE);

  // 2.1) 변수 설정
  char *token, *save_ptr;
  char* argv[128];  // 인자 길이 제한 : 128 바이트
  int argc = 0;

  // 2.2) 토큰화 & argv 배열에 저장
  token = strtok_r(file_name_cpy, " ", &save_ptr);  // 2번째 인자는 구분자
  char* actual_file_name = token;

  while (token != NULL) {
    argv[argc] = token;                      // argv 배열에 토큰 저장
    argc++;                                  // 인자 개수 증가
    token = strtok_r(NULL, " ", &save_ptr);  // 다음 토큰 검색
  }

  // 👇👇👇 ELF 파일 파싱 & 메모리 로드 : 파일 이름 복사 및 프로그램 이름
  // 추출(새 프로그램 로드)
  success = load(actual_file_name, &_if);
  // 👆👆👆
  /* 로드에 성공하지 못했으면, 메모리 할당 해제하고 함수 exit()으로 즉시 종료.
   * 반환하면 안됨 */
  if (!success) {
    // palloc_free_page(file_name);
    palloc_free_page(file_name_cpy);
    exit(-1);
  }

  // 2.4) 인자 전달 (스택은 load 함수에서 이미 설정됨)
  setup_arguments(&_if, argc, argv);

  /* 메모리 해제 : file_name 메모리 해제 */
  // palloc_free_page(file_name);
  palloc_free_page(file_name_cpy);

  // 👇👇👇 사용자 모드로 전환(새 프로그램으로 영구 전환)
  do_iret(&_if);  // 점프(즉, 돌아올 수 없음)
  // 👆👆👆
  NOT_REACHED();  // 절대 여기에 도달하지 않음
