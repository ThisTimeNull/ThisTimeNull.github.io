// window객체 안의 naver의 타입을 any로 설정 : 오류가 안나게끔
declare global {
  interface Window {
    naver: any;
  }
}
