export async function getPost(id: string, token: string): Promise<PostDataType> {
    try {
        const response = await fetch(`${BACK_URL}/post/${id}`, {
            method: "GET",
            headers: {
                "Authorization": token
            }
        });

        if(!response.ok) {
            throw new Error(`Failed to fetch post data. Status: ${response.status}`);
        }

        // 백으로부터 데이터를 잘 들고 왔을 때, json화 시킨 게시물 데이터
        const data = await response.json();
        return data;
    } catch(error: any) {
        throw new Error(`Error in getPost: ${error.message}`);
    }
}
