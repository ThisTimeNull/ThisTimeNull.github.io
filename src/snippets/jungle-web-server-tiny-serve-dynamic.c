void serve_dynamic(int fd, char* filename, char* cgiargs, char *method)
{
  char buf[MAXLINE], *emptylist[] = { NULL };

  // HTTP 응답의 첫 부분 전송
  sprintf(buf, "HTTP/1.0 200 OK\r\n");
  Rio_writen(fd, buf, strlen(buf));
  sprintf(buf, "Server: Tiny Web Server\r\n");
  Rio_writen(fd, buf, strlen(buf)); // HTTP 응답의 첫 부분 전송(클라이언트 소켓에 데이터 쓰기)

  // CGI 프로그램 실행 : 부모 프로세스는 계속 서버 역할 & 자식 프로세스는 클라이언트 소켓을 표준 출력으로 바꾸고 CGI 프로그램을 실행해 결과를 클라이언트에게 직접 전송
  // 조건문 : Fork() 함수 실행시, 부모 프로세스는 자식 프로세스의 PID를 반환받고 자식 프로세스는 0을 반환 -> 즉, 자식 프로세스에서만 실행되도록 하기
  if(Fork() == 0)
  {
    // cgi-bin/adder.c에 넘겨주기 위한 환경변수 설정
    setenv("QUERY_STRING", cgiargs, 1);
    setenv("REQUEST_METHOD", method, 1);

    Dup2(fd, STDOUT_FILENO); // 표준 출력을 클라이언트 소켓으로 리다이렉션 -> CGI 프로그램이 표준 출력으로 쓰는 모든것은 클라이언트로 바로 감(부모프로세스의 간섭 없이)
    Execve(filename, emptylist, environ); // CGI 프로그램 실행
  }

  Wait(NULL); // 부모 프로세스가 자식 프로세스가 종료될떄까지 대기하는 함수
}