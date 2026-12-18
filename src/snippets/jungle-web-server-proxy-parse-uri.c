int parse_uri(char* uri, char* hostname, char* path, int* port)
{
  // default 설정 : 80 포트, 루트 경로 사용
  *port = 80;
  strcpy(path, "/");

  char* hostname_idx = strstr(uri, "//");
  if(hostname_idx != NULL)
  {
    hostname_idx = hostname_idx + 2;
  }
  else
  {
    hostname_idx = uri;
  }

  char* port_idx = strstr(hostname_idx, ":");
  char* path_idx = strstr(hostname_idx, "/");
  
  // 포트 번호가 있는 경우
  if(port_idx != NULL && (path_idx == NULL || port_idx < path_idx))
  {
    // hostname 추출
    *port_idx = '\0';
    strcpy(hostname, hostname_idx);
    *port_idx = ':';
    
    // 포트 번호 추출
    port_idx++;
    char* port_end_idx = strstr(port_idx, "/");
    // 포트 번호 뒤에 "/"가 있는 경우
    if(port_end_idx != NULL)
    {
      *port_end_idx = '\0';
      *port = atoi(port_idx);
      *port_end_idx = '/';
      strcpy(path, port_end_idx);
    }
    else
    {
      // 포트 번호는 있지만 경로가 없는 경우
      *port = atoi(port_idx);
      strcpy(path, "/");
    }
  }
  // 포트 번호가 없는 경우
  else
  {
    // 경로는 있는 경우
    if(path_idx != NULL)
    {
      // hostname 추출
      *path_idx = '\0';
      strcpy(hostname, hostname_idx);
      *path_idx = '/';
      strcpy(path, path_idx);
    }
    else
    {
      // 경로도 없는 경우
      strcpy(hostname, hostname_idx);
      strcpy(path, "/");
    }
  }

  return 0;
}
