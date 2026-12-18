    async function deletePost(id: number, post: PostDataType) {
        const checkConfirmBeforeDelete = window.confirm('정말 지우시겠습니까?');

        // 사용자가 삭제를 결정하고, 게시물이 존재하면 삭제 프로세스 시작
        if(checkConfirmBeforeDelete && post && post.id) {
            const deleteResult = await del(`post/${id}`);
            if(deleteResult) {
                toast.success("게시글을 삭제 완료했습니다.");
                // 삭제되었음을 사용자가 확인하도록 post를 필터링해서 재렌더링
                setPosts([...posts].filter((p) => p.id !== post.id));
            } else {
                toast.error("게시글 삭제를 실패했습니다.");
            }
        }
    }
