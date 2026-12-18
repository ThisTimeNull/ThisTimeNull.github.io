def create_user_tokens(user_id, refresh_token_version):
    """JWT 토큰 생성 (공통 함수)"""
    access_token = create_access_token(
        identity=user_id,
        expires_delta=timedelta(minutes=15),
        additional_claims={'refresh_token_version': refresh_token_version}
    )
    refresh_token = create_refresh_token(
        identity=user_id,
        expires_delta=timedelta(hours=3),
        additional_claims={'refresh_token_version': refresh_token_version}
    )
