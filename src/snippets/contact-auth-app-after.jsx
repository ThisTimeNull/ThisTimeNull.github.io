export default function App() {
  const [token, setToken] = useState(getToken());

  useEffect(() => {
    const storedTokenInStorage = getToken();
    // 만약 로그인을 통해 받아온 토큰값이 기존 스토리지의 토큰값과 다르면, 현재 app의 토큰값 상태 갱신
    if(storedTokenInStorage !== token) {
      setToken(storedTokenInStorage);
    }
  }, [token]);
