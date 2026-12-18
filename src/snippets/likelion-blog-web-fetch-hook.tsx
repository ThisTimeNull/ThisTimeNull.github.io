export default function useFetch() {
    const [loading, setLoading] = useState<boolean>(false);
    const [fetchError, setFetchError] = useState<string>("");
    // 전역상태(context)로부터 토큰 정보를 가지고 옵니다 | 객체구조분해할당
    const { token: { authToken } } = useContext(AuthContext);

    async function fetchData(url: string, options: FetchOptionsType) {
        try {
            setLoading(true);
            const response = await fetch(`${BACK_URL}/${url}`, options);
            let data = null;

            if(options.method === "DELETE") {
                data = "삭제 성공";
            } else {
                data = await response.json();
            }

            setLoading(false);
            // get, post, put, del 메서드를 통해서 외부로 보내지는 결과물(데이터)
            return data;
        } catch(error: any) {
            setLoading(false);  
            setFetchError(error);
        }
    }

    async function get(url: string, options: FetchOptionsType = { 
        method: "GET", 
        headers: { 
            "Authorization": authToken, 
        } 
    }) {
        return await fetchData(url, {
            ...options,
        });
    }
