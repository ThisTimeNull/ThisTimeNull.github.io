// form validation 제출 함수
const handleSubmit = (event: any) => {
  const form = event.currentTarget;

  // 정보 기입이 제대로 이뤄져 있다면,
  if (form.checkValidity()) {
    // submitForm
    console.log("성공");
    /////////////////////////////////////////////////////////////////////////////////
    // 만약 유저 정보가 넘어오면 화면 전환하는 방식 채택
    // 우선, 그냥 라우팅
    setIsValid(true);
    navigate("/main");
  } else {
    console.log("실패");
    event.preventDefault();
    event.stopPropagation();
  }

  setValidated(true);
  event.preventDefault();
  event.stopPropagation();
};
