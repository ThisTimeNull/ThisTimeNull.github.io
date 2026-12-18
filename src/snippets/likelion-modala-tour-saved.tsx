  return (
    <div className="saved-places__container" style={{
      width: '100%',
      height: '100%'
    }}>
      {pageIndex === 'text' ? (
        <TextPlaces pagehandler={setPageIndex} datahandler={setDataIndex} data={state.data} />
      ) : (
        <MapPlaces pagehandler={setPageIndex} data={state.data[dataIndex]} />
      )}
    </div>
  );
