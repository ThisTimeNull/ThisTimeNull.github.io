void serve_static(int fd, char* filename, int filesize, char* method)
{
  int src_fd;
  char* srcp, filetype[MAXLINE], buf[MAXBUF];

  // 클라이언트에게 응답 헤더 전송
  get_filetype(filename, filetype);
  sprintf(buf, "HTTP/1.0 200 OK\r\n");
  sprintf(buf, "%sServer: Tiny Web Server\r\n", buf);
  sprintf(buf, "%sContent-Length: %d\r\n", buf, filesize);
  sprintf(buf, "%sContent-Type: %s\r\n\r\n", buf, filetype);
  // CGI 프로그램 입장에서 표준 출력(stdout)에 데이터를 쓰면, 웹 서버가 그 출력을 받아서 클라이언트에게 전달
  Rio_writen(fd, buf, strlen(buf)); // 웹 서버가 클라이언트 소켓(fd)에 데이터를 쓰는 부분
  printf("Response headers:\n");
  printf("%s", buf);

  //  11.11 : GET 메서드에 대해서만 응답 본문 전송
  if(strcasecmp(method, "GET") == 0)
  {
    // 클라이언트에게 응답 본문(바디) 전송
    src_fd = Open(filename, O_RDONLY, 0); // 파일을 읽기 전용으로 열기 -> 반환(파일 디스크립터)
    // srcp = Mmap(0, filesize, PROT_READ, MAP_PRIVATE, src_fd, 0); // 파일 내용을 메모리에 매핑 -> 반환(파일 데이터가 메모리에 적재된 위치(포인터))

    srcp = (char *)malloc(sizeof(char) * filesize);
    if(srcp == NULL)
    {
      // 메모리 할당 실패 처리(예외 처리)
      clienterror(fd, filename, "500", "Internal Server Error", "Failed to allocate memory");
      Close(src_fd);
      return;
    }

    Rio_readn(src_fd, srcp, filesize); // 파일 내용 읽기
    Close(src_fd); // 파일 디스크립터 닫기
    Rio_writen(fd, srcp, filesize); // 웹 서버가 클라이언트 소켓(fd)에 데이터 쓰기
    free(srcp);

    // Munmap(srcp, filesize); // 메모리 매핑 해제 -> 사용이 끝난 메모리 리소스를 OS에 반환
  }
}
