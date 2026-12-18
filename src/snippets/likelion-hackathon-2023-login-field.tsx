<Form.Group controlId={"formBasicEmail"}>
  <Form.Label
    className="sr-only my-3"
    style={{ fontWeight: "bold", letterSpacing: "1.5px" }}
  >
    Email address
  </Form.Label>
  {/* 이메일 중복 체크 : is-valid -> is-invalid주입시 feedback 내용 보여줌*/}
  <Form.Control
    className={`form-signup-email ${isValid ? "is-invalid" : ""}`}
    onChange={handleEmail}
    type={"email"}
    placeholder={"example@naver.com"}
    required
  />
  <Form.Control.Feedback type="invalid" className={"float-left"}>
    {/* 2가지 종류의 errorMail : 처음 로그인, 이미 회원가입 한 유저 */}
    {errorMail}
  </Form.Control.Feedback>
</Form.Group>
