@main_bp.route('/logout', methods=['POST', 'GET'])
def logout():
    """로그아웃"""
    session.clear()  # 모든 세션 데이터 삭제
    
    # 응답 생성 및 JWT 쿠키 삭제
    response = make_response(redirect(url_for('main.login')))
    unset_jwt_cookies(response)
    
    flash('로그아웃되었습니다.', 'success')
    return response
