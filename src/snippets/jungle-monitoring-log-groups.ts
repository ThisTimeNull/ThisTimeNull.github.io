// 그룹 계산 유틸: 전체 그룹(정렬 포함)을 반환
export function computeGroups(items: LogEntry[]): ExtendedGroup[] {
  const map = new Map<string, LogEntry[]>();

  for (const it of items) {
    // 로그 레벨과 메시지를 함께 사용하여 그룹화 키 생성
    // 로그 레벨이 같아야 같은 그룹에 포함됨
    const normalizedMessage = normalizeMessage(it.message || '') || 'other';
    const level = (it.level || 'INFO').toUpperCase();
    const key = `${level}|${normalizedMessage}`;
    const arr = map.get(key) || [];
    arr.push(it);
    map.set(key, arr);
  }

  const levelPriority = (lvl?: string) => {
    if (!lvl) return 99;
    const L = lvl.toUpperCase();
    if (L === 'ERROR') return 0;
    if (L === 'WARN' || L === 'WARNING') return 1;
    if (L === 'DEBUG') return 2;
    if (L === 'INFO') return 3;
    return 99;
  };

  const arr: ExtendedGroup[] = Array.from(map.entries()).map(([k, v]) => {
    const primary = v.reduce((best: string | null, it) => {
      if (!best) return it.level || null;
      return levelPriority(it.level) < levelPriority(best) ? it.level : best;
    }, null as string | null);

    // 그룹의 첫 번째 메시지에서 title 추출 (원본 메시지 기반)
    const title = extractTitleFromMessage(v[0]?.message || k);

    return {
      key: k,
      title,
      items: v,
      primaryLevel: primary || 'INFO',
      primaryPriority: levelPriority(primary || 'INFO'),
    };
  });

  arr.sort((a: ExtendedGroup, b: ExtendedGroup) => {
    // 1차: 로그 레벨 우선순위
    if (a.primaryPriority !== b.primaryPriority) return a.primaryPriority - b.primaryPriority;
    // 2차: 메시지 발생 횟수 (많을수록 먼저)
    return b.items.length - a.items.length;
  });

  return arr;
}
