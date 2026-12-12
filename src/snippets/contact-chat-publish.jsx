    function publish(chat) {
        if (!client.current.connected) {
            return;
        }
        client.current.publish({
            // sub/chat/{roomID}
            destination: '/pub/chat/sendMessage',
            // 구독한 쪽에서 이 부분에 대한 내용을 받습니다.
            // 형식에 맞게 수정해서 보내야 함
            body: JSON.stringify({ 
                type: "CHAT",
                hidden: 0,
                roomId: `${choosedUserRoomInfo.roomId}`,
                message: chat,
                sender: senderID,
                time: new Date().toLocaleTimeString("ko-KR", 
                {
                    hour: '2-digit',
                    minute: '2-digit'
                }),
            }),
        });
        setChat('');
    }
