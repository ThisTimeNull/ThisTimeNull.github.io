    @socketio.on('room:join')
    def handle_room_join(data):
        """방 참가 (쿠키 기반 JWT 인증)"""
        try:
            # 쿠키에서 JWT 토큰으로 사용자 인증
            user, error = get_current_user_from_socket()
            if error:
                emit('error', {'type': 'AUTH_ERROR', 'message': error})
                return
            room_id = data.get('room_id')
            if not room_id:
                emit('error', {'type': 'VALIDATION_ERROR', 'message': '방 번호가 필요합니다'})
                return
            # 방 조회
            room = GameRoom.find_by_room_id(room_id)
            if not room:
                emit('error', {'type': 'ROOM_NOT_FOUND', 'message': '존재하지 않는 방입니다'})
                return
            # Socket.IO 방에 참가
            join_room(room_id)

            # 참가자 수가 2명이 되면 서버가 자동으로 게임 시작 알림을 브로드캐스트
            if len(room.participants) == 2:
                # 게임 시작 처리 (room.start_game() 등 필요시 호출)
                if hasattr(room, 'start_game'):
                    room.start_game()
                players = [{'name': p['name'], 'user_id': p['user_id'], 'score': 0} for p in room.participants]
                socketio.emit('game:start', {
                    'players': players,
                    'game_time': 60  # 60초 게임
                }, room=room_id)
