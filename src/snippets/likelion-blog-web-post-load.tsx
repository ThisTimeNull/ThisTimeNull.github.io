    useEffect(() => {
        async function getPost() {
            if(params.id) {
                const data:PostDataType = await get(`post/${params.id}`);
                setPosting(data);
                setContent(data.content);
                setTitle(data.title);
                setCategory(data.category);
            }
        }

        getPost();
        
    // url의 id값이 변경될때 다시 호출
    // eslint-disable-next-line react-hooks/exhaustive-deps
    }, [params.id]);
