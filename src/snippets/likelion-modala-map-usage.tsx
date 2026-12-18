      <Carousel data={state.data} currentLocationHandler={setCurrentKakaoMapLocation} />
      <Styled.Container className="kakao-map container">
        <div
          className="texts-wrapper"
          style={{
            display: 'flex',
            justifyContent: 'space-between',
            alignItems: 'center',
            paddingBottom: '5px',
          }}
        >
          <Styled.Title>{currentKakaoMapLocation.title}</Styled.Title>
          <Styled.LocationDescription>위치를 못 찾았어요 🥲</Styled.LocationDescription>
        </div>
        <Kakaomap width="100%" height="200px" location={{
          latitude: Number(currentKakaoMapLocation.latitude),
          longitude: Number(currentKakaoMapLocation.longitude)
        }} />
      </Styled.Container>
