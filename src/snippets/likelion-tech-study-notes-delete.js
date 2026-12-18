    deleteNote: async (parent, { id }, { models }) => {
        try {
            // mongoose에서 findOneAndRemove가 사라진건가? : findOneAndRemove는 함수가 아니라고 로그 찍힘
            // 참고 : https://how-can-i.tistory.com/81
            await models.Note.findOneAndDelete({ _id : id });
            return true;
        } catch(error) {
            return false;
        }
    }
