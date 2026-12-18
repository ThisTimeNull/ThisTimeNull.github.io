  while(1)
  {
    client_len = sizeof(client_addr);
    int* connection_fd = Malloc(sizeof(int)); // 클라이언트와 연결된 소켓의 파일 디스크립터를 저장할 포인터 : 매 스레드마다 독립적인 메모리 공간 사용

    if(connection_fd == NULL)
    {
      fprintf(stderr, "Error: Unable to allocate memory for connection_fd\n");
      continue;
    }

    *connection_fd = Accept(listen_fd, (SA *)(&client_addr), &client_len);
    Getnameinfo((SA *)(&client_addr), client_len, hostname, MAXLINE, port, MAXLINE, 0);

    printf("Accepted connection from (%s, %s)\n", hostname, port);

    Pthread_create(&tid, NULL, thread, connection_fd);
    // doit(connection_fd);
    // Close(connection_fd);
  }
