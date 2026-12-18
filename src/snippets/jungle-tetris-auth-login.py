@main_bp.route('/login', methods=['GET', 'POST'])
def login():
    """로그인 페이지 (SSR + JWT)"""
    if request.method == 'GET':
        return render_template('login.html')
    
    # POST: 폼 처리
    try:
        user_id = request.form.get('user_id', '').strip()
        password = request.form.get('password', '')
        
        # 필수 필드 확인
        if not user_id or not password:
            flash('아이디와 비밀번호를 입력해주세요', 'error')
            return redirect(url_for('main.login'))
        
        # 사용자 조회
        user = User.find_by_user_id(user_id)
        if not user:
            flash('아이디 또는 비밀번호가 올바르지 않습니다', 'error')
            return redirect(url_for('main.login'))
        
        # 비밀번호 확인
        if not user.check_password(password):
            flash('아이디 또는 비밀번호가 올바르지 않습니다', 'error')
            return redirect(url_for('main.login'))
        
        # JWT 토큰 생성
        access_token = create_access_token(identity=user_id)
        refresh_token = create_refresh_token(identity=user_id)
        
        # 응답 생성 및 쿠키에 토큰 설정
        response = make_response(redirect(url_for('main.main')))
        set_access_cookies(response, access_token)
        set_refresh_cookies(response, refresh_token)
        
        # 성공 시
        return response
            
    except Exception as e:
        flash('로그인 처리 중 오류가 발생했습니다.', 'error')
        return redirect(url_for('main.login'))
