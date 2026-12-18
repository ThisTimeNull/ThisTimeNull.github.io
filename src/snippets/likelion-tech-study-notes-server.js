// 아폴로 서버 설정
const server = new ApolloServer({ 
    typeDefs, 
    resolvers,
    context: () => {
        // context에 db models 추가
        return { models };
    }
});

// async/await를 사용하여 server.start() 호출
async function startApolloServer() {
    await server.start();
    // 아폴로 그래프QL 미들웨어를 적용하고 경로를 /api로 설정
    server.applyMiddleware({ app, path: '/api'});
