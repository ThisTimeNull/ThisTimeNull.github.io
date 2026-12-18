void makeHttpHeader(char* http_header, char* hostname, char* path, int port, rio_t* client_rio)
{
  char buf[MAXLINE], request_header[MAXLINE], other_header[MAXLINE], host_header[MAXLINE];

  // 요청 라인 생성
  sprintf(request_header, "GET %s HTTP/1.0\r\n", path);

  // 클라이언트 헤더를 파싱하고 복사 
  while(rio_readlineb(client_rio, buf, MAXLINE) > 0)
  {
    // 빈 텍스트 라인 : 종료
    if(strcmp(buf, "\r\n") == 0)
    {
      break;
    }

    // Host 헤더는 host_header에 복사
    if(!(strncasecmp(buf, "Host", strlen("Host"))))
    {
      strcpy(host_header, buf);
      continue;
    }

    // Connection, Proxy-Connection, User-Agent 헤더는 other_header에 복사
    if(!(strncasecmp(buf, "Connection", strlen("Connection"))) || !(strncasecmp(buf, "Proxy-Connection", strlen("Proxy-Connection"))) || !(strncasecmp(buf, "User-Agent", strlen("User-Agent"))))
    {
      strcat(other_header, buf);
    }
  }

  // Host 헤더가 없는 경우 기본값 설정
  if(!strlen(host_header))
  {
    snprintf(host_header, sizeof(host_header), "Host: %s\r\n", hostname);
  }
  
  // 마지막에 헤더 조립
  snprintf(http_header, MAXLINE, "%s%s%s%s%s%s%s", request_header, host_header, "Connection: close\r\n", "Proxy-Connection: close\r\n", user_agent_hdr, other_header, "\r\n");

  return;
}
