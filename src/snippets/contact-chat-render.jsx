                        chatsHistory?.map((messageObject,idx) => {
                            const isAggressive = messageObject.hidden;
                            const isMine = parseInt(messageObject.sender) == senderID;
                        
                            return (
                                <div key={idx}>
                                    {   
                                        isAggressive === 0 ? (
                                            <ChatContentDivWrapper key={idx} $ismine={isMine}>
                                                <ChatContentDiv $ismine={isMine}>
                                                    {messageObject.message}
                                                </ChatContentDiv>
                                                <ChatTimeDiv $ismine={isMine}>
                                                    {messageObject.time}
                                                </ChatTimeDiv>       
                                            </ChatContentDivWrapper>
                                        ) : (
                                            <ChatContentDivWrapper key={idx} $ismine={isMine}>
                                                <AggressvieContentDiv>
                                                    {
                                                        isMine ? messageObject.message : "공격적 발언 감지"
                                                    }
                                                </AggressvieContentDiv>
                                                <ChatTimeDiv $ismine={isMine}>
                                                    {messageObject.time}
                                                </ChatTimeDiv>
                                            </ChatContentDivWrapper>
                                        )
                                    }
