@main_bp.route('/multi')
@jwt_required()
def multi():
    """방 생성 (JWT 인증) : 테트리스 게임화면으로 이동"""
    user_id = get_jwt_identity()
    user = User.find_by_user_id(user_id)
    
    if not user:
        flash('사용자를 찾을 수 없습니다.', 'error')
        return redirect(url_for('main.login'))
    
    # 사용자 최고 점수 조회 (solo_high_score)
    high_score = user.solo_high_score if hasattr(user, 'solo_high_score') else 0
    return render_template('multi.html', user_name=user.name, user_high_score=high_score, socket_url=current_app.config['SOCKET_URL'])
