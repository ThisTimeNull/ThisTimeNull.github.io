int parse_uri(char *uri, char *filename, char *cgiargs)
{
  char* ptr;

  // 정적 컨텐츠
  if(!strstr(uri, "cgi-bin"))
  {
    // 정적 컨텐츠의 경우엔 굳이 cgiargs를 설정할 필요가 없음
    strcpy(cgiargs, ""); // strcpy : 문자열 복사 함수
    strcpy(filename, ".");
    strcat(filename, uri);

    // 디폴트 파일(루트 경로) 설정
    if(uri[strlen(uri) - 1] == '/')
    {
      // 이 경우 파일을 home.html로 설정
      strcat(filename, "home.html");
    }

    return 1;
  }
  // 동적 컨텐츠
  else
  {
    // uri에서 CGI 인자 추출
    ptr = strchr(uri, '?');

    // CGI 인자가 있는 경우
    if(ptr)
    {
      strcpy(cgiargs, ptr + 1);
      *ptr = '\0';  // uri에서 쿼리 스트링 제거
    }
    else
    {
      strcpy(cgiargs, "");
    }

    strcpy(filename, ".");
    strcat(filename, uri);  // 이제 uri는 /cgi-bin/adder만 포함

    return 0;
  }
}
