# 포트폴리오 사이트 작업 규칙

이 사이트를 고치며 사용자가 준 피드백을 모은 규칙입니다. 사실을 고르는 기준과 표현 기준은 `career/AGENTS.md`를 먼저 따르고, 이 파일은 사이트에만 해당하는 규칙을 더합니다. (2026-12-15 정리)

## 작업 방식

- 로컬 파일만 고칩니다. 빌드, 커밋, 푸시, 배포는 사용자가 하라고 할 때만 합니다.
- 사용자가 미리보기에서 요소를 골라 번호와 문장을 보내면, 그 문장을 한국어 규칙에 맞게 가볍게 다듬어 반영합니다. 단어를 바꾼 곳은 답변에서 알립니다.
- 같은 문구가 다른 페이지에도 있으면 함께 고치고, 고친 곳을 알립니다.
- 고친 뒤에는 개발 서버에서 페이지가 열리는지, 바뀐 문구가 나오는지 확인합니다.

## 페이지 구조

- 요약에서 세부로 단계를 나눕니다. 목록 페이지에는 한두 문장 요약만 두고, 문제와 접근은 프로젝트 페이지에, 코드는 기능별 하위 페이지에 둡니다. (2026-12-12 사용자 요청)

## 내용

- 위키와 사용자가 준 자료에 있는 사실만 씁니다. 그럴듯한 설명 문장을 덧붙이지 않습니다. 근거가 없으면 비워 두고 사용자에게 묻습니다.
- 사용자는 한 활동을 빠짐없이 기록하길 원합니다. 근거가 확인된 활동은 작아도 목록에 넣습니다.
- 수치를 계산해서 넣으면 무엇을 기준으로 셌는지 답변에서 알립니다. 예: 기여도는 커밋 수로 계산했습니다.
- 조회수는 메인 페이지에만 두고, 언제 기준인지 함께 적습니다.

## 표현

- 팀 이름이나 서비스 이름 같은 고유한 이름을 제목과 요약에 쓰지 않습니다. 무엇을 하는 활동인지로 쓰거나, 읽는 사람이 아는 행사 이름을 씁니다. 예: "모다라" 대신 "2024 관광데이터 활용 공모전", "팀 태워의 팀장" 대신 "팀장 역할을 맡아".
- 커뮤니티 카드와 메인 페이지는 그 조직이 어떤 곳인지 먼저 소개하고, 본인이 한 일을 뒤에 씁니다.
- 목록과 요약은 한두 문장으로 짧게 씁니다. 긴 목록과 화면 캡처는 넣지 않습니다.
- "반려"와 "사유" 대신 "거절"과 "코멘트"를 씁니다.
- "사용"이라는 뜻이면 "썼습니다" 대신 "사용했습니다"를 씁니다.
- 날짜는 `2024.03.18`처럼 씁니다. 제목에는 요일과 시각을 넣지 않습니다.

## 링크

- 외부 링크는 따로 한 줄로 두지 않고, 문장 안에 넣거나 `link-button` 알약 버튼으로 둡니다.
- 머리글의 링크 묶음(`nav`)도 `link-button`을 씁니다.
- 다른 사이트로 나가는 버튼에는 ↗ 표시를 붙이고, 메일 링크에는 붙이지 않습니다.
- 목록 페이지의 카드에는 저장소 버튼을 두지 않습니다. 저장소 링크는 하위 페이지에 둡니다.

## 개인 정보

- 팀원의 이름과 생년월일이 보이는 이미지는 흐리게 처리합니다.
- 발표 자료에 있는 본인 전화번호, SNS 계정, 사적인 이야기는 싣지 않습니다.
- 구독 ID 같은 계정 식별자가 보이는 로그와 화면은 싣지 않습니다.
- 사용자가 올리지 말라고 한 자료(MCT 인증서, 참가자 명찰 사진)는 싣지 않습니다.

## Development

When starting the dev server, use background mode:

```
astro dev --background
```

Manage the background server with `astro dev stop`, `astro dev status`, and `astro dev logs`.

## Documentation

Full documentation: https://docs.astro.build

Consult these guides before working on related tasks:

- [Adding pages, dynamic routes, or middleware](https://docs.astro.build/en/guides/routing/)
- [Working with Astro components](https://docs.astro.build/en/basics/astro-components/)
- [Using React, Vue, Svelte, or other framework components](https://docs.astro.build/en/guides/framework-components/)
- [Adding or managing content](https://docs.astro.build/en/guides/content-collections/)
- [Adding styles or using Tailwind](https://docs.astro.build/en/guides/styling/)
- [Supporting multiple languages](https://docs.astro.build/en/guides/internationalization/)
