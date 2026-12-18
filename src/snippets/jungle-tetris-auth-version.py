    def increment_refresh_token_version(self):
        """리프레시 토큰 버전 증가 (로그아웃 처리)"""
        self.refresh_token_version += 1
        self.save()

    def is_refresh_token_valid(self, token_issued_at):
        """리프레시 토큰이 유효한지 확인"""
        if not self.refresh_token_issued_at or not token_issued_at:
            return False
        return token_issued_at >= self.refresh_token_issued_at
