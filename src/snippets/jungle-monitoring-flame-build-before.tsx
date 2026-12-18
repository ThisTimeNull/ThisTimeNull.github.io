    // 루트 스팬 찾기
    const rootSpan = spans.find((s) => !s.parent_span_id);
    if (!rootSpan) return { flameBlocks: [], maxDepth: 0 };

    const blocks: FlameBlock[] = [];
    let maxDepthFound = 0;

    // 루트 스팬의 시작 시간과 duration을 기준으로 사용
    const rootStartTime = new Date(rootSpan.timestamp).getTime();
    const rootDuration = rootSpan.duration_ms;

    // 재귀적으로 블록 생성
    const buildBlocks = (span: SpanItem, depth: number) => {
      maxDepthFound = Math.max(maxDepthFound, depth);

      // 스팬의 실제 시작 시간을 기준으로 offset 계산
      const spanStartTime = new Date(span.timestamp).getTime();
      const spanDuration = span.duration_ms;

      // 루트 스팬 기준으로 상대적 위치와 너비 계산
      const startOffset = (spanStartTime - rootStartTime) / rootDuration;
      const widthRatio = spanDuration / rootDuration;

      // 현재 스팬의 블록 추가
      blocks.push({
        span,
        depth,
        startOffset,
        widthRatio,
      });

      // 자식 스팬들 찾기
      const children = spans.filter((s) => s.parent_span_id === span.span_id);

      // 자식들을 재귀적으로 처리
      children.forEach((child) => {
        buildBlocks(child, depth + 1);
      });
    };
