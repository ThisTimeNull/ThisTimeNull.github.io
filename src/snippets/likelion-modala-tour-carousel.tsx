      <div className="swiper-wrapper">
        {
          data && data.map((representedTour, index) => {
            const selectedLocation = {
              latitude: representedTour.latitude,
              longitude: representedTour.longitude,
              title: representedTour.title
            }

            return (
              <Styled.Container className="swiper-slide container" backgroundColor={COLORS[index % 3]} key={index}>
                <Styled.Name isShort={representedTour.title.length <= 7}>{representedTour.title}</Styled.Name>
                <Styled.ImgBox src={`https://${representedTour.image}`} />
                {/* TODO: Link to property 수정 필요 */}
                <Styled.MapLink onClick={() => onClickHandler(selectedLocation)}>지도</Styled.MapLink>
              </Styled.Container>
            )
          })
        }
      </div>
