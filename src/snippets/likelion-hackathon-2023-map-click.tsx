// 마커들의 클릭 이벤트를 설정하는 함수
function markerClickEvent(marker: any) {
  // 스팟 마커가 클릭되었을때의 이벤트
  naver.maps.Event.addListener(marker, "click", function (e: any) {
    const mapLatLng = new naver.maps.LatLng(
      Number(marker.position._lat),
      Number(marker.position._lng)
    );
    // 선택한 마커로 부드럽게 이동
    mapRef.current.panTo(mapLatLng);
    // 클릭된 마커의 사이즈 변화, 현재 클릭된 마커 업데이트(한 마커만 클릭됨을 표현)
    setClickedMarker(marker);
  });
}
