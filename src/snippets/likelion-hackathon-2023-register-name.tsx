<Form.Group controlId={"formBasicName"}>
  <Form.Label
    className="sr-only my-3"
    style={{ fontWeight: "bold", letterSpacing: "1.5px" }}
  >
    Name
  </Form.Label>
  <Form.Control
    className={"form-signup-input"}
    onChange={handleName}
    type={"text"}
    placeholder={"홍길동"}
    minLength={4}
    required
  />
  <Form.Control.Feedback type="invalid" className={"float-left"}>
    이름을 입력해주세요(3글자 이상입력)
  </Form.Control.Feedback>
</Form.Group>
