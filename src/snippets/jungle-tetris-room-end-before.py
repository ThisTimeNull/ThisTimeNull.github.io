            # 최종 점수 업데이트
            room.update_participant_score(user.user_id, final_score)
            # 모든 플레이어가 게임을 마쳤는지 확인
            all_finished = all(p.get('score', 0) > 0 for p in room.participants)
            result = {
                'room_id': room_id,
                'your_score': final_score,
                'all_finished': all_finished
            }
