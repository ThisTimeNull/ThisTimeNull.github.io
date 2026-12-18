    # Socket.IO 초기화 (eventlet 사용, 모든 오리진 허용)
    socketio.init_app(app,
                     cors_allowed_origins="*",
                     async_mode='eventlet')
    
    # 데이터베이스 연결
    from app.utils.database import init_db
    init_db()
    
    # 블루프린트 등록
    from app.routes.main import main_bp
    from app.routes.docs import docs_bp, swaggerui_blueprint
    
    # 모든 라우트를 main_bp에 통합 - API 블루프린트들 제거
    app.register_blueprint(main_bp)
    app.register_blueprint(docs_bp)
    app.register_blueprint(swaggerui_blueprint)
    
    # Socket.IO 이벤트 등록
    from app.socket_events.handlers import register_all_events
    register_all_events(socketio)
