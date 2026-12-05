
                   <<< 한라프로 3.0 예제 컴파일/링크 방법 >>>

                     Copyright (C) 1990, 1997 by Inkeon Lim
                               All rights reserved

o BC++ 3.x에서의 컴파일/링크 방법
  (1) 명령행(command line)용의 makebcc.bat를 사용
      * 이 방법은 하나의 .C 파일로 구성되어 있는 예제에 적합하다.
        예) ex_*.c, hello*.c, hanvt100.c
      * MAKE Version 3.6(BC++ 3.0에 포함) 이상을 준비한다.
      * MAKE가 있는 디렉토리가 도스 PATH에 등록되어 있는지 확인한다.
      * 만약 한라프로와 BC++이 설치되어 있는 디렉토리가 각각 C:\HLIB,
        C:\BORLANDC가 아니라면 아래와 같이 하여 도스 환경 변수를 설정해 준다.
        이 때 가능하면 autoexec.bat에 추가해 두는 것이 바람직하다.

        SET HLIB={HLIB 디렉토리의 완전한 경로명(드라이브명 포함)}
        SET BC={BC++ 디렉토리의 완전한 경로명(드라이브명 포함)}
        예)
        SET HLIB=D:\HLIB  <- D:\HLIB에 설치된 경우
        SET BC=C:\BC      <- C:\BC에 설치된 경우

      * 다음과 같이 makebcc.bat를 실행시킨다.

        makebcc 파일명[.C]

      * 파일명은 main 함수가 들어 있는 C 모듈이다.
        파일명의 확장자는 생략 가능하나, 표기하려면 대문자를 사용해야 한다.
        파일명에 아무개 문자('*', '?')를 쓸 수 있다. 예) ex_*
        파일명을 생략하면 makebcc의 사용법이 표시된다.
        예)
        makebcc ex_clrsc
        makebcc ex_clrsc.C  <- 확장자가 대문자임에 유의
        makebcc ex_cl*
        makebcc

  (2) 통합 개발 환경(IDE)용의 noname.prj를 사용
      * 이 방법은 여러 개의 모듈로 구성되어 있는 예제에 적합하다. 예) vpcx*.c
      * EXAMPLES\noname.prj를 적절한 파일명으로 복사한다. 예) vpcx.prj
      * bc.exe를 써서 복사된 기획 파일을 열고 각 모듈들을 등록한다.
      * 각종 옵션들을 적절하게 설정한다.
        예) 각종 디렉토리 설정, 메모리 모델 설정

o TC 2.0에서의 컴파일/링크 방법
  (1) 명령행용의 maketcc.bat를 사용
      * 이 방법은 하나의 .C 파일로 구성되어 있는 예제에 적합하다.
        예) ex_*.c, hello*.c, hanvt100.c
      * MAKE Version 3.6(BC++ 3.0에 포함) 이상을 준비한다.
      * MAKE가 있는 디렉토리가 도스 PATH에 등록되어 있는지 확인한다.
      * 만약 한라프로와 TC가 설치되어 있는 디렉토리가 각각 C:\HLIB, C:\TC가
        아니라면 아래와 같이 하여 도스 환경 변수를 설정해 준다. 이 때 가능하면
        autoexec.bat에 추가해 두는 것이 바람직하다.

        SET HLIB={HLIB 디렉토리의 완전한 경로명(드라이브명 포함)}
        SET TC={TC 2.0 디렉토리의 완전한 경로명(드라이브명 포함)}
        예)
        SET HLIB=D:\HLIB  <- D:\HLIB에 설치된 경우
        SET TC=C:\TURBOC  <- C:\TURBOC에 설치된 경우

      * 다음과 같이 maketcc.bat를 실행시킨다.

        maketcc 파일명[.C]

      * 사용법은 makebcc.bat와 동일하다.

  (2) 통합 개발 환경(IDE)용의 .PRJ 파일 사용
      * EXAMPLES에 있는 모든 .PRJ 파일들은 TC 2.0용이다(noname.prj 제외).
      * 각종 컴파일러 옵션들이 적절하게 설정되어 있는지 확인한다.
      * tc.exe를 써서 예제에 해당하는 .PRJ 파일을 열고 컴파일/링크한다.

o 메모리 모델 변경
  * 이상의 모든 컴파일/링크 방법에서 메모리 모델은 대형 모델로 내정되어 있다.
  * 다른 모델로 바꾸려면, 명령행에서 컴파일/링크할 경우에 make?cc.bat에 있는
    -DMODEL=l이라는 옵션에서 l을 아래와 같은 다른 기호로 바꿔 주면 된다.
    s: 소형(small) 모델
    c: 중소형(compact) 모델
    m: 중형(medium) 모델
    l: 대형(large) 모델
  * 통합 개발 환경에서 컴파일/링크할 경우에는 해당 컴파일러 옵션을 변경해 준다.

o 디버깅 정보(심벌 테이블) 제거
  * 디버깅 정보가 실행 파일에 포함되도록 내정되어 있다.
  * 디버깅 정보를 제거하려면, TDSTRIP 유틸리티를 이용하던가, 아니면
    make?cc.mak에서 tlink 옵션 중의 /v을 삭제한다.
  * 디버깅 정보를 제거하면 실행 파일의 크기를 대폭 감소시킬 수 있다.
