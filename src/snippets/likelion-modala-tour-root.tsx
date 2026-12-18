ReactDOM.createRoot(document.getElementById("root")!).render(
  <React.StrictMode>
    <BrowserRouter>
      <User>
        <Tour>
          <AnimatePresence>
            <Router />
            <BottomNavigationBar />
          </AnimatePresence>
        </Tour>
      </User>
    </BrowserRouter>
  </React.StrictMode>
);
