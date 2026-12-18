    async function handleSubmit() {
        const SENDING_DATA: POSTCommentProps = {
            content: textareaConetent,
            postId: Number(id),
            writeDate: formatDate(new Date()),
            email,
        }  

        const data = await post("comment", SENDING_DATA);
        // 백엔드 api 구조가 좀 달라서 지워줘야합니다
        delete SENDING_DATA.email;

        if(data) {
            toast.success("댓글을 생성하였습니다.");
            // 재렌더링 trigger
            setComments(prevComments => [
                ...prevComments, 
                {
                    ...SENDING_DATA,
                    user: {
                        email: email,
                        name: name,
                    },
                    id: Number(id),
                }
            ]);
        } else {
            toast.error("댓글 업로드에 실패했습니다.");
        }
        // 서버에 전송됐다고 생각하고 작성 내용 날리기
        setTextareaContent("");
    }
