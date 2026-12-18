function App() {
  return (
    <BrowserRouter>
      <div className="App">
        <Routes>
          <Route element={<Login />} path="/"></Route>
          <Route element={<Register />} path="/register"></Route>
          <Route element={<Main />} path="/main"></Route>
        </Routes>
      </div>
    </BrowserRouter>
  );
}
