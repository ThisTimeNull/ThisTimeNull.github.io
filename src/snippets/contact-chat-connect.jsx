    function connect() {
        // useRef안에 Client객체 넣어서 랜더링과 분리해서 관리
        client.current = new Client({
            brokerURL: BROKER_URL,
            reconnectDelay: 5000, // 5초마다 자동 재연결
            // 연결이 성공적이라면
            onConnect: () => {
                subscribe(); // 연결 성공 시 구독하는 로직 실행
            }
        });
        // 연결 활성화
        client.current.activate();
        console.log("연결 완료");
    }
