    const onSubmit = async (e: React.FormEvent<HTMLFormElement>) => {
        e.preventDefault();

        if(posting && params.id) {
            const data = await put("post", {
                id: params.id,
                title,
                content,
                email,
                writeDate: formatDate(new Date()),
                likes: posting?.like,
                views: posting?.views,
                category,
            });

            if(data) {
                toast.success("게시물을 수정하였습니다.");
                // 메인 화면으로 다시 이동
                navigate("/");
            } else {
                toast.error("게시물 수정을 실패하였습니다.");
            }
        } else {
            const data = await post("post", {
                title,
                content,
                email,
                writeDate: formatDate(new Date()),
                category,
            });

            if(data) {
                toast.success("게시물을 생성하였습니다.");
                // 메인 화면으로 다시 이동
                navigate("/");
            } else {
                toast.error("게시물 업로드를 실패하였습니다.");
            }
        }
    }
