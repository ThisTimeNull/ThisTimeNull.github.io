// form validation 제출 함수
const handleSubmit = (event: any) => {
  const form = event.currentTarget;
  // 제대로 정보 기입을 했는지 확인하는 if문 - 만약 잘 작성이 안 되어있다면,
  if (form.checkValidity === false) {
    event.preventDefault();
    event.stopPropagation();
  } else {
    // 옳게 작성되었다면, isValid를 true로 설정
    setValidated(true);
  }

  setValidated(true);
  event.preventDefault();
  event.stopPropagation();
};
