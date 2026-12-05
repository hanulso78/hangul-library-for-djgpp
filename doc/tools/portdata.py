"""
What the reference manual says differently for the DJGPP port.

See portedit.py for the meaning of EDITS, DROP and NOTES.  Tables written
here use lines of the form "| a | b |" (the first one is the head).  The
text keeps the tone of the original manual.
"""

HR = "□" * 64

# --- 출력 라이브러리 -------------------------------------------------------

OUT = [
    # 좌표 변환 함수: the example used a BGI function
    ("line", 'gprintfxy(x2px(2), y2py(3), "Here is [2, 3]");',
     '    hputspxy(x2px(2), y2py(3), "Here is [2, 3]");'),
    ("cut", "위의 예는 상대 텍스트 좌표 [2, 3]에 주어진 문자열을 출력한다. BGI",
     "함수를 사용해야만 한다.",
     "위의 예는 상대 텍스트 좌표 [2, 3]에 주어진 문자열을 출력한다. "
     "hputspxy 함수는 상대 그래픽 좌표를 취하므로 상대 텍스트 좌표를 상대 "
     "그래픽 좌표로 변환하기 위하여 x2px와 y2py 함수가 쓰였다. 물론 이 예는 "
     'hputsxy(2, 3, "Here is [2, 3]")와 똑같은 결과를 낸다.'),

    # hgetbank, hsetbank: BGI functions switch banks
    ("cutall", "참고로 BGI 함수들은 내부적으로 뱅크를 전환시키기는 하지만,",
     "하므로 사용자는 뱅크값 보존에 신경 쓸 필요가 없다.", ""),

    # hgetbankseg
    ("line", "│  HANHGC         │  0      │  0xb000", ""),
    ("line", "│  HANHGC         │  1      │  0xb800", ""),
    ("line", "│  HANCGA         │  0      │  0xb800", ""),
    ("cut", "뱅크 전환이 발생하는 그래픽 모드에서는 hgetbankseg가 현재 뱅크 세",
     "└─────────────────┴─────────────┴─────────────────┘",
     "뱅크 전환이 발생하는 그래픽 모드에서는 hgetbankseg가 현재 뱅크 "
     "세그먼트의 선두 세그먼트값을 반환한다. DJGPP 판은 VESA BIOS의 64K바이트 "
     "창(window)을 통해 뱅크를 전환하므로 그 값은 뱅크 번호에 상관없이 항상 "
     "0xa000이다."),
    ("line", "│  HANHGC           │  640× 400   │  2      │  31.25K", ""),
    ("line", "│  HANCGA           │  640× 200   │  2      │  15.625K", ""),
    ("line", "│  HANXMODE320X200  │  320× 200   │  256    │  62.5K", ""),
    ("cutfirst", "#include <dos.h>", "    ptr = MK_FP(hgetbankseg(), 0x0000);",
     "#include <go32.h>\n#include <sys/farptr.h>\n\n"
     "    unsigned long addr;\n\n"
     "    addr = hgetbankseg() * 16UL;\n"
     "    _farpokeb(_dos_ds, addr, 0x0f);"),
    ("rep", "위의 예는 ptr이 현재 뱅크 번지 공간의 선두 번지를 가리키게 한다.",
     "위의 예는 현재 뱅크 번지 공간의 첫 바이트에 0x0f를 쓴다. DJGPP 판은 "
     "32비트 보호 모드에서 동작하므로 MK_FP로 세그먼트 번지를 가리키는 "
     "포인터를 만들 수 없다. 그 대신 세그먼트값에 16을 곱한 선형 번지"
     "(linear address)를 도스 메모리 선택자 _dos_ds와 함께 _farpokeb, "
     "_farpeekb 등의 함수에 지정한다."),

    # hgetmaxcolor
    ("line", "│  HANHGC         │  640× 400 │  단색     │  0～1", ""),
    ("line", "│  HANCGA         │  640× 400 │  단색     │  0～1", ""),
    ("line", "│  HANXMODE...    │  ...      │  256색    │  0~255", ""),
    ("rep", "│  HANTRUE...LO   │  ...      │  32,768색",
     "│  HANTRUE...     │  ...      │  32,768색"),
    ("rep", "True-Color(HANTRUE...LO) 모드에서", "True-Color(HANTRUE...) 모드에서"),
    ("cut", "다음은 HGC일 때에는 흰색으로, 그 이외일 때에는 노란색으로 전경",
     "hsetcolor((hgetmaxcolor() == 1) ? 1 : HYELLOW);", ""),

    # hgetrgbpalette: graphics.h is not there
    ("cut", "16색에서는 colornum에 HLIGHTRED 대신 아래와 같이 graphics.h",
     "hgetrgbpalette(EGA_LIGHTRED, palette);",
     "16색에서는 colornum에 HLIGHTRED 대신 아래와 같이 그 색상 번호의 "
     "팔레트값인 0x3c를 지정해야 한다. 0x3c는 터보 C의 graphics.h에 "
     "EGA_LIGHTRED로 정의되어 있던 값이며, DJGPP 판에는 graphics.h가 없다.\n\n"
     "    hgetrgbpalette(0x3c, palette);"),
    ("repall", "위의 예는 hsetpalette나 setpalette 함수로", "위의 예는 hsetpalette 함수로"),

    # hgrapherrormsg, hgraphresult
    ("line", "│  ERR_BGINOTLINKED │  -12", ""),
    ("line", "│  ERR_BGINOTFOUND  │  -13", ""),
    ("rep", 'puterr("This program does not run in MDA or CGA!", 1);',
     'puterr("This program needs VGA!", 1);'),

    # himagesize
    ("line", "│  X 모드 │  8 + ((long)width + 3 * 2) / 4 * 4 * height", ""),
    ("cutfirst", "그래픽 화면을 저장하는 데 쓰이는 버퍼 메모리를 할당하기 위해서는",
     "원거리 포인터를 반환한다.",
     "그래픽 화면을 저장하는 데 쓰이는 버퍼 메모리는 malloc 함수로 "
     "할당한다. DJGPP 판은 32비트 평면 모델(flat model)이므로 원래의 "
     "한글 라이브에서처럼 메모리 모델에 따라 malloc과 farmalloc을 가려 "
     "쓸 필요가 없고, 64K바이트가 넘는 버퍼도 한 번에 할당할 수 있다. "
     "예를 들어 HANTRUE1024LO 모드의 한 화면은 2304K바이트나 되지만 "
     "DPMI 호스트가 허용하는 한도까지 얼마든지 할당받을 수 있다."),

    # hsetallcolormap
    ("cutall", "단색 HANHGC 모드에서는 16색을 표시할 수가 없기 때문에",
     "└─────────────┴─────────┘", ""),
    ("rep", "흰색이다.\n\n    inithanlib(FIXRESMODE, HANDETECT, DEFHANFONT, "
     "DEFENGFONT);\n    hsetallcolormap();\n\n위는 좀 특별한 예로서",
     "흰색이다.\n\n위는 좀 특별한 예로서"),
    ("cut", "위는 좀 특별한 예로서, HGC와 VGA를 완전", "    }", ""),

    # hsetbank
    ("cut", "한편, 뱅크 번호의 원래 의미는 VGA 메모리 자체 내의 절대 번지",
     "└─────────────────┴─────────────┴─────────────────┘",
     "한편, 한글 라이브에서 뱅크 번호(bank number)는 host 번지 공간"
     "(host address space), 즉 메인 메모리의 번지 공간에서 64K바이트 "
     "단위의 세그먼트에 해당하는 VGA 메모리 단위들의 일련 번호이다. 그리고 "
     "그 64K바이트 단위의 세그먼트를 편의상 뱅크 세그먼트라 부르기로 한다.\n"
     "원래의 한글 라이브는 128K바이트 단위로 뱅크를 전환하는 SVGA도 "
     "지원했지만, DJGPP 판은 SVGA칩을 직접 다루지 않고 VESA BIOS만을 "
     "쓰므로 뱅크 세그먼트는 항상 0xa000에서 시작하는 64K바이트이다. VESA "
     "BIOS의 뱅크 전환 단위(granularity)가 64K바이트보다 작으면 한글 "
     "라이브가 알아서 환산한다."),
    ("cut", "설정(전환)된 뱅크 세그먼트의 선두 세그먼트를 가리키는 원거리 포인",
     "할 수 있다.",
     "설정(전환)된 뱅크 세그먼트의 선두를 가리키는 포인터를 반환한다. 이 "
     "포인터로 VGA 메모리에 직접 접근(access)할 수 있다. 단, 선형 프레임 "
     "버퍼(linear frame buffer)를 쓰고 있거나, DPMI 호스트가 근거리 "
     "포인터(near pointer)를 허용하지 않으면(Windows NT 계열의 도스 창이 "
     "그렇다) NULL을 반환한다. 이 때에도 뱅크는 설정(전환)된다."),

    # hsetbkcolor, hsetcolor
    ("cutfirst", "HGC에서 0은 검은색, 그 이외의 값은 흰색으로 취급된다. 또한 모든",
     "번호 0의 팔레트를 변경하는 것을 의미하는 데 유의한다.", ""),
    ("cut", "HGC에서 0은 검은색, 그 이외의 값은 흰색으로 취급된다. 또한 모든",
     "함수로 변경된다.", ""),

    # hsetcolormap
    ("rep", "색상 번호 1에 대응하는 실제 색상은 그래픽 모드에 따라, 단색 모드\n"
     "에서는 흰색, 16색·256색 모드에서는 남색(BLUE),",
     "색상 번호 1에 대응하는 실제 색상은 그래픽 모드에 따라, 16색·256색 "
     "모드에서는 남색(BLUE),"),
    ("cut", "만약 value가 색상 번호의 최대값을 초과하면, 해당하는 표준 색",
     "한다.",
     "만약 value가 색상 번호의 최대값을 초과하면, 해당하는 표준 색상은 "
     "실제로 상위 비트가 절단(truncate)된 색상 번호에 대응된다. 예컨대 "
     "16색 모드에서 HYELLOW에 30을 지정하면, 실제로 HYELLOW는 비트 4 이상이 "
     "절단된 값인 14에 대응하는 색상, 다시 말해서 노란색을 지정한다."),
    ("cut", "    if (_graphmode == HANHGC) {", "상수들은 색상 번호를 지정하기 위해 쓰일 수 있다.",
     "    for (num = BLACK; num <= WHITE; num++)\n"
     "        hsetcolormap(num, WHITE - num);\n\n"
     "위의 예는 16색·256색 모드에서 표준 색상들을 색상 번호의 순서를 뒤집어 "
     "사상시킨다. 즉, 이후로 HBLACK은 흰색을, HWHITE는 검은색을 지정한다. "
     "표준 색상의 일련 번호 num을 지정하기 위해 텍스트 모드 호환 기본 "
     "색상인 enum COLORS형의 열거 상수를 사용했음에 유의한다. 그 열거 "
     "상수들은 색상 번호를 지정하기 위해 쓰일 수 있다."),

    # hsetoutputmode
    ("cut", "비디오 메모리에 데이터를 읽고 쓰는 방식의 차이로 인해, 단색",
     "의 없다.",
     "비디오 메모리에 데이터를 읽고 쓰는 방식의 차이로 인해, 16색 "
     "모드에서는 OVERLAP 방식에서 문자 출력 속도가 약간 빠르다. 그러나 "
     "256색 이상의 모드에서는 두 방식간에 속도 차이가 거의 없다."),

    # htextsize
    ("line", "│  X 모드             │  8 + ((long)width2", ""),
    ("cut", "그래픽 화면을 저장하는 데 쓰이는 버퍼 메모리를 할당하기 위해서는",
     "원거리 포인터를 반환한다.",
     "화면 영역을 저장하는 데 쓰이는 버퍼 메모리는 malloc 함수로 "
     "할당한다. DJGPP 판은 32비트 평면 모델(flat model)이므로 원래의 "
     "한글 라이브에서처럼 메모리 모델에 따라 malloc과 farmalloc을 가려 "
     "쓸 필요가 없고, 64K바이트가 넘는 버퍼도 한 번에 할당할 수 있다."),

    # hwindow...
    ("cut", "한글 라이브의 출력창은 BGI의 뷰포트(viewport)와 무관하다.",
     "출해 주어야 한다.", ""),

    # inithanlib: graphics modes
    ("cutto", "다음 표는 표준 비디오 어댑터(보드) VGA, EGA, HGC에서 설정",
     "매개 변수 initmode는 한글 라이브의 초기화 방식을 결정한다",
     "다음 표는 표준 비디오 어댑터 VGA에서 설정할 수 있는 그래픽 모드들을 "
     "나열한 것이다. DJGPP 판은 VGA 이상의 비디오 어댑터에서만 동작한다.\n"
     "| 해상도 | 색상수 | 그래픽 모드 | 비디오 어댑터 |\n"
     "| 320× 200 | 256색 | HANVGA320HI | VGA |\n"
     "| 640× 350 | 16색 | HANEGA | VGA |\n"
     "| 640× 400 | 16색 | HANVGA640X400 | VGA |\n"
     "| 640× 480 | 16색 | HANVGA | VGA |\n"
     "\n"
     "원래의 한글 라이브가 지원하던 HGC의 HANHGC 모드, CGA의 HANCGA "
     "모드와 X 모드(HANXMODE...)는 DJGPP 판에서 지원하지 않는다. 이들 "
     "모드를 지정하면 초기화가 실패하고 hgraphresult 함수는 "
     "ERR_NOTDETECTED를 반환한다.\n"
     "다음 표는 SVGA(Super VGA)에서 설정할 수 있는 그래픽 모드들을 "
     "나열한 것이다. DJGPP 판은 SVGA칩을 직접 다루지 않고 VESA BIOS(VBE)를 "
     "통해 그래픽 모드를 설정한다. 한글 라이브는 VESA BIOS가 알려 주는 "
     "모드들 중에서 해상도와 색상수가 일치하는 것을 찾아 설정하므로, 각 "
     "그래픽 모드의 지원 여부는 비디오 보드의 VESA BIOS에 따라 달라진다.\n"
     "| 해상도 | 색상수 | BPP | 그래픽 모드 |\n"
     "| 640× 400 | 256 | 8 | HANSVGA640X400HI |\n"
     "| 640× 480 | 256<br>32K<br>64K<br>16M<br>16M | 8<br>15<br>16<br>24<br>32"
     " | HANSVGA640HI<br>HANHICOL640LO<br>HANHICOL640HI<br>HANTRUE640LO"
     "<br>HANTRUE640HI |\n"
     "| 800× 600 | 16<br>256<br>32K<br>64K<br>16M<br>16M"
     " | 4<br>8<br>15<br>16<br>24<br>32"
     " | HANSVGA800LO<br>HANSVGA800HI<br>HANHICOL800LO<br>HANHICOL800HI"
     "<br>HANTRUE800LO<br>HANTRUE800HI |\n"
     "| 1024× 768 | 16<br>256<br>32K<br>64K<br>16M<br>16M"
     " | 4<br>8<br>15<br>16<br>24<br>32"
     " | HANSVGA1024LO<br>HANSVGA1024HI<br>HANHICOL1024LO<br>HANHICOL1024HI"
     "<br>HANTRUE1024LO<br>HANTRUE1024HI |\n"
     "| 1280× 1024 | 16<br>256<br>32K<br>64K<br>16M<br>16M"
     " | 4<br>8<br>15<br>16<br>24<br>32"
     " | HANSVGA1280LO<br>HANSVGA1280HI<br>HANHICOL1280LO<br>HANHICOL1280HI"
     "<br>HANTRUE1280LO<br>HANTRUE1280HI |\n"
     "\n"
     "표에서 BPP는 Bits Per Pixel, 32K는 32768(15BPP Hi-Color), 64K는 "
     "65536(16BPP Hi-Color), 16M은 16,777,216(24BPP 또는 32BPP "
     "True-Color)을 뜻한다. 24BPP와 32BPP의 True-Color 모드는 한 점이 각각 "
     "3바이트와 4바이트를 차지할 뿐 색상수는 같다. 비디오 보드에 둘 중 "
     "하나만 있으면 한글 라이브는 있는 쪽의 모드로 대신 동작한다.\n"
     "VESA BIOS가 2.0 이상이면 한글 라이브는 선형 프레임 버퍼(linear "
     "frame buffer)를 쓰고, 그렇지 않으면 64K바이트 창과 뱅크 전환을 쓴다. "
     "초기화하기 전에 외부 변수 _usevesalfb를 false로 설정하면 VESA BIOS가 "
     "2.0 이상이라도 뱅크 전환 방식을 쓴다.\n" + HR),
    ("cutto", "매개 변수 initmode는 한글 라이브의 초기화 방식을 결정한다",
     "그래픽 모드의 초기화와 별도로 한글 라이브를 제대로",
     "매개 변수 initmode는 한글 라이브의 초기화 방식을 결정한다. 각 초기화 "
     "방식마다 사용 가능한 그래픽 모드에 제한이 있고 그 나름대로의 특징이 "
     "있다. 간단히 말해서 초기화 방식은 그래픽 모드를 그 특징별로 분류해 "
     "놓은 것이라고 보아도 무방하다.\n"
     "매개 변수 initmode에 지정할 수 있는 값은 각 초기화 방식에 대응하는 "
     "매크로 상수이며, DJGPP 판에서 쓸 수 있는 것은 다음 표와 같다.\n"
     "| 매크로 상수 | 초 기 화   방 식 | 그래픽 모드 | 색상수 |\n"
     "| FIXRESMODE | 고정 해상도 방식(Fixed Resolution Mode) | HANVGA640X400 | 16 |\n"
     "| STDMODE | 표준 방식(Standard Mode) | HANEGA<br>HANVGA<br>HANVGA320HI | 16, 256 |\n"
     "| HIRESSTDMODE | 고해상도 표준 방식(High Resolution Standard Mode) | HANSVGA... | 16, 256 |\n"
     "| HICOLSTDMODE | Hi-Color 표준 방식(High Color Standard Mode) | HANHICOL... | 32K, 64K |\n"
     "| TRUESTDMODE | True-Color 표준 방식(True Color Standard Mode) | HANTRUE... | 16M |\n"
     "\n"
     "표에서 고해상도(Hi-Res)는 HANSVGA...로 시작하는 모드, 즉 800× 600 "
     "이상의 16색 모드들과 SVGA의 256색 모드들을 포함하므로 SVGA에서만 쓸 "
     "수 있다. Hi-Color 방식은 32K 및 64K색 모드들을 포함하므로 Hi-Color를 "
     "지원하는 SVGA에서만 쓸 수 있고, True-Color 방식은 16M색 모드들을 "
     "포함하므로 True-Color를 지원하는 SVGA에서만 쓸 수 있다.\n"
     "원래의 한글 라이브에 있던 BGI 방식(BGIMODE, HIRESBGIMODE, "
     "HICOLBGIMODE)과 X 모드 방식(XMODE)은 DJGPP 판에서 지원하지 않는다. "
     "DJGPP에는 터보 C의 BGI가 없기 때문이다. 이들 매크로 상수는 헤더에 "
     "남아 있지만 그에 해당하는 초기화 함수가 없으므로, 쓰면 링크할 때 "
     "오류가 난다.\n"
     "한편, 고정 해상도 방식과 표준 방식에서는 그래픽 모드로 HANDETECT를 "
     "지정할 수 있다. 그러면 한글 라이브는 시스템에 장착되어 있는 비디오 "
     "어댑터를 자동 검출(automatic detection)해 내고, VGA이면 다음 표의 "
     "모드를 선택한다. VGA가 아니면 초기화가 실패한다.\n"
     "| 초기화 방식 | 선택되는 모드 |\n"
     "| FIXRESMODE | HANVGA640X400 |\n"
     "| STDMODE | HANVGA |\n"
     "\n"
     "한글 라이브는 초기화하기 직전의 비디오 모드를 기억해 둔다. 나중에 "
     "한글 라이브가 종료되면, 즉 프로그램의 실행이 끝나면, 다시 그 비디오 "
     "모드로 되돌아간다. 원래의 한글 라이브는 HGC와 다른 비디오 어댑터를 "
     "함께 쓰는 이중 모니터(dual monitor)를 인식했지만, DJGPP 판은 HGC를 "
     "지원하지 않으므로 이중 모니터를 따로 다루지 않는다.\n" + HR),
    # inithanlib: cautions about BGI
    ("cutto", "BGI 방식으로 초기화할 때, 만약 어느 모듈에서 BGI 함수를 단 한 번",
     "inithanlib를 호출한 후에 반드시 hgraphresult 함수를 써서 한글", ""),
    # inithanlib: examples
    ("cut", "가장 기본적인 예로서, 고정 해상도 방식(Fix-Res Mode)으로 초기화",
     "를 확인하도록 한다.",
     "가장 기본적인 예로서, 고정 해상도 방식(Fix-Res Mode)으로 초기화하고 "
     "그래픽 모드는 자동 검출하도록 한다. DJGPP 판에서 그래픽 모드는 "
     "HANVGA640X400으로 정해지는데, 해상도가 640× 400으로 고정되어 있기 "
     "때문에 화면을 설계할 때 대단히 편리하다. 한영 글꼴로는 내정 글꼴을 "
     "등록한다.\n"
     "그래픽 모드를 자동 선택하도록 했더라도 VGA가 없으면 초기화가 실패하게 "
     "되므로, 가급적 hgraphresult 함수로 그 성공 여부를 확인하도록 한다."),
    ("cut", "표준 방식(Standard Mode)의 기본적인 사용 예로서, 그래픽 모드는",
     "지정해야 한다.",
     "표준 방식(Standard Mode)의 기본적인 사용 예로서, 그래픽 모드는 자동 "
     "검출되며 DJGPP 판에서는 HANVGA가 선택된다. 원래의 한글 라이브에서는 "
     "HANVGA, HANEGA, HANHGC 중에서 선택되어 세로(y 방향) 해상도가 480, "
     "350, 400으로 달라질 수 있었다. 지금도 HANEGA를 명시적으로 지정할 수 "
     "있으므로, 화면을 설계할 때 y 좌표가 유연하도록 하는 것이 좋다. 예를 "
     "들어 y 좌표의 최대값을 직접적인 수치로 지정하지 말고 hgetmaxy나 "
     "hgetmaxpy 함수 등을 써서 간접적으로 지정한다."),
    ("cutto", '#include "hanbgi.h"',
     "    inithanlib(STDMODE, HANVGA, DEFHANFONT, DEFENGFONT);", ""),
    ("cuttofirst", "    _page = 1;",
     "    inithanlib(FIXRESMODE, HANDETECT, HAN8GD1, ENGMD1);", ""),

    # mou_entry, mou_exit
    ("cut", "function) _hputpixel, _hclrscr 등등을 예로 들 수 있으며, 한글 라이",
     "우스 접속이 적절하게 처리된다.",
     "function) _hputpixel, _hclrscr 등등을 예로 들 수 있으며, 한글 라이브 "
     "함수가 아닌 다른 그래픽 라이브러리의 모든 출력 함수들이나 VGA 메모리에 "
     "직접 쓰는 사용자의 코드도 이에 해당한다."),
    ("cut", "해서, mou_entry와 mou_exit는 모든 한글 라이브의 출력 함수 및 BGI",
     "접속 함수들에서 내부적으로 호출되지만,",
     "해서, mou_entry와 mou_exit는 모든 한글 라이브의 출력 함수들에서 "
     "내부적으로 호출되지만, 그렇다고 마우스 라이브러리\\"),
    ("rep", "mou_BGIentry, mou_BGIexit, mou_exit,", "mou_exit,"),
    ("line", "meq_init(마우스), mou_BGIentry(BGI),",
     "모든 저수준 장치 구동 함수, meq_init(마우스), "),
    ("line", "mou_BGIexit(BGI), mou_entry, mou_hide(마우스),",
     "mou_entry, mou_hide(마우스), mou_init(마우스), "),

    # EGA palette numbers came from graphics.h
    ("repall", "graphics.h에 enum EGA_COLORS형",
     "터보 C의 graphics.h에 enum EGA_COLORS형"),
    ("rep", "graphics.h에 정의되어 있는 enum EGA_COLORS형",
     "터보 C의 graphics.h에 정의되어 있던 enum EGA_COLORS형"),
    ("cut", "16색에서는 colornum에 HYELLOW 대신 아래와 같이 graphics.h에",
     "hsetrgbpalette(EGA_YELLOW, palette);",
     "16색에서는 colornum에 HYELLOW 대신 아래와 같이 그 색상 번호의 "
     "팔레트값인 0x3e를 지정해야 한다. 0x3e는 터보 C의 graphics.h에 "
     "EGA_YELLOW로 정의되어 있던 값이며, DJGPP 판에는 graphics.h가 없다.\n\n"
     "    hsetrgbpalette(0x3e, palette);"),
    ("line", "hsetcolor(1);           ←  단색 모드(흰색으로 대치)", ""),
    ("line", "│  단색   │  8 + ((long)width + 7 * 2) / 8 * height", ""),
    ("line", "│  단색               │  8 + ((long)width2", ""),

    # _hanmode
    ("rep", '"HGC640x400");', '"EGA640x350");'),
    # _isstdmode
    ("cut", "현재의 초기화 방식이 표준 방식 중의 하나이면 true를, BGI 방식 중",
     "의 하나이면 false를 가진다.",
     "현재의 초기화 방식이 표준 방식 중의 하나이면 true를, BGI 방식 중의 "
     "하나이면 false를 가진다. DJGPP 판에는 BGI 방식이 없으므로 한글 "
     "라이브가 초기화된 후에는 항상 true이다."),
    # _page
    ("cut", "그래픽 모드를 초기화할 때 어느 그래픽 페이지를 사용할지를 지정한",
     "또는 1의 값이 의미를 가진다.",
     "그래픽 모드를 초기화할 때 어느 그래픽 페이지를 사용할지를 지정한다. "
     "그래픽 페이지는 HANEGA 모드에서만 지정할 수 있으며 0 또는 1의 값이 "
     "의미를 가진다. 원래의 한글 라이브에서는 HANHGC 모드에서도 지정할 수 "
     "있었다."),
    ("cut", "    _page = 1;", "다. 그 외의 다른 모드에서는 페이지 지정이 무시된다.",
     "    _page = 1;\n"
     "    inithanlib(STDMODE, HANEGA, DEFHANFONT, DEFENGFONT);\n\n"
     "HANEGA 모드에서 한글 라이브가 동작하도록 하는데, 이 때 페이지 1을 "
     "쓰도록 한다. HANEGA에서 페이지 1은 절대 번지로 0xa8000～0xaffff에 "
     "위치하는 메모리 영역이다. 그 외의 다른 모드에서는 페이지 지정이 "
     "무시된다."),

    # ALT...COLOR
    ("rep", "수는 16비트의 int형 색상값을 취하므로",
     "수는 int형 색상값을 16비트까지만 취하므로"),
    # H...
    ("cut", "HGC의 HANHGC 모드에서는 문자의 배경색 설정이 무시된다",
     "은 글자가 출력된다.", ""),
    # 기본 자료형
    ("rep", "2바이트의 bool형을 쓰기 곤란한 데 쓰인다.",
     "bool형(DJGPP 판에서는 4바이트)을 쓰기 곤란한 데 쓰인다."),
    ("cut", "한편, C에서 byte형과 hchar형은 unsigned char형으로 정의되는 반면",
     "고).",
     "한편, C에서 byte형과 hchar형은 unsigned char형으로 정의되는 반면에 "
     "문자열 상수는 char *형이다. 그래서 C에서 문자열 상수를 byte *형 "
     "변수나 hchar *형 변수에 대입하면 컴파일러 옵션 설정값에 따라 경고가 "
     "발생할 수 있다. 원래의 한글 라이브는 터보 C의 #pragma warn문으로 그 "
     "경고를 자동으로 Off시켰지만, DJGPP의 gcc에는 그런 방법이 없다. gcc에 "
     "-Wall 옵션을 주면 문자열 상수가 쓰이는 곳마다 “pointer targets "
     "differ in signedness” 경고가 발생하므로, 필요하면 "
     "-Wno-pointer-sign 옵션으로 그 경고를 Off로 설정한다."),
    ("cut", "그런데 볼랜드 C++에서 “Pre-compiled headers” 옵션을 사용할",
     "Off로 설정해 주어야 한다.", ""),
]

# --- 입력 라이브러리 -------------------------------------------------------

IN = [
    ("rep", "터보 C의 getch와", "conio.h의 getch와"),
    ("rep", "터보 C의 getch 함수는", "conio.h의 getch 함수는"),
    ("rep", 'puterr("This program runs ONLY in VGA or HGC!",',
     'puterr("This program runs ONLY in VGA!",'),
    ("rep", 'puterr("This program does not run in MDA, CGA or EGA!",',
     'puterr("This program needs VGA!",'),
    ("rep", "단, 이 예는 HANHGC\n를 제외한 모드에서만 의미가 있으며, ",
     "단, 이 예는 "),
    ("rep", "HANHGC를 제외한 모드에서 유용하게 쓸 수 있으\n므로 참고한다.",
     "유용하게 쓸 수 있으므로 참고한다."),
    ("cut", "버퍼를 할당하기 위해서는 표준적인 malloc(간혹 calloc) 함수를",
     "(near) 포인터이기 때문이다.",
     "버퍼를 할당하기 위해서는 표준적인 malloc(간혹 calloc) 함수를 쓴다."),
    ("cut", "커서 점멸 주기를 설정한다. 주기는 클럭 틱(clock tick) 단위이다. 1",
     "는 매크로 상수 CLK_TCK으로 정의되어 있다.",
     "커서 점멸 주기를 설정한다. 주기는 클럭 틱(clock tick) 단위이다. 1 "
     "클럭 틱은 약 0.055초(약 18.2Hz의 주파수)의 시간으로 환산할 수 있으며, "
     "그 근사적인 주파수값인 18.2는 매크로 상수 CLK_TCK으로 정의되어 있다. "
     "DJGPP의 clock 함수는 원래 초당 91번 증가하지만, 한글 라이브의 헤더를 "
     "포함하면 clock과 CLK_TCK은 터보 C와 같은 초당 18.2틱으로 맞추어진다."),
]

# --- 글꼴 라이브러리 -------------------------------------------------------

FONT = [
    ("rep", "가리키는 원거리 포인터(far pointer)를 의미한다.",
     "가리키는 포인터를 의미한다."),
    ("rep", "글꼴(원거리 배열)의", "글꼴(배열)의"),
    ("rep", "라이브러리 파일 hanfntsg.lib에", "라이브러리 파일 libhanla.a에"),
]

# --- 마우스 라이브러리 -----------------------------------------------------

MOUSE = [
    ("cut", "만약 HANHGC라면 단색 모드용의 마우스 커서를 지정하면 된다.",
     "meq_init(MOU_ARROWMONO);", ""),
    ("cutall", "마우스 커서가 화면에 표시되어 있더라도, 한글 라이브 함수들과",
     "BGI 함수들로 출력할 때",
     "마우스 커서가 화면에 표시되어 있더라도, 한글 라이브 함수들로 출력할 "
     "때 마우스 커서에 관련된 어떠한 조치도 필요치 "),
    ("line", "⑩ 마우스 이벤트 핸들러의 인터럽트 처리 루틴을 설치한다.",
     "⑩ 마우스 이벤트 핸들러의 인터럽트 처리 루틴(DJGPP 판에서는 DPMI "
     "리얼 모드 콜백)을 설치한다."),
    ("repall", "hanmoux.lib", "libhanla.a "),
    ("cut", "1 클럭 틱의 근사적인 주파수값인 18.2는 터보 C의 헤더 time.h",
     "hanmeq.h에도 정의되어 있다.",
     "1 클럭 틱의 근사적인 주파수값인 18.2는 매크로 상수 CLK_TCK으로 "
     "정의되어 있다. 이 CLK_TCK은 hanmeq.h에도 정의되어 있다. DJGPP의 "
     "clock 함수는 원래 초당 91번 증가하지만, 한글 라이브의 헤더를 포함하면 "
     "clock과 CLK_TCK은 터보 C와 같은 초당 18.2틱으로 맞추어진다."),
]

# --- 초기화·링크 라이브러리 ------------------------------------------------

DEV = [
    ("cut", "BGI 방식으로 변경할 때의 주의 사항은 inithanlib 설명의 주의",
     "를 참고한다.", ""),
    # LINK_...: the example first, so that the lines below are found once
    ("cutto", "프로그램이 HANHGC 모드에서 동작하고 텍스트 모드 모방(emulation)",
     "한 가지 예를 더 들어서, HANVGA 모드에서 풀다운 메뉴를 쓰는 프로그",
     "프로그램이 HANVGA640X400 모드에서 동작하고 텍스트 모드 모방"
     "(emulation) 수준의 화면 조작만 한다고 가정하자. 그러면 HANVGA640X400은 "
     "16색 모드이므로 링크시켜야 할 저수준 함수들의 접두어는 EGA_...이다. "
     "그리고 텍스트 모드 모방에 필요한 저수준 함수들은 문자 출력, 화면 "
     "소거, 화면 스크롤 함수들이다. 종합하면, 링크시켜야 할 저수준 함수들은 "
     "다음과 같다.\n\n"
     "    EGA_hputfont8x16, EGA_hputfont16x16\n"
     "    EGA_hclrscr, EGA_hscroll\n\n"
     "위의 함수들을 링크시키기 위해서는 다음과 같이 장치 연결기 함수들을 "
     "호출하면 된다. 호출 순서는 아무래도 상관없다.\n\n"
     "    LINK_EGA_hputfont8x16();\n"
     "    LINK_EGA_hputfont16x16();\n"
     "    LINK_EGA_hclrscr();\n"
     "    LINK_EGA_hscroll();\n"),
    ("cut", "800× 600× 256 해상도의 BGI 방식 HANSVGA800HI로 초기화하려면 다",
     "    SELECT_h...(AUTOSELECT);",
     "800× 600× 256 해상도의 HANSVGA800HI로 초기화하려면 다음과 같이 한다.\n\n"
     "    LINK_VGA_h...();  ←  필요한 저수준 함수들만 선택적으로 링크\n"
     "    LINK_SVGA_all();  ←  슈퍼 VGA 루틴을 모두 링크\n"
     "    inithan(HIRESSTDMODE, HANSVGA800HI, DEFHANFONT, DEFENGFONT);\n"
     "    SELECT_h...(AUTOSELECT);  ←  저수준 함수들의 선택"),
    # inithan example
    ("line", "    LINK_HGC_hputfont8x16();", ""),
    ("line", "    LINK_HGC_hputfont16x16();", ""),
    # LINK_...: syntax
    ("line", "void far LINK_CGA_all(void);", ""),
    ("line", "void far LINK_HGC_all(void);", ""),
    ("line", "void far LINK_XMD_all(void);", ""),
    ("line", "void far LINK_TRUECOL_all(void);",
     "void far LINK_TRUECOL_all(void);\nvoid far LINK_XTRUECOL_all(void);"),
    ("cut", "void far LINK_CGA_BGIdriver(void);",
     "void far LINK_TRC_SVGABGIdriver(void);", ""),
    # LINK_...: BGI drivers
    ("cutto", "LINK_..._BGIdriver 함수는 BGI 구동기를 링크시켜 주며, BGI 방식으",
     "저수준 함수의 링크와 별개로 슈퍼 VGA 모드를 쓰려면", ""),
    # LINK_...: devices
    ("cut", "음과 같다. 아래에서 HANDETECT의 경우에는 두 가지 저수준 함수를 모",
     "두 링크시켜 주어야 함에 유의한다.", "음과 같다."),
    ("cut", "① HGC·EGA·표준 VGA 모드", "∘  HANCGA:        LINK_CGA_...",
     "① 표준 VGA 모드\n\n"
     "∘  HANDETECT:     LINK_EGA_...\n"
     "∘  HANEGA:        LINK_EGA_...\n"
     "∘  HANVGA:        LINK_EGA_...\n"
     "∘  HANVGA320HI:   LINK_V32_...\n"
     "∘  HANVGA640X400: LINK_EGA_..."),
    ("cut", "∘  HANTRUE640LO: LINK_TRC_...", "∘  HANTRUE800LO: LINK_TRC_...",
     "∘  HANTRUE...LO: LINK_TRC_...  (24BPP)\n"
     "∘  HANTRUE...HI: LINK_XTR_...  (32BPP)"),
    ("cut", "⑤ X 모드", "∘  HANXMODE320X200: LINK_XMD_...", ""),
    ("line", "∘  16M색 모드:     LINK_TRUECOL_all();",
     "∘  16M색 모드:     LINK_TRUECOL_all();  (24BPP)\n"
     "                   LINK_XTRUECOL_all(); (32BPP)"),
    ("cut", "BGI 구동기와 마찬가지로 슈퍼 VGA 루틴도 사용자가 링크만 시켜 주",
     "면 된다.", "슈퍼 VGA 루틴은 사용자가 링크만 시켜 주면 된다."),
    ("rep", '"Fatal error: ... device not linked!"',
     '"Fatal error: Device not linked!"'),
    ("cut", "치명적인 오류가 발생한다. 이 때 ...은 HGC, EGA같은 장치 종류를 나",
     "타낸다.", "치명적인 오류가 발생한다."),
    # SELECT_...
    ("cutto", "│  매크로     │  선 택 되 는  장 치",
     "장치 선택기 중에서 특별히 SELECT_all 함수는",
     "| 매크로 | 선 택 되 는  장 치 |\n"
     "| AUTOSELECT | 설정되어 있는 그래픽 모드에 따라 자동 선택 |\n"
     "| EGAMODE | 뱅크 전환 없는 16색 장치를 선택 |\n"
     "| V32MODE | 뱅크 전환 없는 256색 장치를 선택 |\n"
     "| E1KMODE | 뱅크 전환 있는 16색 장치를 선택 |\n"
     "| VGAMODE | 뱅크 전환 있는 256색 장치를 선택 |\n"
     "| HICMODE | 32K·64K색 장치를 선택 |\n"
     "| TRCMODE | 16M색(24BPP) 장치를 선택 |\n"
     "| XTRMODE | 16M색(32BPP) 장치를 선택 |\n"),
    ("rep", "BGI 구동기와 슈퍼 VGA 관련 루틴을 링크해 주는 함수에 대응하",
     "슈퍼 VGA 관련 루틴을 링크해 주는 함수에 대응하"),
    # _hookclosehan
    ("rep", "은 터보 C의 종료 루틴에 의해 자동적으로 호출된다.",
     "은 atexit 함수로 등록된 종료 루틴에 의해 자동적으로 호출된다."),
]

EDITS = {"out": OUT, "in": IN, "font": FONT, "mouse": MOUSE, "dev": DEV}

DROP = {}

_HOOK = """\
DJGPP 판에서도 이 함수는 원래처럼 마우스 인터럽트 중에 호출될 수 있다. 마우스 구동기가 DPMI 리얼 모드 콜백을 거쳐 한글 라이브의 이벤트 핸들러를 부르기 때문이다. 그러므로 램상주 프로그램의 작성법에 따른 제약이 원래와 같이 적용된다. 다만 한글 라이브의 장치 구동 함수가 화면에 그리는 중이거나 마우스가 얼어 있을 때 일어난 이벤트는 큐에 보관되었다가 그 함수가 끝날 때, 다음 마우스 인터럽트 때, 또는 hl_idle()이 호출될 때 처리되므로, 이 함수가 주 프로그램 안에서 호출되기도 한다. _mouipolling을 true로 설정해서 폴링 방식으로 동작할 때에는 인터럽트 중에 호출되지 않는다."""

NOTES = {
    "out": {
        "hgetbankseg": "선형 프레임 버퍼를 쓰는 모드에서는 뱅크 전환이 일어나지 않으며, 화면 출력은 0xa000 세그먼트가 아닌 선형 프레임 버퍼를 통해 이루어진다. 그러므로 이 때 hgetbankseg가 반환하는 0xa000으로 화면에 접근하면 안 된다. 뱅크 전환 방식을 강제하려면 초기화하기 전에 _usevesalfb를 false로 설정한다.\nDJGPP 판의 True-Color 모드에는 한 점이 3바이트인 HANTRUE...LO 모드 외에 4바이트인 HANTRUE...HI 모드가 있다. 4바이트 모드의 비디오 메모리는 같은 해상도의 3바이트 모드보다 4/3배 크다.",
        "hsetbank": "선형 프레임 버퍼를 쓰는 모드에서는 뱅크 전환이 일어나지 않는다. hsetbank가 NULL을 반환하는 경우에도 VGA 메모리는 DJGPP의 _farpokeb, _farpeekb, movedata 등의 함수에 도스 메모리 선택자 _dos_ds와 선형 번지 0xa0000을 지정하여 접근할 수 있다.",
        "himagesize": "버퍼의 머리 부분 등 이미지 자료의 형식은 원래의 한글 라이브와 같다. 따라서 원래의 한글 라이브로 저장한 이미지 자료를 그대로 쓸 수 있다.",
        "inithanlib": "DJGPP 판에서 inithanlib의 사용법은 원래와 같다. 다만 지원하는 그래픽 모드와 초기화 방식이 VGA와 VESA BIOS의 SVGA 모드로 한정된다. 실행 파일은 32비트 보호 모드 프로그램이므로 실행하려면 DPMI 호스트(예컨대 CWSDPMI.EXE)가 필요하다.",
        "hrestorecrtmode": "DJGPP 판은 한글 라이브를 초기화할 때 atexit 함수로 closehan을 등록한다. 따라서 프로그램이 main 함수에서 복귀하거나 exit 함수로 끝나면 텍스트 모드로 자동 복귀한다.",
        "기본 자료형": "DJGPP 판에서 int형은 32비트이다. word형은 원래대로 16비트이고, longword형은 32비트이다. 파일이나 버퍼에 저장되는 자료의 형식(예컨대 hgetimage의 머리 부분)은 원래의 16비트 형식 그대로이다.",
        "error_t": "ERR_BGINOTLINKED와 ERR_BGINOTFOUND는 BGI 방식에 쓰이던 것으로 DJGPP 판에서는 발생하지 않는다. 지원하지 않는 그래픽 모드(HANHGC, HANCGA, HANXMODE...)나 VESA BIOS가 없는 SVGA 모드로 초기화하면 ERR_NOTDETECTED가 된다.",
        "__CPPARGS": "DJGPP에는 interrupt 함수형이 없으므로 위의 사용 예는 그대로 컴파일되지 않는다. 보호 모드에서 하드웨어 인터럽트를 가로채려면 DJGPP의 _go32_dpmi_get_protected_mode_interrupt_vector, _go32_dpmi_allocate_iret_wrapper, _go32_dpmi_set_protected_mode_interrupt_vector 등의 함수를 쓴다. 사용법은 DJGPP 판으로 옮긴 예제 ex_timer.c(타이머 인터럽트), hanterm.c, hanvt100.c, textterm.c(직렬 포트 인터럽트)를 참고한다. 인터럽트 처리 루틴이 쓰는 메모리는 _crt0_startup_flags에 _CRT0_FLAG_LOCK_MEMORY를 설정해서 잠가 둔다. __CPPARGS는 옛 소스와의 호환을 위해 남겨 둔 것이다.",
    },
    "mouse": {
        "mou_init": "DJGPP 판도 원래처럼 마우스 인터럽트 중에 마우스 커서를 그린다. 마우스 구동기에는 DPMI 리얼 모드 콜백을 이벤트 핸들러로 등록하고(마우스 함수 0Ch), 인터럽트 중에 페이지 폴트가 일어나지 않도록 프로그램의 모든 메모리를 잠근다. 이 때 _crt0_startup_flags에 _CRT0_FLAG_LOCK_MEMORY가 설정되므로 이후에 할당되는 메모리도 잠긴다.\n한글 라이브의 장치 구동 함수가 화면에 그리는 중에 일어난 이벤트는 큐에 보관되었다가 그 함수가 끝나면 처리된다. 따라서 한글 라이브 함수를 부르지 않는 자체적인 대기 루프에서도 마우스 커서는 저절로 움직인다.\nmou_init을 호출하기 전에 외부 변수 _mouipolling을 true로 설정하면 인터럽트를 쓰지 않고 마우스 구동기를 폴링(polling)한다. 리얼 모드 콜백을 할당할 수 없을 때에도 폴링 방식으로 동작한다. 이 때에는 한글 라이브가 글쇠 입력을 기다리거나 mou_get..., mou_is... 등으로 마우스 상태를 알아낼 때에만 마우스 커서가 움직이므로, 자체적인 대기 루프에서는 루프 안에서 hl_idle()을 호출해 준다.\n\n    _mouipolling = true;  ←  폴링 방식(DJGPP 판)\n    mou_init(MOU_ARROW);\n    ......\n    while (!done) {\n        hl_idle();  ←  마우스 커서를 움직이고 이벤트를 처리한다.\n        ......\n    }",
        "meq_init": "이벤트 큐도 원래처럼 마우스 인터럽트 중에 채워진다. 자세한 사항은 mou_init의 DJGPP 판 설명을 참고한다.",
        "meq_getclock": "한글 라이브가 화면에 그리는 중에 일어난 이벤트의 생성 시각은 그 출력이 끝나서 이벤트가 처리된 시각이다. 폴링 방식(_mouipolling)에서는 한글 라이브가 마우스 구동기를 폴링해서 그 이벤트를 알아낸 시각이다.",
        "_meqhookoverflow": _HOOK,
        "_mouhooklbtn": _HOOK,
        "_mouhookmove": _HOOK,
        "_mouhookrbtn": _HOOK,
    },
    "dev": {
        "LINK_...": "DJGPP 판도 장치 연결기와 장치 선택기의 인터페이스를 원래대로 유지한다. CGA, HGC, X 모드의 장치 연결기(LINK_CGA_..., LINK_HGC_..., LINK_XMD_...)는 옛 소스가 컴파일되도록 이름만 남아 있으며 아무 일도 하지 않는다. BGI 구동기를 링크시키는 LINK_..._BGIdriver 함수들은 없다. 슈퍼 VGA 루틴은 VESA BIOS를 쓰는 한 가지뿐이므로 LINK_SVGA_all 등은 실제로 아무 일도 하지 않지만, 원래대로 호출해 두어도 무방하다.",
        "closehan": "한글 라이브는 초기화될 때 atexit 함수로 closehan을 등록한다. 따라서 프로그램이 main 함수에서 복귀하거나 exit 함수로 끝나면 closehan이 자동으로 호출된다. 그러나 abort 함수로 끝나거나 처리되지 않은 예외(예컨대 널 포인터 참조로 생기는 SIGSEGV)로 중단되면 호출되지 않으므로 그래픽 모드인 채로 도스로 돌아간다. 이 때에는 도스 명령 MODE CO80 등으로 텍스트 모드를 되찾는다.",
    },
}
