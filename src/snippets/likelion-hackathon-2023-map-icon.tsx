// 넘어온 객체의 type에 따라 이미지 변경하는 함수
function filterMarkerImg(markerType: any) {
  // 마커가 넘어왔을때 해당 이미지 옵션에 따라 이미지 분류
  switch (markerType) {
    case "bench":
      return "./img/bench.png";
    case "starbucks":
      return "./img/starbucks.png";
    case "jungja":
      return "./img/jungja.png";
    default:
      return "./img/default.png";
  }
}
