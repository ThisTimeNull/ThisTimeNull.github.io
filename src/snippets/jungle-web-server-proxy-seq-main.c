  while(1)
  {
    client_len = sizeof(client_addr);
    connection_fd = Accept(listen_fd, (SA *)(&client_addr), &client_len);
    Getnameinfo((SA *)(&client_addr), client_len, hostname, MAXLINE, port, MAXLINE, 0);

    printf("Accepted connection from (%s, %s)\n", hostname, port);

    doit(connection_fd);
    Close(connection_fd);
  }
