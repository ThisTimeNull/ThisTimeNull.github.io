                result.update({
                    'message': '게임이 종료되었습니다',
                    'status': 'finished',
                    'final_scores': scores,
                    'winner': winner['user_id'],
                    'is_draw': len([p for p in room.participants if p.get('score', 0) == winner.get('score', 0)]) > 1
                })
                # 게임 종료 결과를 방 내 모든 사용자에게 브로드캐스트
                socketio.emit('game:end', result, room=room_id)
            else:
                # waiting 상태를 game:end 응답에 포함 (별도 이벤트 emit하지 않음)
                result.update({
                    'message': '상대방이 게임을 완료하기를 기다리는 중...',
                    'status': 'waiting',
                })
                emit('game:end', result)
