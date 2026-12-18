    @socketio.on('connect')
    def handle_connect(auth):
        """클라이언트 연결 시 (쿠키 기반 JWT 인증)"""
        try:
            # 쿠키에서 JWT 토큰 추출
            token = None
            
            # request.cookies에서 access_token 추출
            if hasattr(request, 'cookies'):
                token = request.cookies.get('access_token')
            
            # 쿠키에서 토큰을 찾지 못한 경우 auth 파라미터 확인 (fallback)
            if not token and auth and isinstance(auth, dict) and 'token' in auth:
                token = auth['token']
            
            # JWT 기반 인증 확인
            user, error = authenticate_socket_jwt(token)
            
            if error:
                current_app.logger.warning(f"Socket connection denied: {error}")
                emit('error', {'type': 'AUTH_ERROR', 'message': error})
                disconnect()
                return False
            
            # 연결 성공
            current_app.logger.info(f"User {user.user_id} connected via socket")
            emit('connect_success', {
                'user_id': user.user_id,
                'name': user.name,
                'message': '서버에 연결되었습니다'
            })
