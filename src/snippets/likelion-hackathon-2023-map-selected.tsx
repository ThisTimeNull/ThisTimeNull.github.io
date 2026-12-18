// 클릭된 마커의 사이즈를 키우는 함수
function setClickedMarker(marker: any) {
  // 만약 초기에 클릭되었거나, 이후부터는 현재 클릭된 마커와 담겨있는 마커값이 다르다면,
  if (!selectedMarker.current || selectedMarker.current !== marker) {
    // 초기값인 null이 넘어온 첫 경우엔
    if (!selectedMarker.current) {
      // 현재 마커의 사이즈를 키우고
      const icon = marker.getIcon();
      icon.size = new naver.maps.Size(30, 30);
      icon.scaledSize = new naver.maps.Size(30, 30);
      marker.setIcon(icon);
      // current값을 업데이트
      selectedMarker.current = marker;
    } else if (selectedMarker.current !== marker) {
      // 초기값이 넘어온게 아니라면, 이전값은 사이즈를 되돌리고, 현재 값의 사이즈를 키우는 방식 이용
      // 이전에 존재한 마커는 사이즈를 줄임
      const beforeIcon = selectedMarker.current.getIcon();
      beforeIcon.size = new naver.maps.Size(20, 20);
      beforeIcon.scaledSize = new naver.maps.Size(20, 20);
      selectedMarker.current.setIcon(beforeIcon);
      // 현재 클릭된 마커는 사이즈를 키우고
      const nowIcon = marker.getIcon();
      nowIcon.size = new naver.maps.Size(30, 30);
      nowIcon.scaledSize = new naver.maps.Size(30, 30);
      marker.setIcon(nowIcon);
      // selectedMarker의 current값을 지금 누른 마커로 변경
      selectedMarker.current = marker;
    }
  }
  const icon = marker.getIcon();
  icon.size = new naver.maps.Size(30, 30);
  icon.scaledSize = new naver.maps.Size(30, 30);
  marker.setIcon(icon);
}
