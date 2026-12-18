    JWT_SECRET_KEY = os.getenv('JWT_SECRET_KEY', 'jwt-secret-key-change-this')
    JWT_ACCESS_TOKEN_EXPIRES = timedelta(hours=2)  # 2시간
    JWT_REFRESH_TOKEN_EXPIRES = timedelta(days=7)    # 7일
    JWT_ALGORITHM = 'HS256'
    
    # JWT 쿠키 설정
    JWT_TOKEN_LOCATION = ['cookies', 'headers']  # 쿠키와 헤더 둘 다 지원
    JWT_COOKIE_SECURE = False  # 개발환경에서는 False, 프로덕션에서는 True
    JWT_COOKIE_CSRF_PROTECT = False  # CSRF 보호 비활성화 (개발용)
    JWT_ACCESS_COOKIE_NAME = 'access_token'
    JWT_REFRESH_COOKIE_NAME = 'refresh_token'
    JWT_ACCESS_COOKIE_PATH = '/'
    JWT_REFRESH_COOKIE_PATH = '/'
