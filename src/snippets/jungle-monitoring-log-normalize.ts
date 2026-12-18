// 간단한 메시지 정규화: 소문자, 숫자/헥스/특수문자 제거, 공백 축약, 길이 제한
function normalizeMessage(msg: string): string {
  // Traceback인 경우 Exception 타입으로 정규화
  if (msg.includes('Traceback') || msg.includes('File "')) {
    const exceptionType = extractExceptionType(msg);
    if (exceptionType) {
      return `traceback ${exceptionType}`.toLowerCase();
    }
  }

  // 콜론(:)이 있으면 콜론 앞부분만 추출 (e.g., "Full request data: {...}" -> "Full request data")
  // 이를 통해 내용만 다른 같은 종류의 로그들을 함께 그룹화
  const beforeColon = msg.split(':')[0].trim();

  // 콜론 앞부분이 있으면 그것을 기준으로 정규화
  const baseMessage = beforeColon || msg;

  return baseMessage
    .toLowerCase()
    .replace(/0x[a-f0-9]+/gi, ' ') // hex
    .replace(/\d+/g, ' ') // numbers
    .replace(/[^a-z0-9\s]/gi, ' ') // punct
    .replace(/\s+/g, ' ')
    .trim()
    .slice(0, 120);
}
