    @app.route('/health')
    def health_check():
        """헬스 체크 엔드포인트"""
        try:
            # 데이터베이스 연결 확인
            from app.utils.database import get_db
            db = get_db()
            db.command('ping')
            
            return jsonify({
                'status': 'healthy',
                'timestamp': datetime.utcnow().isoformat(),
                'database': 'connected',
                'version': '1.0.0'
            })
        except Exception as e:
            app.logger.error(f"Health check failed: {str(e)}")
            return jsonify({
                'status': 'unhealthy',
                'error': str(e),
                'timestamp': datetime.utcnow().isoformat()
            }), 503
