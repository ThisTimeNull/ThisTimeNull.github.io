  /**
   * Create a refresh session for a user and return the plaintext token and expiry.
   */
  async createSession(userId: string, expiresInSeconds = 60 * 60 * 24 * 30, ip?: string, userAgent?: string) {
    this.logger.log(`[SESSION] Creating session for user ${userId}`);
    const refreshToken = randomBytes(48).toString('hex');
    const hash = createHash('sha256').update(refreshToken).digest('hex');
    const expiresAt = new Date(Date.now() + expiresInSeconds * 1000);
    await this.prisma.session.create({
      data: { userId, refreshTokenHash: hash, expiresAt, ip: ip || null, userAgent: userAgent || null },
    });
    this.logger.log(`[SESSION] Successfully created session for user ${userId}, expires at: ${expiresAt}`);
    return { refreshToken, expiresAt };
  }

  /**
   * Validate a refresh token, revoke the existing session and issue a new one.
   */
  async refreshAccessToken(refreshToken: string) {
    const hash = createHash('sha256').update(refreshToken).digest('hex');
    const session = await this.prisma.session.findFirst({
      where: { refreshTokenHash: hash, revoked: false, expiresAt: { gt: new Date() } },
      include: { user: true },
    });

    if (!session) {
      throw new BadRequestException('Invalid or expired refresh token');
    }

    // Revoke old session
    await this.prisma.session.update({ where: { id: session.id }, data: { revoked: true } });

    // Create new session
    const { refreshToken: newToken, expiresAt } = await this.createSession(session.userId);
    return { user: session.user, refreshToken: newToken, expiresAt };
  }
