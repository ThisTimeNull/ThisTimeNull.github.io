// *방 여는 게 아니라 선생님 id당 알림받을 구역을 열어놓는 func
// add-info 작성 후, sse구독을 위해선 notify/subscribe/{userId} api가 필요
export const openSseArea = (teacherUserId) => {
    const BACKEND_URL = process.env.REACT_APP_BACKEND_API_URL;

    try {
        // SSE 연결을 위한 EventSource 생성
        const eventSource = new EventSource(`http://${BACKEND_URL}/notify/subscribe/${teacherUserId}`);
        console.log(eventSource);
        return eventSource;
    } catch (error) {
        // 오류 처리
        console.error('Error opening SSE area:', error);
    }
}
