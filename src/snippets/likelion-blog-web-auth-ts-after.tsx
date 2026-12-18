export function AuthContextProvider({children}: UserAuthProps) {
    const [authToken, setAuthToken] = useState<any>("");
    const [userEmail, setUserEmail] = useState("");
