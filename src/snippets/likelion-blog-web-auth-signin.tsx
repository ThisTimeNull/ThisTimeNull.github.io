    async function onSubmit(e: React.FormEvent<HTMLFormElement>) {
      e.preventDefault();
      
      const SENDING_DATA: SubmitDataType = {
        email: formEmail,
        password: password,
      }

      const data: ResponseDataType = await post("auth/signin", SENDING_DATA);

      if(data.token) {
          toast.success("로그인에 성공했습니다");
          // 유저의 토큰과 이메일을 전역상태 관리에 올리기
          setAuthToken(data.token);
          setEmail(data.email);
          setName(data.name);
          // 응답으로 넘어온 토큰이 존재하면 context 상태관리에 토큰값 전달
          navigate("/");
      } else {
        toast.error("회원가입을 우선 해주세요!");
      }
    }
