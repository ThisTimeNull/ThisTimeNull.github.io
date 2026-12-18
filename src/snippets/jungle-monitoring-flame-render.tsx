        {
          type: 'custom',
          renderItem: (params: any, api: any) => {
            const depth = api.value(1);
            const xStart = api.coord([api.value(0), 0])[0];
            const xEnd = api.coord([api.value(2), 0])[0];
            const y = depth * (blockHeight + 0);
            const width = Math.max(xEnd - xStart, 1);

            const rectShape = {
              x: xStart,
              y: y,
              width: width,
              height: blockHeight,
            };

            const dataItem = seriesData[params.dataIndex];
            if (!dataItem || !dataItem.spanData) {
              return {
                type: 'rect',
                shape: rectShape,
                style: api.style(),
              };
            }

            const spanData = dataItem.spanData;

            return {
              type: 'group',
              children: [
                {
                  type: 'rect',
                  shape: rectShape,
                  style: api.style(),
                },
                {
                  type: 'text',
                  style: {
                    x: xStart + width / 2,
                    y: y + blockHeight / 2,
                    text: spanData.name,
                    fill: '#000000',
                    fontSize: 12,
                    fontWeight: 700,
                    textAlign: 'center',
                    textVerticalAlign: 'middle',
                    overflow: 'truncate',
                    width: width - 8,
                  },
                },
              ],
            };
          },
