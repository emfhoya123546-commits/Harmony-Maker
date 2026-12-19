# Harmony Maker (화음 쌓기 VST3)

화음 쌓기 웹 페이지를 Cubase 안에서 쓰는 윈도우용 VST3 플러그인이에요.

## 설치
1. [최신 릴리스](https://github.com/emfhoya123546-commits/Harmony-Maker/releases/latest)에서 `HarmonyMaker-Windows.zip`을 받아요.
2. 압축을 풀고 `Harmony Maker.vst3` 폴더를 `C:\Program Files\Common Files\VST3`에 넣어요.
3. Cubase를 다시 켜요. 플러그인 목록의 **Tools** 쪽에 `Harmony Maker`가 생겨요.

## 쓰는 법
1. 아무 트랙의 인서트에 `Harmony Maker`를 꽂고 창을 열어요. 소리는 그대로 통과해요.
2. Cubase의 멜로디 MIDI 파트를 창 아래 **멜로디 넣기** 칸으로 끌어다 놓아요.
3. 코드와 화음을 골라요. 사용법은 웹 페이지와 같아요.
4. 창 아래 분홍 **화음 MIDI 끌어가기** 칸을 잡고 Cubase로 끌어다 놓아요. 멜로디 파트와 같은 마디에 놓으면 박자가 맞아요.

작업 내용은 Cubase 프로젝트 안에 같이 저장돼요.

## 빌드
`plugin/` 폴더가 바뀌면 GitHub Actions가 윈도우용 VST3를 자동으로 빌드하고 릴리스에 올려요.
직접 빌드하려면 Visual Studio(C++ 데스크톱 개발)와 WebView2 NuGet 패키지가 필요해요 (`.github/workflows/build-plugin.yml` 참고).
