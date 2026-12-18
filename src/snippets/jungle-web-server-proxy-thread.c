void* thread(void* connection_fd_ptr)
{
  int connection_fd = (*(int *)connection_fd_ptr);
  
  Pthread_detach(pthread_self()); // 스레드 분리 -> 자신의 메모리 자원들이 종료 후 반환될 수 있도록
  Free(connection_fd_ptr); // 동적 할당된 메모리 해제
  doit(connection_fd);
  Close(connection_fd);
  return NULL;
}
