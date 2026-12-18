done:
  /* We arrive here whether the load is successful or not. */
  /* 로드 실패 시에만 파일을 닫음 */
  if ((!success) && (file != NULL)) {
    file_allow_write(file);
    file_close(file);
    t->running_file = NULL;
  }

  return success;
