export type Certificate = {
	title: string;
	issuer: string;
	period: string;
	slug?: string;
	href?: string;
	note?: string;
};

const birth = '생년월일은 흐리게 처리했습니다.';

export const allCertificates: Certificate[] = [
	{ title: 'Microsoft Certified: AI Business Professional (AB-730)', issuer: 'Microsoft', period: '2026.08', slug: 'ab-730' },
	{ title: 'Microsoft Certified Trainer', issuer: 'Microsoft', period: '2026.07', href: 'https://www.linkedin.com/posts/krsy0411_microsoftcertifiedtrainer-mct-share-7480676175992803328-oRje/' },
	{ title: 'Microsoft Certified: Azure Administrator Associate (AZ-104)', issuer: 'Microsoft', period: '2026.03', slug: 'az-104' },
	{ title: 'SQLD', issuer: '한국데이터산업진흥원', period: '2025.06', slug: 'sqld', note: birth },
	{ title: '리눅스마스터 2급', issuer: '한국정보통신진흥협회', period: '2025.01', slug: 'linux-master', note: birth },
	{ title: 'TOEIC Speaking AL (160)', issuer: 'ETS', period: '2024.12', slug: 'toeic-speaking', note: '수험번호와 생년월일은 흐리게 처리했고, 아래쪽 세부 점수표는 잘라 냈습니다.' },
	{ title: 'Microsoft Certified: Azure Data Fundamentals (DP-900)', issuer: 'Microsoft', period: '2024.11', slug: 'dp-900' },
	{ title: 'Microsoft Certified: Azure Fundamentals (AZ-900)', issuer: 'Microsoft', period: '2024.07', slug: 'az-900' },
	{ title: 'Microsoft Certified: Azure AI Fundamentals (AI-900)', issuer: 'Microsoft', period: '2024.05', slug: 'ai-900' },
];

export const certificates = allCertificates.filter(
	(c): c is Certificate & { slug: string } => Boolean(c.slug),
);
