    useEffect(() => {
        if(getRole() === "GUEST") {
            setIsFirst(true);
        } else {
            setIsFirst(false);
        }
    }, []);
