const path = require("path"); // output에서 사용할 path
// 사용할 플러그인 불러오기
const HtmlWebpackPlugin = require("html-webpack-plugin");
const { CleanWebpackPlugin } = require("clean-webpack-plugin");
// env 환경변수 처리 플러그인
const Dotenv = require("dotenv-webpack");

module.exports = {
  // mode: "development",
  // 최초 진입점
  entry: {
    main: "./src/index.js",
  },
  // 번들링 된 js 파일이 저장될 경로와 이름
  output: {
    filename: "bundle.js",
    path: path.resolve(__dirname, "/dist"),
  },
  resolve: {
    extensions: [".js", ".jsx", "..."],
  },
  // 설치한 loader를 설정
  module: {
    rules: [
      // 자바스크립트 파일들 바벨 처리
      {
        test: /\.(js|jsx|ts|tsx)$/, // 해당 파일명으로 끝나면 babel-loader가 처리
        exclude: /node_modules/, // node_modules는 대상에서 제외
        loader: "babel-loader", // 바벨 로더 추가
      },
