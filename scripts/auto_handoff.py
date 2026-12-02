import datetime, subprocess, sys, os
now = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
note = " ".join(sys.argv[1:]).strip() or "상태 동기화"
git_log = subprocess.getoutput("git log -n 8 --oneline")
spec = """========================================================================
[00_NEXT_CHAT_HANDOFF.txt] Sonic Mania iOS (RSDKv5U) + HyperMania 영구 인수인계서
* 이 파일은 수정/검증/커밋 시 자동 갱신되며 좌측 탐색기 최상단에 고정됩니다.
* 새 채팅방 시작 시 이 파일 내용을 그대로 보여주시면 100% 맥락이 즉시 이어집니다.
========================================================================

1. 절대 규칙 (영구 고정 - 위반 금지)
- 답변 언어 및 톤: 무조건 한국어만 사용, 군더더기 없는 명확한 실행 중심 안내, 사실 기반 100% 정직 보고.
- 아이패드 터미널 붙여넣기 한계 엄수 (최중요): 사용자는 아이패드(Chrome/Safari) GitHub Codespaces 사용 중(PC/Mac 없음).
  * 한 번에 붙여넣는 명령어 블록은 반드시 4줄 이하, 한 줄당 80자 이내로만 작성!
  * 터미널 출력은 10줄 이내로 요약해서 스크린샷 1장에 들어오게 출력할 것!
- Git 푸시 규칙: 수정 후 반드시 `python3 scripts/verify_push_gate.py` (18/18 ALL PASS) 통과 후 푸시.
  * `GITHUB_TOKEN` 환경변수가 403 에러를 유발하므로 푸시 전 `unset GITHUB_TOKEN` 필수:
    `git add -A && git commit -m "메시지"`
    `unset GITHUB_TOKEN && gh auth setup-git && git push`

2. 영구 고정된 시스템 & 포렌식 인프라 (절대 삭제·훼손 금지)
- 네이티브 정적 통합: RETRO_REVISION 3, RETRO_REV0U, RETRO_MOD_LOADER_VER 2, GAME_VERSION 6, MANIA_USE_PLUS 1.
- Omega v5.0 포렌식 엔진: hm_forensic.h, hm_forensic.c, scripts/verify_push_gate.py (18/18 체크) 및 실기 로그 SYSTEM_FORENSIC_AUDIT.txt.
- 필수 패치: Xbox One S 컨트롤러(apply_xbox_patch.py), Extra Slot Any v1.4.3, 개발자 메뉴 5대 치트(apply_cheats_patch.py), iOS 빌드(ios/iOS.cmake, build-ios.yml) + AVAudioSession MixWithOthers.
- 에셋 5종 실기 검증 완료: mod.ini, GameConfig.bin, HyperSparkle.bin, SuperFlicky.bin, Hyper.ogg.

3. 확정된 전체 게임 플레이 & 캐릭터 스펙 사양 (영구 고정)
- [변신 조작 - 전 캐릭터 공통, 0링 발동]:
  * 공중(!onGround) 그냥 Y: 일반 -> 슈퍼 변신 / 변신 중 -> 즉시 해제.
  * 공중(!onGround) 윗키(↑) + Y: 일반이든 슈퍼든 즉시 하이퍼 변신 (is_hyper = true).
  * currentSave == NULL이어도 Cheat 5 또는 일반 에메랄드 7개(0x7F)만 있으면 하이퍼 변신 100% 발동.
  * 지상(onGround) Y: 앙코르 캐릭터 교대 기능 유지.
- [전 캐릭터 하이퍼 능력치 업그레이드]:
  * 하이퍼 변신 시 기존 데이터값보다 한 단계 상향된 최상위 이동속도(topSpeed), 가속도(acceleration), 점프력(jumpStrength) 적용.
- [소닉 전용]:
  * 하이퍼 소닉: 무한 플래시 대시 연속 발동(can_dash 유지, 속도 0xA8000 이상) + 상향된 하이퍼 스펙.
- [테일즈 전용]:
  * 노멀·슈퍼·하이퍼 전 상태 비행 시간 무한 (피로도 타이머 리셋, 무제한 비행).
  * 하이퍼 테일즈: 테일즈 전용 슈퍼 플리키 10마리(SUPERFLICKY_COUNT = 10) 개별 작동 + 최소 딜레이 초고속 공격 (다른 캐릭터에게는 플리키 미적용).
- [매니아 모드 & 해금 조합(소닉&테일즈, 너클즈&테일즈, 에이미&테일즈 등) 동반 변신]:
  * 메인(SLOT_PLAYER1) 슈퍼/하이퍼 변신 및 해제 시 서폿(SLOT_PLAYER2)도 똑같이 동반 변신 및 해제.
  * 동반 변신된 서폿도 겉모습뿐 아니라 서폿 고유의 슈퍼/하이퍼 능력(서폿 테일즈의 플리키 10마리+무한비행, 서폿 소닉의 무한 플래시 대시 등)이 100% 실제 발현.
- [앙코르 모드 완벽 대응]:
  * 메인+서폿 동반 변신/해제 및 서폿 고유 능력 발현 동일 적용.
  * 지상 Y로 캐릭터 교대 시 메인/서폿 구분 없이 슈퍼/하이퍼 상태, 하이퍼 플래그, 고유 능력이 풀리지 않고 100% 유지.
"""
log_path = "00_NEXT_CHAT_HANDOFF.txt"
old_logs = ""
if os.path.exists(log_path):
    txt = open(log_path, encoding="utf-8").read()
    if "4. 실시간 누적 작업 로그" in txt:
        old_logs = txt.split("4. 실시간 누적 작업 로그 (자동 기록 - 삭제 금지)\n", 1)[1].split("\n5. 최근 Git 커밋 이력", 1)[0]
new_entry = f"- [{now}] {note}\n"
updated_logs = (new_entry + old_logs).strip()
full = f"{spec}\n4. 실시간 누적 작업 로그 (자동 기록 - 삭제 금지)\n{updated_logs}\n\n5. 최근 Git 커밋 이력 (자동 추출)\n{git_log}\n"
open(log_path, "w", encoding="utf-8").write(full)
print("HANDOFF_UPDATED:", now, "|", note)
