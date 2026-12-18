	const [proData, setProData] = useState([]);

	useEffect(() => {
		fetch("/cache/pro.json")
			.then((response) => {
				if (!response.ok) {
					throw new Error("네트워크 문제");
				}

				return response.json();
			})
			.then((cachingData) => {
				setProData((prev) => [...prev, ...cachingData]);
			})
			.catch((error) => {
				throw new Error(`데이터 fetching 실패 : ${error}`);
			});
	}, []);
