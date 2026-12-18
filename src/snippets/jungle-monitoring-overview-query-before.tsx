export default function OverviewSection({ serviceName }: OverviewSectionProps) {
  // Zustand store에서 시간 정보 가져오기
  const { startTime, endTime, interval } = useTimeRangeStore();

  // API 데이터 가져오기 (10초마다 폴링)
  const { data, isLoading, isError } = useQuery({
    queryKey: ['serviceMetrics', serviceName, startTime, endTime, interval],
    queryFn: () =>
      getServiceMetrics(serviceName, {
        from: startTime,
        to: endTime,
        interval: interval,
        environment: 'prod',
      }),
    refetchInterval: POLLING_INTERVAL,
  });
