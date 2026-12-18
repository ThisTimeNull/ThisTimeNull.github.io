  // Enable CORS with credentials support
  app.enableCors({
    origin: process.env.NODE_ENV === 'production'
      ? 'https://jungle-panopticon.cloud'
      : ['http://localhost:3000', 'http://localhost:8080'],
    credentials: true,
    methods: ['GET', 'POST', 'PUT', 'PATCH', 'DELETE', 'OPTIONS'],
    allowedHeaders: ['Content-Type', 'Authorization'],
  });

