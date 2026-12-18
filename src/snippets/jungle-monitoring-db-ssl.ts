  constructor() {
    const connectionString = process.env.DATABASE_URL;
    if (!connectionString) throw new InternalServerErrorException('DATABASE_URL is not set');

    const enableSslEnv = (process.env.DB_ENABLE_SSL || '').toLowerCase() === 'true';
    const urlRequestsSsl = /sslmode= *require/i.test(connectionString);
    if (enableSslEnv || urlRequestsSsl) {
      this.logger.log('DB SSL is enabled; connecting to RDS using TLS (rejectUnauthorized=false)');
      this.pool = new Pool({ connectionString, ssl: { rejectUnauthorized: false } });
    } else {
      this.logger.log('DB SSL is disabled; connecting without SSL to RDS');
      this.pool = new Pool({ connectionString, ssl: false });
    }
  }
