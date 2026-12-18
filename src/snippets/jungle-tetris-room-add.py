    def add_participant(self, user_id, user_name):
        """참가자 추가"""
        if len(self.participants) >= 2:
            return False, "방이 가득 찼습니다"
        
        if any(p['user_id'] == user_id for p in self.participants):
            return False, "이미 참가한 사용자입니다"
        
        participant = {
            'user_id': user_id,
            'name': user_name,
            'joined_at': datetime.utcnow(),
            'score': 0,
            'status': 'ready'
        }
        
        self.participants.append(participant)
        self.save()
        return True, "방에 참가했습니다"
