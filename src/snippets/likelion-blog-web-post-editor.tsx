            <Styled.PostFormInputWrapper data-color-mode={themeMode}>
                <h4 style={{display: "block", fontWeight: "500", marginBottom: "10px", marginTop:"20px"}}>내용</h4>
                {/* 여기 data-color-mode부분 민주님 다크(라이트)모드 훅 이용해서 바꿔야함 */}
                <div id="markdown-area" className="markdown-area" data-color-mode="light">
                    <MDEditor value={content} onChange={setContent} />
                </div>
            </Styled.PostFormInputWrapper>
