  useEffect(() => {
    let ignore = false;
    const cacheKey = 'representedTour';

    async function fetchData() {
      if (ignore) return;
      setState(state => ({ ...state, status: 'pending' }));

      try {
        const response = await fetch(`${import.meta.env.VITE_BE_URL}/tour?is_represent=1&page=1`);
        const data = await response.json();
        cachedData(cacheKey, data);
        setState(state => ({
          ...state,
          status: 'fulfilled',
          data: data
        }));
      } catch (error) {
        setState(state => ({
          ...state,
          status: 'rejected',
          error: error instanceof Error ? error : new Error(String(error))
        }))
      }
    }
    // 만약 상태가 초기인 경우, tour데이터가 있는지 체크해보고, 상태를 갱신
    if (state.status === 'initial') {
      if (isDataValid(cacheKey)) {
        setState(state => ({
          ...state,
          status: 'fulfilled',
          data: cachedData(cacheKey),
        }));
      } else {
        fetchData();
      }
    }

    return () => {
      ignore = true;
    }
  }, [cachedData, isDataValid, state.status]);
