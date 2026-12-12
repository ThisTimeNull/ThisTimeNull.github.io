      // css 처리
      {
        // css파일 확장자
        test: /\.css$/,
        // 로더가 2개 이상일 때 해당 파일에 적용할 로더의 배열
        use: ["style-loader", "css-loader"],
      },
      // 이미지 파일 로더
      {
        test: /\.(png|jpe?g|gif|svg|webp|jfif)$/i,
        use: {
          loader: 'file-loader',
          options: {
            // <파일 이름.확장자> 옵션 설정
            name: '[name].[ext]',
          },
        },
      }
    ],
  },
