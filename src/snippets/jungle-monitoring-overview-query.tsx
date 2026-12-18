  // Chart selection and layout moved to `OverviewCharts` component
  // Zustand store에서 시간 정보 가져오기 (timeRange만 사용)
  const { timeRange, interval } = useTimeRangeStore();

  // API 데이터 가져오기 (10초마다 폴링, 매번 최신 시간 범위로 요청)
  const { data, isLoading, isError } = useQuery({
    queryKey: ['serviceMetrics', serviceName, timeRange, interval],
    queryFn: () => {
      // 폴링할 때마다 현재 시간 기준으로 시간 범위 재계산
      const { start_time, end_time } = convertTimeRangeToParams(timeRange);

      return getServiceMetrics(serviceName, {
        from: start_time,
        to: end_time,
        interval: interval,
      });
    },
    refetchInterval: POLLING_MAIN_INTERVAL,
    refetchIntervalInBackground: true, // 백그라운드에서도 갱신
    staleTime: 0, // 즉시 stale 상태로 만들어 항상 최신 데이터 요청
  });
