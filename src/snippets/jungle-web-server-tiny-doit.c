void doit(int fd)
{
  int is_static;
  struct stat sbuf;
  char buf[MAXLINE], method[MAXLINE], uri[MAXLINE], version[MAXLINE];
  char filename[MAXLINE], cgiargs[MAXLINE];
  rio_t rio;

  Rio_readinitb(&rio, fd);
  Rio_readlineb(&rio, buf, MAXLINE);
  printf("Request headers:\n");
  printf("%s", buf);
  sscanf(buf, "%s %s %s", method, uri, version);

  // 11.11 : GET, HEAD 메서드만 지원하도록 변경
  if(!(strcasecmp(method, "GET") == 0 || strcasecmp(method, "HEAD") == 0))
  {
    clienterror(fd, method, "501", "Not Implemented", "Tiny does not implement this method");
    return;
  }

  // 요청 헤더 읽기
  read_requesthdrs(&rio);

  // GET 요청으로부터 URI 파싱
  is_static = parse_uri(uri, filename, cgiargs);
  if(stat(filename, &sbuf) < 0)
  {
    clienterror(fd, filename, "404", "Not Found", "Tiny couldn't find this file");
    return;
  }

  // 정적 컨텐츠 제공(웹 서버)
  if(is_static)
  {
    // 일반 파일이 아니거나 읽기 권한이 없는 경우
    if(!(S_ISREG(sbuf.st_mode)) || !(S_IRUSR & sbuf.st_mode))
    {
      clienterror(fd, filename, "403", "Forbidden", "Tiny couldn't read the file");
      return;
    }

    // 정적 컨텐츠 제공
    serve_static(fd, filename, sbuf.st_size, method);
  }
  // 동적 컨텐츠 제공(웹 애플리케이션 서버)
  else
  {
    // 일반 파일이 아니거나 실행 권한이 없는 경우
    if(!(S_ISREG(sbuf.st_mode)) || !(S_IXUSR & sbuf.st_mode))
    {
      clienterror(fd, filename, "403", "Forbidden", "Tiny couldn't execute the CGI program");
      return;
    }

    // 동적 컨텐츠 제공
    serve_dynamic(fd, filename, cgiargs, method);
  }
}
