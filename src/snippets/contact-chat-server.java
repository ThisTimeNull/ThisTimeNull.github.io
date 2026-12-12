    @MessageMapping("/chat/sendMessage")
    public void sendMessage(@Payload ChatDto chat) {
        log.debug("서버에서 메세지 분석 중..."); // 서버로의 송신 OK

        // AI 필터링
        String message = chat.getMessage(); // 채팅 메세지 추출
        boolean isHidden = chatService.checkMessage(message); // 검출 값 가져오기
        chat.setHidden(isHidden ? 1 : 0); // hidden 값 설정

//        String roomId = chatRoomController.createRoom(chat.getSender(), chat.getRecipient());
//        chat.setRoomId(roomId);

        chatService.saveChat(chat);

        log.debug("\"{}\" 분석 결과 {}입니다. /queue/chat/room/{} 으로 브로드캐스팅합니다.", chat.getMessage(), chat.getHidden(), chat.getRoomId());
        template.convertAndSend("/queue/chat/room/" + chat.getRoomId(), chat); // 메세지 발행
    }
