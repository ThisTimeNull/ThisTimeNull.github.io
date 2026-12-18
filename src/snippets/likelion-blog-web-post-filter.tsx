                {
                    email === post.user.email && (
                        <More post={post} deleteFn={deletePost} key={post.id}/>
                    )
                }
            </Styled.PostContainer>
        )

        // 모든 글 vs 내 글
        return activeTab === "all" ? posts.map(post => <div key={post.id}>{template(post)}</div>) : posts.filter(post => post.user.email === email).map(post => <div key={post.id}>{template(post)}</div>);
