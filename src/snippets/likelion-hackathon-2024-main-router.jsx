function App() {
	return (
		<RecoilRoot>
			<Router>
				<Header />
				<Routes>
					<Route path="/" element={<MainPage />} />
					<Route path="register" element={<Register />} />
					<Route path="registerDetail" element={<RegisterDetail />} />
					<Route path="chat" element={<OpenChat />} />
					<Route path="mypage" element={<Mypage />} />
					<Route path="community" element={<Community />} />
					<Route path="community/:id" element={<PostDetail />} />
					<Route path="experts" element={<ExpertListPage />} />
					<Route
						path="login/oauth2/code/:corporate"
						element={<Redirection />}
					/>
				</Routes>
			</Router>
		</RecoilRoot>
	);
}
