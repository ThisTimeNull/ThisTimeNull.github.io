export const Main = () => {
    const [isFirst, setIsFirst] = useState(true);
    const [iconsState, setIconsState] = useState({
        chatList: false,
        peopleList: true,
        setProfile: false,
        house: false
    });
    // 채팅치는 공간 상태관리
    const [isChatContentActive, setIsChatContentActive] = useState(false);
    // 서버로부터 받아온 데이터라고 가정 : dummy data
    const USERS = users;

    const closeModal = () => {
        setIconsState(()=> ({
            chatList: true,
            peopleList: false,
            setProfile: false,
            house: false,
        }));
    };

    return (
        <>
            <Container>
                {/* 헤더 */}
                <Header setIsChatContentActive={setIsChatContentActive} setIconsState={setIconsState} iconsState={iconsState} />
