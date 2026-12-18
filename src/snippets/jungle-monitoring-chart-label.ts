export function formatChartTimeLabel(date: Date, interval: string): string {
  const hour = date.getHours().toString().padStart(2, '0');
  const minute = date.getMinutes().toString().padStart(2, '0');
  const second = date.getSeconds().toString().padStart(2, '0');
  const month = String(date.getMonth() + 1).padStart(2, '0');
  const day = String(date.getDate()).padStart(2, '0');

  // 초 단위 간격 (20초, 30초, 45초): 시:분:초 표시
  if (['20s', '30s', '45s'].includes(interval)) {
    return `${hour}:${minute}:${second}`;
  }
  // 매우 짧은 간격 (1분~3분): 시:분 표시
  else if (['1m', '3m'].includes(interval)) {
    return `${hour}:${minute}`;
  }
  // 짧은 간격 (7분~25분): 시:분 표시
  else if (['7m', '9m', '12m', '25m'].includes(interval)) {
    return `${hour}:${minute}`;
  }
  // 중간 간격 (2시간~12시간): 시간만 표시
  else if (['2h', '3h', '4h', '12h'].includes(interval)) {
    return `${hour}h`;
  }
  // 긴 간격 (1일 이상): 월/일 HH:mm 표시
  else {
    return `${month}/${day} ${hour}:${minute}`;
  }
}
