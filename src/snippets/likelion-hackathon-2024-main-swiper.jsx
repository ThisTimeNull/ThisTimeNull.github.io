				{proData.length > 0 ? (
					<Swiper
						modules={[Pagination, Autoplay]}
						autoplay={{ delay: 3000, disableOnInteraction: false }}
						slidesPerView={3}
						pagination={{ clickable: true }}
						// scrollbar={{ draggable: true }}
						style={{
							width: "70%",
							height: "100%",
							margin: "0",
						}}
					>
						{proData.map((data, index) => (
							<SwiperSlide
								key={index}
								style={{
									display: "flex",
									justifyContent: "center",
									alignItems: "center",
								}}
							>
								<Slide proProfile={data} />
							</SwiperSlide>
						))}
					</Swiper>
				) : null}
