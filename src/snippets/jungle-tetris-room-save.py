    def save(self):
        """방 정보 저장"""
        db = get_db()
        doc = self.to_mongodb_doc()
        result = db.game_rooms.update_one(
            {'room_id': self.room_id},
            {'$set': doc},
            upsert=True
        )
        return result
