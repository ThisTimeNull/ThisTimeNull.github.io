    function onNext(e) {
        e.preventDefault();

        setChildren(prevState => [...prevState, {...childInfo}]);
        // 초기화
        setChildInfo({
            childName: "",
            childSchool: "",
            childClass: "",
            teacherName: ""
        });
        setTeacherInfo({
            teacherClass: "",
            teacherSchool: ""
        });
        setCurrentPage(prevState => prevState+1);
    };

    function renderButton(role) {
        let result = null;

        switch(role) {
            case "TEACHER":
                result = <StyledButton type='button' onClick={onSubmit}>{loading ? <Loading /> : "제출"}</StyledButton>;
                break;
            case "PARENT":
                const content = currentPage == childNum ? "제출" : "다음";
                result = <StyledButton type='button' onClick={currentPage == childNum ? onSubmit : onNext}>{loading ? <Loading /> : content}</StyledButton>;
                break;
            default:
                break;
        }

        return result;
    }
