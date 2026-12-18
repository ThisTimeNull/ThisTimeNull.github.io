            # 방 조회 및 점수 업데이트
            room = GameRoom.find_by_room_id(room_id)
            if room:
                room.update_participant_score(user.user_id, score)
                
                # 업데이트된 플레이어 점수를 방 내 모든 사용자에게 브로드캐스트
                players = [
                    {'user_id': p['user_id'], 'score': p.get('score', 0)} 
                    for p in room.participants
                ]
                
                socketio.emit('game:score_update', {
                    'players': players
                }, room=room_id)
