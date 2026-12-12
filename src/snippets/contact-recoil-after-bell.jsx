export const Bell = ({ marginBottom = 0}) => { 
    const [iconsState, setIconsState] = useRecoilState(IconsState);
    const sseEvents = useRecoilValue(sseEventState);
    const [isBellClicked, setIsBellClicked] = useState(false);
