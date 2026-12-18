// 주변 마커
// eslint-disable-next-line array-callback-return
filteredRest.map((object) => {
  var marker = new naver.maps.Marker({
    position: new naver.maps.LatLng(object.lat, object.lng),
    map: mapRef.current,
    icon: {
      url: filterMarkerImg(object.type),
      size: new naver.maps.Size(25, 25),
      scaledSize: new naver.maps.Size(25, 25),
    },
  });
  // 마커가 클릭되었을때
  naver.maps.Event.addListener(marker, "click", function (e: any) {
    const mapLatLng = new naver.maps.LatLng(
      Number(marker.position._lat),
      Number(marker.position._lng)
    );
    // 선택한 마커로 부드럽게 이동
    mapRef.current.panTo(mapLatLng);
    // 클릭된 마커의 사이즈 변화, 현재 클릭된 마커 업데이트(한 마커만 클릭됨을 표현)
    setClickedMarker(marker);
    setCurrentPlace(object);
    setOpen(true);
  });
});
