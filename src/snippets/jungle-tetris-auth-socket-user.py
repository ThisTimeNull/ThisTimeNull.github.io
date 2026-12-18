def get_current_user_from_socket():
    """Socket.IO 요청에서 쿠키의 JWT 토큰으로 사용자 정보 조회"""
    try:
        # 쿠키에서 JWT 토큰 추출
        token = None
        if hasattr(request, 'cookies'):
            token = request.cookies.get('access_token')
        
        if not token:
            return None, "인증 토큰이 필요합니다"
        
        decoded = decode_token(token)
        user_id = decoded['sub']
        
        user = User.find_by_user_id(user_id)
        if not user:
            return None, "사용자를 찾을 수 없습니다"
        
        return user, None
        
    except Exception as e:
        current_app.logger.error(f"Get user from socket error: {str(e)}")
        return None, "인증 실패"
