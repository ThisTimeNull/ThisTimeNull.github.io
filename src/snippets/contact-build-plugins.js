  // 플러그인 적용
  plugins: [
    new CleanWebpackPlugin(),
    // 번들링 파일을 주입할 대상 HTML 파일을 명시
    new HtmlWebpackPlugin({
      template: "./public/index.html",
    }),
    // dotenv-webpack 플러그인 사용
    new Dotenv(),
  ],
};
