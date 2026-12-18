// 현재 위치를 추적한 후, 현재 위치를 중심점으로 옮기고, 스팟들의 마커를 찍어줍니다.
useEffect(
  () => {
    // 사용자 중심 위치로 지도 이동
    if (typeof myLocation !== "string") {
      // 만약 default값인 string("")이 아니라면(즉, 사용자 위치 객체가 넘어갔다면)
      mapRef.current = new naver.maps.Map("map", {
        center: new naver.maps.LatLng(
          myLocation.latitude,
          myLocation.longitude
        ),
        // 확대/축소 가능 여부
        zoomControl: true,
        // 초기 줌 설정
        zoom: 17,
      });

      // 주변 마커
      // eslint-disable-next-line array-callback-return
      otherLatLngs.map((object) => {
        var marker = new naver.maps.Marker({
          position: new naver.maps.LatLng(object.lat, object.lng),
          map: mapRef.current,
          icon: {
            url: filterMarkerImg(object.type),
            size: new naver.maps.Size(15, 15),
            scaledSize: new naver.maps.Size(15, 15),
          },
        });
        // 마커가 클릭되었을때
        markerClickEvent(marker);
      });
    }
  },
  // 사용자 위치가 바뀔때마다 재실행되는 함수
  // eslint-disable-next-line react-hooks/exhaustive-deps
  [mapRef, myLocation]
);
