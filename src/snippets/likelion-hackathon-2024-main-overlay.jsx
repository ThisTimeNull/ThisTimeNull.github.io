const customStyles = {
	overlay: {
		backgroundColor: "rgba(0, 0, 0, 0.5)", // 반투명 배경색
		backdropFilter: "blur(10px)", // 블러 효과
		zIndex: "999",
	},
	content: {
		width: "500px",
		height: "500px",
		padding: "75px",
		display: "flex",
		flexDirection: "column",
		justifyContent: "space-between",
		alignItems: "center",
		border: "1px solid var(--black)",
		borderRadius: "25px",
		boxShadow: "0px 4px 4px 0px rgba(0, 0, 0, 0.25)",
		top: "50%",
		left: "50%",
		right: "auto",
		bottom: "auto",
		marginRight: "-50%",
		transform: "translate(-50%, -50%)",
	},
};
