    // 루트 스팬 찾기
    const rootSpan = spans.find((s) => !s.parent_span_id);
    if (!rootSpan) {
      return { flameBlocks: [], maxDepth: 0 };
    }

    // 모든 스팬 ID 목록 생성
    const spanIds = new Set(spans.map((s) => s.span_id));

    const blocks: FlameBlock[] = [];
    let maxDepthFound = 0;

    // 전체 트레이스의 시작 시간과 종료 시간 계산
    const allStartTimes = spans.map((s) => new Date(s.timestamp).getTime());
    const allEndTimes = spans.map((s) => new Date(s.timestamp).getTime() + s.duration_ms);

    const traceStartTime = Math.min(...allStartTimes);
    const traceEndTime = Math.max(...allEndTimes);
    const traceDuration = traceEndTime - traceStartTime;

    // 재귀적으로 블록 생성
    const buildBlocks = (span: SpanItem, depth: number) => {
      maxDepthFound = Math.max(maxDepthFound, depth);

      const spanStartTime = new Date(span.timestamp).getTime();
      const spanDuration = span.duration_ms;

      const startOffset = (spanStartTime - traceStartTime) / traceDuration;
      const widthRatio = spanDuration / traceDuration;

      const block: FlameBlock = {
        span,
        depth,
        startOffset,
        widthRatio,
      };

      blocks.push(block);

      const directChildren = spans.filter((s) => s.parent_span_id === span.span_id);

      const adoptedChildren =
        span.span_id === rootSpan.span_id
          ? spans.filter((s) => s.parent_span_id && !spanIds.has(s.parent_span_id))
          : [];

      const children = [...directChildren, ...adoptedChildren];

      children.forEach((child) => {
        buildBlocks(child, depth + 1);
      });
    };

    buildBlocks(rootSpan, 0);
