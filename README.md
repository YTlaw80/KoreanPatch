# Korean Patch

[English](#english) · [한국어](#한국어) · [Build / 빌드](#build-빌드) · [Translation sources / 번역 파일](#translation-sources)

**v1.2.1** · Geometry Dash **2.2091** · Geode **6.1.0** · By **ytlaw80**

## English

Korean Patch translates Geometry Dash menus, profiles, level information, editor controls and selected mod interfaces into Korean. It uses **Korean Text API** for text and includes Korean artwork for buttons and titles. Translation runs locally and leaves game files and level progress intact.

[Install](#install) · [Settings](#settings) · [Supported mods](#supported-mods) · [Eclipse](#eclipse-korean) · [Mega Hack](#mega-hack-korean) · [Troubleshooting](#troubleshooting) · [Credits](#credits)

### Install

**Required** · [Korean Text API](https://github.com/YTlaw80/KoreanText/releases/latest) (`ytlaw80.korean_text`)

**Platforms** · Windows x64, macOS 14+ on Apple silicon, iOS arm64, Android arm64-v8a and armeabi-v7a

1. Download [ytlaw80.korean_patch.geode](https://github.com/YTlaw80/KoreanPatch/releases/latest/download/ytlaw80.korean_patch.geode) and the required [Korean Text API](https://github.com/YTlaw80/KoreanText/releases/latest). Place both `.geode` files in Geode’s `mods` folder without extracting them. If you already have Korean Text API enabled, add only the patch.
2. Restart Geometry Dash. Open **Settings → Account**. If you’re signed in, look for **저장** (Save) and **불러오기** (Load). You can check the translation without pressing either button.
3. To change the font, open **Geode → Korean Text API → Settings → Korean Font → Choose**. Select an installed Korean font or import a TTF or OTF file, then press **Use → Apply**. Reopen the screen.

If you use Eclipse or Mega Hack, check the [language settings](#language-settings) before exiting the game or removing the patch.

### Settings

Open **Geode → Korean Patch → Settings**. Reopen the affected screen after changing a switch. Restart the game to refresh cached editor or GDDP artwork.

| Setting | Default | What it changes |
| --- | --- | --- |
| **Settings** | On | Options, video, audio, platformer controls, keybindings, parental controls, support and help |
| **Account** | On | Sign-in, cloud saves, account management, unlink warnings, profile, privacy, friends, messages and notifications |
| **Game Menus** | On | Main and creator menus, search, level details, achievements, icon unlocks, secret rooms, pause, results, editor pause menu and pixel titles |
| **Editor Triggers** | On | Fields, choices, easing, events and help in Edit Object. Trigger names stay in English. |
| **GDKP Artwork** | On | Korean buttons, daily reward chest, shops, shards, leaderboards, difficulty faces and editor tools. Requires **Game Menus**. |
| **GDKP Classic Labels** | Off | Original GDKP wording for selected titles, buttons and difficulties. Requires **GDKP Artwork**. |
| **GDKP Trigger Icons** | On | Trigger palette, placed triggers and toolbar images. Requires **GDKP Artwork** and **Editor Triggers**. Restart after changing it. |

<details>
<summary>Game features and translation coverage</summary>

- **Menus and search** · The main screen keeps its three original icons. Creator buttons include 대전 (Versus), 힘의 길 (Paths) and the disabled gray 지도 (The Map). The daily reward chest reads 일일보상 and the Daily level reads 데일리. My Levels and My Online Levels have Korean headings. Search covers level, player and song IDs and both states of the 2-Players filter.
- **Settings and accounts** · The patch covers 108 settings descriptions and variants, 188 keybinding actions, backup and sync errors, and both unlink warnings. Settings and popups retain outlines, gold gradients and highlights. Shortcuts stay unchanged. Search for actions by their English names.
- **Profiles and friends** · Profile posts, social links, friend search and sorting, requests, blocked and muted users, following, group invites, reports and notification filters use 485 controls and 67 dialogs. Tabs combine Korean captions and icons into one image. Known notifications update as results load.
- **Levels and results** · Lengths read 매우 짧음, 짧음, 보통, 긺, 매우 긺 and 플랫포머. Difficulty tiers use phonetic names. 노말 means Normal difficulty and 일반 모드 means Normal Mode. Level statistics retain colors, signs and time precision. The patch also covers timed level skips, practice, verification, sharing, quests, gauntlets, map packs and active Paths.
- **Achievements and secrets** · The official selector keeps level names and achievement conditions in English. The separate achievement list and notifications cover 156 official conditions and completion messages. Secret rooms include the Vault, Vault of Secrets, Chamber of Time, Basement, Wraith, Treasure Room and hidden shops. Hints preserve names, numbers and codes.
- **Editor** · The pause menu covers save, play, exit, export, auto-save, audio and object counts. The trigger dictionary covers 99 related screens, 710 controls and aliases, and 126 help entries. Move Time becomes 이동 시간. IDs, formulas and values like `-1.00` stay intact.
- **Artwork** · Pixel titles include the logo, New Best, Practice Complete, Daily, Weekly, Event, Featured, Top Lists, Map Packs, Paths, all ten individual paths and Vault. GDKP includes Level Complete, Shards of Power and the Treasure Room. It provides 287 frame mappings at SD, HD and UHD, including 15 creator buttons and 114 trigger keys sharing 113 image regions. Build, Edit and Delete keep their original icons.

</details>

### Supported mods

Geode is the loader. Install any other mods separately. All switches below are **On** by default. Versions indicate the interfaces used for translation. Platform support varies by mod.

| Mod | Setting | Coverage |
| --- | --- | --- |
| [Multi Profile](https://github.com/YTlaw80/MultiProfile) (`ytlaw80.multi_profile`) | **Multi Profile Korean** | Create, rename, select and reorder profiles, check restart status, restore or permanently delete profiles, and read help and error messages. |
| Release Radar 1.0.0 (`ytlaw80.release_radar`) | **Release Radar Korean** | Update list, compatibility checks, API limits, notifications, settings, installation warnings, errors and restart prompts |
| Geode Loader 6.1.0 (`geode.loader`) | **Geode Korean** | Browser, search, sorting, filter tags, checkboxes, installation, updates, download errors and loader settings |
| Globed 2.3.1 (`dankmeme.globed2`) | **Globed Korean** | Connection status, servers, lobby, rooms, voice chat, emotes, keybinds, settings and tooltips |
| QOLMod 3.0.0-beta.6 (`thesillydoggo.qolmod`) | **QOL Mod Korean** | Categories, search, favorites, module help, colors, themes, labels and shortcuts. Keep QOLMod in English. |
| VERSUS 1.1.1 (`tipp7.versus`) | **VERSUS Korean** | Lobby, cosmetics, public and custom rooms, duels, ranked play, spectating, replays, results and reports |
| Eclipse 1.10.2 (`eclipse.eclipse-menu`) | **Eclipse Korean** | Built-in menus, descriptions and dialogs. [Set up Korean](#eclipse-korean) |
| Mega Hack v9 (`absolllute.megahack`) | **Mega Hack Korean** | Geode settings and language selection. [Check the Mac requirements](#mega-hack-korean) for extra menu translations. |

**Release Radar** · Open **Geode → RR**. The patch keeps mod names, repository paths and version numbers intact. Reopen RR after changing **Release Radar Korean**. This setting works independently of **Geode Korean**.

**Multi Profile** · Open **Settings → Account → More → Multi Profiles**. Profile names and account names stay as entered. To change the menu language independently of the **Account** setting, toggle **Multi Profile Korean** and reopen **Account → More**. If the macOS input window does not open, paste the name into the profile field.

**VERSUS** preserves tier gradients, player names, room names, chat and timers. Room translations include hosting, rules, map pools, ready checks, quick chat and leaving. Season 2 ranked play covers cup selection, matchmaking, bans, scores, penalties, title unlocks and results.

#### Support for specific screens

| Mod | Supported elements | Required setting |
| --- | --- | --- |
| BetterInfo (`cvolton.betterinfo`) | Profile statistics, privacy fields and copy hint | `Account` |
| BetterInfo | List rewards, eligible list count, Go and Claim buttons | `Game Menus` |
| Death Tracker (`elohmrow.death_tracker`) | Deaths, sessions, progress and survival rates | `Game Menus` |
| EditorMusic (`undefined0.editormusic`) | Current song, loading, empty states and song info hint | `Game Menus` |
| Tinker (`alphalaneous.tinker`) | Editor pause button and low-detail mode (LDM) counts | `Game Menus` |
| BetterEdit (`hjfod.betteredit`) | LDM count in the object counter | `Game Menus` |
| GDDP – Demon Progression 1.1.21 (`minemaker0430.gddp_integration`) | Both creator button variants display **GDDP** | `Game Menus` and `GDKP Artwork` |

### Language settings

**Before removing the patch**, turn off the relevant switch below. Keep the patch and the affected mod enabled, exit the game normally and relaunch it to restore the previous settings. On mobile, changes also sync when Geode saves mod data.

#### Eclipse Korean

1. Leave **Eclipse Korean** on, exit normally and relaunch. Eclipse reads its dictionary before the patch loads.
2. In Eclipse, select **Interface → Language → Korean**.
3. If ImGui shows missing glyphs, use **Korean Text API → Eclipse Font → Link System Font**. In Eclipse, select **Interface → Reload Fonts**, then **KoreanText-System**. The Cocos interface uses a separate bitmap font.

The patch fills 97 gaps and revises nine entries in `languages/ko.lang.json`, covering 641 translatable strings in Eclipse 1.10.2. It leaves your language and font choices intact. Extension menus, theme and font names, and hardcoded choices such as Tabbed and Sidebar may remain in English.

Korean Patch keeps the prior dictionary in `eclipse-ko-state.json` in its save folder. It restores the file only if the generated copy is unchanged. If Eclipse refreshes its cache, exit normally and relaunch again.

#### Mega Hack Korean

With **Mega Hack Korean** on, exit normally and relaunch. The patch switches US or UK English to built-in Korean once. Other languages stay unchanged. It edits only the language field in `v9/hackpro.json` and records the previous locale in `megahack-ko-state.json`. Restoration preserves any language you selected later.

- **Extra translations** · On Apple silicon, Mega Hack 9.3.0 gets 27 missing and 19 revised entries in its 818-key dictionary at load time. Other dictionary versions keep their built-in translations. The original package stays intact.
- **Font** · For Mega Hack 9.3 on Apple silicon, enable **Mega Hack Font** in Korean Text API. Select a single-face TTF or OTF under **Korean Font**, then switch away from Korean and back or restart.
- **Manual import** · On supported desktops, generate `ko-KR.json` using the [developer instructions](#build-빌드), then choose **Miscellaneous → Load Language**.

### Troubleshooting

| Symptom | What to check |
| --- | --- |
| Korean text is missing | Enable Korean Text API and choose a font with Hangul glyphs. The patch bundles no font files. Image titles use fixed lettering. |
| Two labels overlap | Disable the older GDKP pack in Texture Loader and restart. Custom texture layouts can leave edges or be skipped. |
| Some text stays in English | New server messages, custom images and unmatched text can stay in English. Usernames, chat, posts, song and level names, mod descriptions and changelogs keep their original text. |
| Search misses a translated option | Use its original English name. Geode filter IDs and key names stay unchanged. |

**Customize icon unlocks** · The rules cover collection totals, level goals, shops, shards, Paths, list rewards, Steam exclusives and selected secret hints.

With **Game Menus** on, place a UTF-8 file named `icon-unlocks.txt` in Korean Patch’s Geode config folder. Copy just the lines you want from the [bundled rules](resources/ytlaw80.korean_patch/icon-unlocks.txt). Use one `English = Korean` pair per line and preserve placeholders such as `{n}` and `{level}`. The last matching rule wins. Reopen the icon popup to reload. Remove the local file to restore the defaults.

### Credits

- **bpforest** · Korean logo and UI artwork from GDKP v2.207.0 (`bpforest.gdkp`), adapted with permission and attribution.
- **Woowa Brothers** · BM Jua lettering from GDKP for creator buttons, editor captions and Shards of Power.
- **quiple** · [Galmuri11 Bold](https://github.com/quiple/galmuri) for rendered pixel titles.
- **Facebook, Inc.** · [fishhook and license](third_party/fishhook/LICENSE) for Mega Hack dictionary integration on macOS.

### License

The [ytlaw80 Noncommercial Derivatives License 1.0](LICENSE.txt) allows modification and redistribution with credit to **ytlaw80**. Include the license and copyright notices, identify changes and keep modified versions noncommercial unless the author gives permission. Third-party materials retain their own terms.

[Back to English](#english) · [한국어 안내](#한국어)

---

## 한국어

**한글 패치**는 Geometry Dash 2.2091의 게임 메뉴, 프로필, 레벨 정보, 편집기와 일부 모드 화면을 한국어로 표시합니다. 일반 문구에는 **Korean Text API**에서 고른 글꼴을 사용하고, 버튼과 타이틀에는 한글 이미지를 적용합니다. 번역은 기기에서 처리하며 게임 원본 파일과 진행도는 그대로 유지합니다.

[설치](#설치) · [설정](#설정) · [지원 모드](#지원-모드) · [Eclipse](#eclipse-한국어) · [Mega Hack](#mega-hack-한국어) · [문제 해결](#문제-해결) · [크레딧](#크레딧) · [빌드](#build-빌드) · [번역 파일](#번역-파일)

### 설치

**필수 모드** · [Korean Text API](https://github.com/YTlaw80/KoreanText/releases/latest) (`ytlaw80.korean_text`)

**지원 환경** · Windows x64, Apple Silicon Mac(macOS 14 이상), iOS arm64, Android arm64-v8a·armeabi-v7a

1. [ytlaw80.korean_patch.geode](https://github.com/YTlaw80/KoreanPatch/releases/latest/download/ytlaw80.korean_patch.geode)와 [Korean Text API](https://github.com/YTlaw80/KoreanText/releases/latest)를 내려받으세요. 두 `.geode` 파일을 압축을 풀지 않고 Geode의 `mods` 폴더에 넣으세요. Korean Text API를 이미 사용 중이라면 패치만 추가하세요.
2. 게임을 다시 시작하고 **설정 → 계정**을 여세요. 로그인 상태에서 **저장**, **불러오기**가 보이면 적용된 것입니다. 버튼을 누를 필요는 없습니다.
3. 글꼴은 **Geode → Korean Text API → 설정 → Korean Font → Choose**에서 바꿀 수 있습니다. 설치된 한글 글꼴을 고르거나 TTF·OTF 파일을 가져와 **Use → Apply**를 누른 뒤 해당 화면을 다시 여세요.

Eclipse나 Mega Hack을 사용한다면 게임을 종료하거나 패치를 제거하기 전에 [언어 설정](#언어-설정)을 확인하세요.

### 설정

**Geode → Korean Patch → 설정**에서 번역할 범위를 선택하세요. 설정을 바꾼 뒤에는 해당 화면을 다시 여세요. 편집기나 GDDP 버튼 이미지를 새로 불러오려면 게임을 다시 시작하세요.

| 설정 | 기본값 | 적용 범위 |
| --- | --- | --- |
| **Settings** | 켜짐 | 옵션, 화면, 오디오, 플랫포머 조작, 단축키, 보호자 설정, 고객 지원과 도움말 |
| **Account** | 켜짐 | 로그인, 클라우드 저장, 계정 관리와 연결 해제 경고, 프로필, 공개 범위, 친구, 메시지와 알림 |
| **Game Menus** | 켜짐 | 메인·제작 메뉴, 검색, 레벨 정보, 업적, 아이콘 획득 조건, 비밀 방, 일시정지, 결과, 편집기 ESC 메뉴와 픽셀 타이틀 |
| **Editor Triggers** | 켜짐 | 오브젝트 편집 창의 항목, 선택지, 이징, 이벤트와 도움말. 트리거 이름은 영어로 유지합니다. |
| **GDKP Artwork** | 켜짐 | 한글 버튼, 일일보상 상자, 상점, 조각, 순위표, 난이도 얼굴과 편집 도구. **Game Menus**가 필요합니다. |
| **GDKP Classic Labels** | 꺼짐 | 일부 제목, 버튼과 난이도에 기존 GDKP 표현을 사용합니다. **GDKP Artwork**가 필요합니다. |
| **GDKP Trigger Icons** | 켜짐 | 트리거 목록, 배치한 트리거와 도구 모음 이미지. **GDKP Artwork**와 **Editor Triggers**를 켠 뒤 게임을 다시 시작하세요. |

<details>
<summary>게임 기능과 세부 번역 범위 펼치기</summary>

- **메뉴와 검색** · 메인 화면의 아이콘 3개는 원래 모습을 유지합니다. 제작 메뉴에는 대전, 힘의 길, 비활성 상태인 회색 지도가 표시됩니다. 보상 상자는 ‘일일보상’, 데일리 레벨은 ‘데일리’로 구분합니다. 내 레벨과 내 온라인 레벨, 레벨·유저·곡 ID 검색, 2인 플레이 필터의 두 상태도 번역합니다.
- **설정과 계정** · 설정 설명과 문구 변형 108개, 단축키 동작 188개, 백업과 동기화 오류, 계정 연결 해제 경고 두 단계를 지원합니다. 설정과 팝업의 글자 테두리, 금색 그라데이션과 강조색을 유지합니다. 실제 키 조합은 그대로입니다. 동작을 검색할 때는 영어 이름을 입력하세요.
- **프로필과 친구** · 근황 올리기, 소셜 링크, 친구 검색과 정렬, 친구 요청, 차단·알림 끔·팔로잉 목록, 그룹 초대, 신고와 알림 필터 등 메뉴·상태 문구 485개와 팝업 67개를 지원합니다. 탭은 아이콘과 한글을 한 장의 이미지로 합칩니다. 알림을 불러오면 등록된 제목과 본문, 경과 시간과 개수를 표시합니다.
- **레벨과 결과** · 길이는 매우 짧음, 짧음, 보통, 긺, 매우 긺, 플랫포머로 표시합니다. 난이도는 음역하며 ‘노말’과 ‘일반 모드’를 구분합니다. 통계의 색상, 부호와 시간 정밀도를 유지합니다. 데일리·위클리·이벤트 건너뛰기, 연습, 레벨 인증과 공유, 퀘스트, 건틀릿, 맵 팩과 힘의 길 활성화 안내도 번역합니다.
- **업적과 비밀 방** · 공식 레벨 선택 화면의 레벨 이름과 업적 조건은 영어로 유지합니다. 별도 업적 목록과 알림에서는 공식 업적 조건과 달성 문구 156개를 번역합니다. 금고, 비밀 금고, 시간의 방, 지하실, 망령, 보물 방과 숨겨진 상점의 대화와 힌트에서 이름, 숫자 단서와 입력 코드는 유지합니다.
- **편집기** · ESC 메뉴의 저장, 플레이, 나가기, 내보내기, 자동 저장, 오디오와 오브젝트 수를 번역합니다. 트리거 관련 화면 99개, 별칭을 포함한 항목 710개와 도움말 126개를 지원합니다. Move Time은 ‘이동 시간’으로 표시하며 ID, 수식과 `-1.00` 같은 입력값은 그대로 둡니다.
- **한글 이미지** · 로고, 최고 기록, 연습 완료, 데일리, 위클리, 이벤트, 추천, 리스트, 맵 팩, 힘의 길과 개별 길 10개, 금고에 픽셀 타이틀을 적용합니다. 레벨 완료, 힘의 조각, 보물 방 등 GDKP 이미지 287개를 SD·HD·UHD에 맞췄습니다. 제작 버튼 15개를 지원하며 트리거 키 114개는 이미지 영역 113개를 공유합니다. 건설·편집·삭제의 원래 아이콘은 유지합니다.

</details>

### 지원 모드

Geode는 모드 로더입니다. 아래의 다른 모드는 원하는 것만 별도로 설치하세요. 아래 번역 옵션은 기본적으로 모두 켜져 있습니다. 표의 버전은 번역 기준이며 지원 플랫폼은 모드마다 다릅니다.

| 모드 | 설정 | 적용 범위 |
| --- | --- | --- |
| [Multi Profile](https://github.com/YTlaw80/MultiProfile) (`ytlaw80.multi_profile`) | **Multi Profile Korean** | 프로필 추가, 이름 변경, 선택, 순서 변경, 재시작 안내, 휴지통 복구와 영구 삭제, 도움말과 오류 메시지 |
| Release Radar 1.0.0 (`ytlaw80.release_radar`) | **Release Radar Korean** | 업데이트 목록, 호환성 검사, API 요청 한도, 알림, 설정, 설치 경고, 오류 및 재시작 안내 |
| Geode Loader 6.1.0 (`geode.loader`) | **Geode Korean** | 모드 목록, 검색, 정렬, 필터 태그와 체크박스, 설치, 업데이트, 다운로드 오류와 로더 설정 |
| Globed 2.3.1 (`dankmeme.globed2`) | **Globed Korean** | 접속 상태, 서버, 로비, 방, 음성 채팅, 감정 표현, 단축키, 설정과 툴팁 |
| QOLMod 3.0.0-beta.6 (`thesillydoggo.qolmod`) | **QOL Mod Korean** | 분류, 검색, 즐겨찾기, 기능 설명, 색상, 테마, 라벨과 단축키. QOLMod 언어는 영어로 두세요. |
| VERSUS 1.1.1 (`tipp7.versus`) | **VERSUS Korean** | 로비, 꾸미기, 공개 방과 커스텀 방, 결투, 랭크전, 관전, 리플레이, 결과와 신고 |
| Eclipse 1.10.2 (`eclipse.eclipse-menu`) | **Eclipse Korean** | 기본 메뉴, 설명과 팝업. [한국어 설정 방법](#eclipse-한국어) |
| Mega Hack v9 (`absolllute.megahack`) | **Mega Hack Korean** | Geode 설정과 언어 선택. 추가 메뉴 번역은 [Mac 지원 조건](#mega-hack-한국어)을 확인하세요. |

**Release Radar** · **Geode → RR**에서 확인하세요. 모드 이름, 저장소 경로와 버전 번호는 원문을 유지합니다. **Geode Korean**과 별개로 **Release Radar Korean**을 켜거나 끌 수 있습니다. 변경 후 RR 창을 다시 여세요.

**멀티 프로필** · **설정 → 계정 → 더 보기 → 멀티 프로필**에서 확인하세요. 프로필 이름과 계정명은 입력한 그대로 표시합니다. **Account**와 별개로 **Multi Profile Korean**을 켜거나 끌 수 있습니다. 설정을 바꾼 뒤 **계정 → 더 보기**를 다시 여세요. Mac에서 한글 입력 창이 열리지 않으면 프로필 이름 칸에 붙여넣으세요.

**VERSUS**는 티어별 그라데이션, 플레이어와 방 이름, 채팅 내용과 타이머를 유지합니다. 방장 메뉴, 규칙, 맵 목록, 준비 상태, 빠른 채팅과 나가기 확인을 번역합니다. 시즌 2 랭크전에서는 컵 선택, 매칭, 맵 제외, 점수, 페널티, 칭호 해금과 결과까지 지원합니다.

#### 특정 화면만 지원하는 모드

| 모드 | 지원 항목 | 필요한 설정 |
| --- | --- | --- |
| BetterInfo (`cvolton.betterinfo`) | 프로필 통계, 공개 범위와 복사 안내 | `Account` |
| BetterInfo | 리스트 보상, 보상받을 수 있는 리스트 수, 이동·받기 버튼 | `Game Menus` |
| Death Tracker (`elohmrow.death_tracker`) | 사망 횟수, 세션, 진행률과 생존율 | `Game Menus` |
| EditorMusic (`undefined0.editormusic`) | 현재 곡, 불러오는 중, 곡이 없을 때의 안내와 곡 정보 도움말 | `Game Menus` |
| Tinker (`alphalaneous.tinker`) | 편집기 ESC 메뉴 버튼과 저사양 모드(LDM) 수치 | `Game Menus` |
| BetterEdit (`hjfod.betteredit`) | 오브젝트 수 옆의 LDM 수치 | `Game Menus` |
| GDDP – Demon Progression 1.1.21 (`minemaker0430.gddp_integration`) | 제작 메뉴의 두 버튼 형태 모두 **GDDP**로 표시 | `Game Menus`와 `GDKP Artwork` |

### 언어 설정

**패치를 제거하기 전**에 아래에서 사용 중인 연동 옵션을 끄세요. 한글 패치와 해당 모드는 모두 켜 둔 상태에서 게임을 정상 종료한 뒤 다시 실행하세요. 아래 조건에 따라 이전 설정이 복원됩니다. 모바일에서는 Geode가 모드 데이터를 저장할 때도 변경 사항을 반영합니다.

#### Eclipse 한국어

1. **Eclipse Korean**을 켜고 게임을 정상 종료한 뒤 다시 실행하세요. Eclipse가 한글 패치보다 먼저 언어 파일을 읽기 때문입니다.
2. Eclipse에서 **Interface → Language → Korean**을 선택하세요.
3. ImGui에서 한글이 깨지면 **Korean Text API → Eclipse Font → Link System Font**를 누르세요. Eclipse에서 **Interface → Reload Fonts**를 실행한 뒤 **KoreanText-System**을 선택하세요. Cocos 화면은 별도의 비트맵 글꼴을 사용합니다.

Eclipse 1.10.2의 `languages/ko.lang.json`에서 빠진 97개와 기존 번역 9개를 보완해 번역 가능한 문구 641개를 지원합니다. 사용자가 선택한 언어와 글꼴은 유지합니다. 타 모드가 추가한 메뉴, 테마와 글꼴 이름, Tabbed·Sidebar처럼 코드에 직접 들어간 선택지는 영어로 남을 수 있습니다.

한글 패치 저장 폴더의 `eclipse-ko-state.json`에 기존 사전을 보관합니다. 패치가 만든 파일에 다른 수정이 없을 때만 복원합니다. Eclipse가 언어 캐시를 갱신했다면 게임을 정상 종료한 뒤 다시 실행하세요.

#### Mega Hack 한국어

**Mega Hack Korean**을 켜고 게임을 정상 종료한 뒤 다시 실행하세요. 기존 언어가 미국식·영국식 영어라면 내장 한국어로 한 번 전환합니다. 다른 언어는 유지합니다. `v9/hackpro.json`의 언어 값만 바꾸고 이전 언어 코드를 `megahack-ko-state.json`에 기록합니다. 이후 직접 선택한 다른 언어는 복원 시에도 유지합니다.

- **추가 번역** · Apple Silicon Mac의 Mega Hack 9.3.0에서 사전 818개 항목 중 누락된 27개와 기존 번역 19개를 불러올 때 보완합니다. 다른 버전의 사전과 원본 패키지는 그대로 유지합니다.
- **글꼴** · Apple Silicon Mac에서 Mega Hack 9.3을 사용한다면 Korean Text API의 **Mega Hack Font**를 켜세요. **Korean Font**에서 단일 글꼴이 들어 있는 TTF·OTF를 고른 뒤 언어를 한국어로 다시 전환하거나 게임을 재시작하세요.
- **수동 적용** · 언어 파일 불러오기를 지원하는 데스크톱에서는 [개발 안내](#build-빌드)에 따라 `ko-KR.json`을 만든 뒤 **기타 → 언어 불러오기**에서 선택하세요.

### 문제 해결

| 증상 | 확인할 내용 |
| --- | --- |
| 한글이 깨지거나 보이지 않아요 | Korean Text API를 켜고 한글을 지원하는 글꼴을 고르세요. 패치에는 글꼴 파일이 포함되지 않습니다. 이미지로 만든 제목은 글꼴 설정의 영향을 받지 않습니다. |
| 글씨가 겹쳐요 | Texture Loader에서 구버전 GDKP 팩을 끄고 게임을 다시 시작하세요. 다른 텍스처 팩의 배치에 따라 테두리가 남거나 일부 이미지가 적용되지 않을 수 있습니다. |
| 일부 문구가 영어로 남아요 | 새 서버 알림, 커스텀 이미지와 번역표에 없는 문구는 원문으로 표시될 수 있습니다. 닉네임, 채팅, 게시물, 곡·레벨 이름, 모드 설명과 변경 기록은 원문을 유지합니다. |
| 한글로 옵션을 검색해도 나오지 않아요 | 기존 영어 이름으로 검색하세요. Geode 필터 ID와 키 이름은 그대로 유지합니다. |

**아이콘 획득 조건 수정** · 수집 개수, 레벨 목표, 상점, 조각, 힘의 길, 리스트 보상, Steam 전용 조건과 일부 비밀 힌트를 지원합니다.

**Game Menus**를 켜고 한글 패치의 Geode 설정 폴더에 UTF-8 형식의 `icon-unlocks.txt`를 만드세요. [기본 번역표](resources/ytlaw80.korean_patch/icon-unlocks.txt)에서 바꿀 줄만 복사해 한 줄에 `영어 = 한국어` 형식으로 적으세요. `{n}`, `{level}` 같은 자리표시자는 유지하세요. 같은 원문은 마지막 줄을 사용합니다. 아이콘 창을 다시 열면 반영되고, 직접 만든 파일을 지우면 기본 번역으로 돌아갑니다.

### 크레딧

- **bpforest**님 · GDKP v2.207.0(`bpforest.gdkp`)의 한글 로고와 UI 이미지를 허락을 받아 수정해 사용했습니다.
- **우아한형제들** · GDKP에 사용된 배달의민족 주아체로 제작 버튼, 편집기와 힘의 조각 제목을 만들었습니다.
- **quiple**님 · [갈무리11 Bold](https://github.com/quiple/galmuri)로 픽셀 타이틀을 만들었습니다.
- **Facebook, Inc.** · Mac용 Mega Hack 사전 연동에 [fishhook](third_party/fishhook/LICENSE)을 사용합니다.

### 라이선스

[ytlaw80 Noncommercial Derivatives License 1.0](LICENSE.txt)에 따라 원저작자 **ytlaw80**을 밝히고 라이선스와 저작권 표시를 포함하면 수정 및 재배포할 수 있습니다. 수정본에는 변경 사항을 명시하고 비영리 조건을 유지해야 합니다. 수정본을 영리 목적으로 사용하려면 원저작자의 별도 허락이 필요합니다. 외부 저작물에는 각각의 이용 조건이 적용됩니다.

[한국어 처음으로](#한국어) · [English](#english)

---

## Build (빌드)

Run commands from the project root. Clone [Korean Text API](https://github.com/YTlaw80/KoreanText) into `../KoreanText` or set `KOREAN_TEXT_INCLUDE` to its `include` directory. GitHub’s source archives contain only Korean Patch.

프로젝트 루트에서 실행하세요. [Korean Text API](https://github.com/YTlaw80/KoreanText)를 `../KoreanText`에 복제하거나 `KOREAN_TEXT_INCLUDE`에 API의 `include` 폴더를 지정하세요. GitHub에서 자동으로 생성하는 소스 압축 파일에는 Korean Patch만 들어 있습니다.

| Requirement / 준비물 | Details / 세부 사항 |
| --- | --- |
| Toolchain / 도구 | CMake 3.25+, C++23, Geode SDK 6.1.0, Geometry Dash 2.2091 bindings |
| Korean Text API | `../KoreanText/include` or `KOREAN_TEXT_INCLUDE` → folder containing `KoreanText/API.hpp` / 헤더가 있는 상위 폴더 |
| macOS | `KOREAN_PATCH_DEPS`, `.deps` or `../KoreanText/.deps` → `sdk`, `bindings`, `cache`, `Codegen` |
| Windows x64 | Visual Studio C++, `GEODE_SDK`, `GEODE_BINDINGS_REPO_PATH` |
| All platforms from macOS / macOS에서 전체 빌드 | iOS SDK, Android NDK r29, Python 3, splat, clang++, Rust and lld-link. See [cross-win.py](tools/cross-win.py). |

| Target / 대상 | Command / 명령 | Output / 결과 |
| --- | --- | --- |
| macOS | `./build.sh mac` | `build/mac/ytlaw80.korean_patch.geode` |
| Windows PowerShell | `.\build-windows.ps1` | `build/native-win/ytlaw80.korean_patch.geode` |
| iOS and Android / 모바일 | `./build.sh mobile` | `build/mobile/ytlaw80.korean_patch.geode` |
| All platforms / 통합 | `./build.sh all` | `build/ytlaw80.korean_patch.geode` |
| Translation tests / 번역 테스트 | `ctest --test-dir build/mac --output-on-failure` | Run after the Mac build / Mac 빌드 후 실행 |

Apple binaries use ad hoc signing. Translation tests check screen matching, placeholders, line breaks, names, counts and fallback behavior without launching Geometry Dash.

Apple용 바이너리에는 임시 서명을 적용합니다. 번역 테스트는 게임을 실행하지 않고 화면별 문구, 자리표시자, 줄바꿈, 이름, 수치와 원문 유지 동작을 확인합니다.

<details>
<summary>Optional tools and integration tests / 선택 도구와 연동 테스트</summary>

**Artwork / 한글 이미지**

The PNGs are ready to package. To change pixel titles, edit [titles.hpp](src/titles.hpp) and run the first two commands. The last two commands import GDKP into a new folder. Copy the 15 resulting PNGs to `resources/ytlaw80.korean_patch/` before rebuilding. Use FreeType, libpng and local copies of the source assets.

기본 빌드에는 이미 만들어 둔 PNG를 사용합니다. 픽셀 타이틀을 바꾸려면 [titles.hpp](src/titles.hpp)를 수정하고 아래 첫 두 줄을 실행하세요. 마지막 두 줄은 GDKP를 새 폴더로 가져옵니다. 생성된 PNG 15개를 `resources/ytlaw80.korean_patch/`에 복사한 뒤 다시 빌드하세요. FreeType, libpng와 원본 자료가 필요합니다.

```sh
c++ -O3 -std=c++20 tools/render-titles.cpp $(pkg-config --cflags --libs freetype2 libpng) -o render-titles
./render-titles /path/to/Galmuri11-Bold.ttf

c++ -O3 -std=c++20 tools/import-gdkp.cpp $(pkg-config --cflags --libs libpng) -o import-gdkp
./import-gdkp /path/to/GDKP-v2.207.0 ./gdkp-output
```

**Mega Hack**

Run `python3 tools/megahack-language.py /path/to/Mega-Hack-Translate/langs ko-KR.json` with the [official language sources](https://github.com/absolllute/Mega-Hack-Translate). Import the result from **Miscellaneous → Load Language**.

[공식 번역 저장소](https://github.com/absolllute/Mega-Hack-Translate)의 `langs` 폴더를 위 명령에 지정한 뒤 **기타 → 언어 불러오기**에서 결과 파일을 선택하세요.

**Eclipse**

The standalone [Eclipse test](tests/eclipse.cpp) requires mat-json 4.1.0, an Eclipse 1.10.2 resource folder and a new scratch directory.

[Eclipse 연동 테스트](tests/eclipse.cpp)에는 mat-json 4.1.0, Eclipse 1.10.2 리소스 폴더와 새 임시 폴더가 필요합니다.

</details>

## Translation sources

### 번역 파일

These links point into the source ZIP or repository. Rebuild after editing compiled tables. Only local icon unlock overrides reload when you reopen the popup.

아래 링크는 소스 ZIP과 저장소의 파일 경로입니다. 번역표를 수정한 뒤에는 다시 빌드하세요. 개인용 아이콘 획득 조건 파일은 팝업을 다시 열면 적용됩니다.

| Area | 항목 | Files / 파일 |
| --- | --- | --- |
| Profiles, friends and notifications | 프로필, 친구, 알림 | [social-controls.inc](src/social-controls.inc), [social-dialogs.inc](src/social-dialogs.inc), [social.hpp](src/social.hpp) |
| Menus and popups | 기본 메뉴와 팝업 | [translations.hpp](src/translations.hpp), [popup-text.hpp](src/popup-text.hpp) |
| Settings | 설정과 단축키 | [settings-help.hpp](src/settings-help.hpp), [key-actions.hpp](src/key-actions.hpp) |
| Levels | 레벨 정보와 공식 업적 | [level-data.hpp](src/level-data.hpp), [official.hpp](src/official.hpp) |
| Collections | 리스트 보상과 힘의 길 | [collections.hpp](src/collections.hpp), [titles.hpp](src/titles.hpp) |
| Artwork | 한글 이미지 | [gdkp.hpp](src/gdkp.hpp), [gdkp-frames.inc](src/gdkp-frames.inc) |
| Secret rooms | 비밀 방과 대화 | [secret-rooms.inc](src/secret-rooms.inc) |
| Unlock rules | 아이콘 획득 조건 | [icon-unlocks.txt](resources/ytlaw80.korean_patch/icon-unlocks.txt) |
| Editor | 편집기와 트리거 | [editor-pause.hpp](src/editor-pause.hpp), [trigger-text.hpp](src/trigger-text.hpp), [triggers.hpp](src/triggers.hpp) |
| Release Radar | 업데이트 목록, 알림, 설정과 팝업 | [release-radar.hpp](src/release-radar.hpp), [release-radar-view.hpp](src/release-radar-view.hpp) |
| Multi Profile | 멀티 프로필 메뉴와 팝업 | [multi-profile.hpp](src/multi-profile.hpp) |
| Geode and Globed | 로더·Globed 메뉴와 툴팁 | [mod-ui.inc](src/mod-ui.inc), [globed-help.inc](src/globed-help.inc) |
| QOLMod | 설정과 설명 | [qol-strings.inc](src/qol-strings.inc) |
| VERSUS | 메뉴, 수치, 랭크전과 방 | [versus-strings.hpp](src/versus-strings.hpp), [versus-values.hpp](src/versus-values.hpp), [versus-ranked.hpp](src/versus-ranked.hpp), [versus-room.hpp](src/versus-room.hpp) |
| Eclipse | 사전 보완 | [eclipse-translations.hpp](src/eclipse-translations.hpp) |
| Mega Hack | 보완 문구와 수동 사전 생성 | [megahack-strings.inc](src/megahack-strings.inc), [megahack-language.py](tools/megahack-language.py) |

[English](#english) · [한국어](#한국어)
