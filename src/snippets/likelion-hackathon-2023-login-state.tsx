const [validated, setValidated] = useState(false);
// 유저api 정보가 잘 넘어왔는지에 대한 여부 상태관리
const [isValid, setIsValid] = useState(false);

// user데이터 변수
const [user, setUser] = useState({ email: "", password: "" });
const [errorMail, setErrorMail] = useState(errorMsg.empty);

function handleEmail(e: any) {
  // password 정보는 그냥 풀어서 넘기고, email은 입력된 데이터로 덮어씌우기
  setUser({ ...user, email: e.target.value });
  // 추후 변경
  setErrorMail(errorMsg.empty);
}

function handlePassword(e: any) {
  //email정보는 풀어서 그냥 넘기고, password는 들어온 데이터로 덮어쓰기
  setUser({ ...user, password: e.target.value });
}
