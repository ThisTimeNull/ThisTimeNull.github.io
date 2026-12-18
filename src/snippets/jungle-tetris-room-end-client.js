			function socketGameEnd() {
				socket.on('game:end', function(data) {
					const {status} = data
					if(status === 'waiting') {
						openModal(score, status, {})
					} else if(status === 'finished') {
						openModal(score, status, data)
					}
				})
				socket.emit('game:end', {
					room_id: room_id,
					score: score
				})
			}
