export default function LoginModal({ isModalOpen, modalToggle }) {
	function kakaoLoginHandler() {
		window.location.href = KAKAO_LINK;
	}

	function naverLoginHandler() {
		window.location.href = NAVER_LINK;
	}

	return (
		<Modal
			style={customStyles}
			isOpen={isModalOpen}
			onRequestClose={modalToggle}
		>
			<p className="login__logo">MEETPRO</p>
			<div className="login__buttons__wrapper">
				<div className="login__button" onClick={kakaoLoginHandler}>
