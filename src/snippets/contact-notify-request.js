// SSE - 데이터 변동 알림, 학부모가 친구추가 요청을 보낼 떄 사용, 테스트 X
// 부모가 post 요청으로 선생님에게 친구요청 전송.
export async function sendFriendRequest(teacherUserId) {
    const BACKEND_URL = process.env.REACT_APP_BACKEND_API_URL;
    const parentUserId = getUserId();

    try {
        // 요청할 URL
        const url = `http://${BACKEND_URL}/notify/send-data/${teacherUserId}`;

        // post 요청 옵션
        const options = {
            method: 'POST',
            headers: {
                // 유저 정보를 JSON형태로 보내기 위한 request
                "Content-Type": "application/json"
            },
            body: JSON.stringify({
                parentUserId: parentUserId
            }),
            // 캐시 방지
            cache: 'no-store',
            // 쿠키 방지
            credentials: 'omit'
        };

        // POST 요청
        const response = await fetch(url, options);

        // 응답 확인
        if (response.ok) {
            console.log('친구 요청 성공');
        } else {
            console.error('친구 요청 실패:', response.statusText);
        }
    } catch (error) {
        console.error('친구 요청에 오류가 있음:', error);
    }
}
