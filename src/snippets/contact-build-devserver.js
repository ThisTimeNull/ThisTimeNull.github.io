  // webpack-dev-server 옵션 설정
  devServer: {
    compress: true,
    port: 3000,
    // 해당 항목 작성
    historyApiFallback: true,
    // 프록시 설정
    proxy: {
      // api로 시작하는 경로일 경우 : ex) /api/sub/chat/ws
      '/api': {
        // 요청 url앞에 타겟 붙여주기 : ex) 43.202.161.139:8080/api/sub/chat/ws
        target: '13.124.97.155:8080/',
        ws: true,
      },
    },
  },
