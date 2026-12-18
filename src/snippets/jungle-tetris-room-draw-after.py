                # 사용자 통계 업데이트
                is_draw = len([p for p in room.participants if p.get('score', 0) == winner.get('score', 0)]) > 1
                for participant in room.participants:
                    participant_user = User.find_by_user_id(participant['user_id'])
                    if participant_user:
                        if is_draw:
                            game_result = 'draw'
                        else:
                            is_winner = participant['user_id'] == winner['user_id']
                            game_result = 'win' if is_winner else 'loss'
                        participant_user.update_stats(
                            score_gained=participant.get('score', 0),
                            game_result=game_result
                        )
