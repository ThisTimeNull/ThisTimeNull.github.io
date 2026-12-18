  // 캐시 버퍼 & 크기
  char cache_data_buffer[MAX_OBJECT_SIZE];
  int cache_data_size = 0;

  Rio_readinitb(&rio, fd);
  Rio_readlineb(&rio, buf, MAXLINE);
  printf("Request headers:\n");
  printf("%s", buf);
  sscanf(buf, "%s %s %s", method, uri, version);

  /* 캐시에서 먼저 찾기 */
  if(cache_find(&cache, uri, cache_data_buffer, &cache_data_size))
  {
    // 캐시 히트
    Rio_writen(fd, cache_data_buffer, cache_data_size);
    return;
  }
  
  /* 캐시 미스 -> 서버에 요청 전달해서 응답 받아오기 */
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
  Rio_writen(server_fd, http_header, strlen(http_header)); // 재구성한 요청 헤더를 서버로 전송

  size_t temp = rio_readlineb(&server_rio, buf, MAXLINE);
  /* 서버 응답을 클라이언트에 전송하고 캐시에 저장 */
  while(temp != 0)
  {
    Rio_writen(fd, buf, temp);

    // 캐시 버퍼에 응답 저장
    if(cache_data_size + temp <= MAX_OBJECT_SIZE)
    {
      memcpy(cache_data_buffer + cache_data_size, buf, temp);
      cache_data_size += temp;
    }

    temp = rio_readlineb(&server_rio, buf, MAXLINE);
  }

  /* 캐시 저장 */
  if(cache_data_size <= MAX_OBJECT_SIZE)
  {
    cache_insert(&cache, uri, cache_data_buffer, cache_data_size);
  }

  /* 연결 종료 */
  Close(server_fd);
}
