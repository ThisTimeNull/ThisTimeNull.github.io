    async function deleteComment(): Promise<void> {
        const checkConfirmBeforeDelete = window.confirm('정말 지우시겠습니까?');

        // 사용자가 삭제를 결정하고, 게시물이 존재하면 삭제 프로세스 시작
        if(checkConfirmBeforeDelete && data.id) {
            const deleteResult = await del(`comment/${data.id}`);
            if(deleteResult) {  
                toast.success("댓글 삭제를 완료했습니다.");
                setter(prevs => prevs.filter(prev => prev.id !== data.id));
            } else {
                toast.error("댓글 삭제를 실패했습니다.");
            }
        }
    }
