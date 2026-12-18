    // 첫 렌더링인 경우에만 실행하는 부분
    useEffect(() => {
        async function getPostList() {
            const data:PostDataType[] = await get("post");
            setPosts(data);
        }
        
        getPostList();
    // eslint-disable-next-line react-hooks/exhaustive-deps
    }, []);
