void doit(int fd)
{
  char buf[MAXLINE], method[MAXLINE], uri[MAXLINE], version[MAXLINE];
  char hostname[MAXLINE], path[MAXLINE], http_header[MAXLINE];
  int port; // 서버의 포트 번호
  char port_ch[10]; // port를 문자열로 저장한 변수
  rio_t rio; // 클라이언트와의 통신을 위한 I/O 구조체
  rio_t server_rio; // 서버와의 통신을 위한 I/O 구조체
  int server_fd; // 프록시가 웹 서버와 연결할 때 사용하는 소켓의 파일 디스크립터

  Rio_readinitb(&rio, fd);
  Rio_readlineb(&rio, buf, MAXLINE);
  printf("Request headers:\n");
  printf("%s", buf);
  sscanf(buf, "%s %s %s", method, uri, version);

  parse_uri(uri, hostname, path, &port);
  makeHttpHeader(http_header, hostname, path, port, &rio);
  sprintf(port_ch, "%d", port); // port를 문자열로 변환해 저장

  /* 서버와 연결 후, 재구성한 HTTP 헤더를 서버에 전송 */
  server_fd = Open_clientfd(hostname, port_ch);
  if(server_fd < 0)
  {
    fprintf(stderr, "Error: Unable to connect to server\n");
    return;
  }

  Rio_readinitb(&server_rio, server_fd);
  Rio_writen(server_fd, http_header, strlen(http_header));

  /* 클라이언트가 보냈던 원문도 서버에 전송하고 close */
  size_t temp = rio_readlineb(&server_rio, buf, MAXLINE);
  while(temp != 0)
  {
    Rio_writen(fd, buf, temp);
    temp = rio_readlineb(&server_rio, buf, MAXLINE);
  }

  /* 연결 종료 */
  Close(server_fd);
}
