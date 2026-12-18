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
}
