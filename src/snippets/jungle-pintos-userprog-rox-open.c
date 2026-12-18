  /* Open executable file. */
  file = filesys_open(file_name);
  if (file == NULL) {
    printf("load: %s: open failed\n", file_name);
    goto done;
  }

  /* 실행 중인 파일 쓰기 금지 & 스레드에 정보 저장 */
  file_deny_write(file);
  t->running_file = file;
