    async function fetchData(url: string, options: object = {}) {
        try {
            setLoading(true);
            const response = await fetch(`${BACK_URL}/${url}`, options);
            const data = await response.json();

            setLoading(false);
            // get, post, put, del 메서드를 통해서 외부로 보내지는 결과물(데이터)
            return data;
        } catch(error: any) {
            setLoading(false);  
            setFetchError(error);
        }
    }
