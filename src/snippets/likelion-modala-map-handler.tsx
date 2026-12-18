export default function Carousel({ data, currentLocationHandler }: CarouselPropsType) {
  const containerRef = useRef(null);

  function onClickHandler(selectedLocation: SelectedLocationType) {
    currentLocationHandler(selectedLocation);
  }
