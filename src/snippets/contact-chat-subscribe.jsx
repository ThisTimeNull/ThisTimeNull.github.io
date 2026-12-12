    function subscribe() {
        console.log(choosedUserRoomInfo.roomId);

        // sub/chat/{roomID}
        client.current.subscribe(`/queue/chat/room/${choosedUserRoomInfo.roomId}`, (datafromServer) => {
            // 웹소켓 자체가 비동기적으로 작동하므로 내부에 비동기 함수가 탑재된 라이브러리
            const message = JSON.parse(datafromServer.body);

            // 서버로부터 넘어온 채팅을 다시 풀어서 새로운 객체로 만들어서 넣어줌으로써 연결성 약화
            setChatList((previousChatList) => {
                // hidden값 체크
                if(message.hidden === 1) {
                    setaccumulatedWarning((prevState) => prevState+1);
                }

                return [ ...previousChatList, {...message} ];
            });

        });
    }
