    # Socket.IO와 함께 서버 실행
    socketio.run(
        app,
        host=host,
        port=port,
        debug=debug
    )
