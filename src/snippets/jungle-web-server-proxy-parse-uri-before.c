int parse_uri(char* uri, char* hostname, char* path, int* port)
{
  // default 설정 : 80 포트 사용
  *port = 80;

  char* hostname_idx = strstr(uri, "//");
  if(hostname_idx != NULL)
  {
    hostname_idx = hostname_idx + 2;
  }
  else
  {
    hostname_idx = uri;
  }

  char* path_idx = strstr(hostname_idx, ":");
  // ":"가 있는 경우 : "\0"으로 변환하고 hostname, path, port를 추출하고 설정
  if(path_idx != NULL)
  {
    *path_idx = '\0';
    sscanf(hostname_idx, "%s", hostname);
    sscanf(path_idx + 1, "%d%s", port, path);
  }
  // ":"가 없는 경우 : "/"(경로)를 찾아 설정
  else
  {
    path_idx = strstr(hostname_idx, "/");

    if(path_idx != NULL)
    {
      *path_idx = '\0';
      sscanf(hostname_idx, "%s", hostname); // 호스트 이름 설정
      *path_idx = '/';
      sscanf(path_idx, "%s", path); // 기본 경로로 설정
    }
    else
    {
      // ":"와 "/" 모두 없는 경우 : hostname만 설정
      sscanf(hostname_idx, "%s", hostname);
    }
  }

  return 0;
}
