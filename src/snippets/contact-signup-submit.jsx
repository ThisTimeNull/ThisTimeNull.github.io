    async function onSubmit(e) {
        e.preventDefault(); 
        setChildren(prevState => [...prevState, {...childInfo}]);
        setLoading(!loading);

        let finalDataStructureBeforeSending = {};
        if(extraInfo.role === "TEACHER") {
            finalDataStructureBeforeSending = {...finalDataStructureBeforeSending, role: extraInfo["role"], ...teacherInfo };
        } else {
            finalDataStructureBeforeSending = { ...finalDataStructureBeforeSending, role: extraInfo["role"], childNum, children: [...children, {...childInfo}] }
        }

        // 성공한 경우
        const result = postAddInfo({
            method: "POST",
            headers: {
                "Authorization": `${getToken()}`,
                "Content-Type": "application/json"
            },
            body: JSON.stringify(finalDataStructureBeforeSending)
        })

        if(result) {
            // 2.5초의 지연시간 유도 : 서버에 post이후 SSE 연동하는데 시간이 좀 필요하기에
            setTimeout(async () => {
                setLoading(!loading);

                ToastifySuccess("추가 정보 입력 완료");
                // 모달창 닫기
                setIsFirst(false);
                setIsOpen(false);
                // 로컬스토리지 상의 role값 변경
                setRole(extraInfo.role);

                if(getRole() === "PARENT") {
                    const teacherIds = await findTeachers();
                    
                    for(let i=0; i<teacherIds.length; i++) {
                        await sendFriendRequest(teacherIds[i]);
                    }
                }
            }, 2500);
        } else {
            ToastifyError("에러 발생. 다시 시도해주세요");
        }
    };
