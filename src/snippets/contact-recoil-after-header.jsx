export const Header = () => {
    const [iconsState, setIconsState] = useRecoilState(IconsState);
    const setIsChatActive = useSetRecoilState(ChatActiveState);
    const [isHovered, setIsHovered] = useState(false);
    const setRoomsState = useSetRecoilState(RoomsState);
    const [isUpdatingNow, setIsUpdatingNow] = useState(false);
