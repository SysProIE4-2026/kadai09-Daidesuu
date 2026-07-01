/*
 *  myenv.c : env コマンドのクローン
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#ifdef __linux__
#include "myputenv.h"
#endif
extern char **environ;

int main(int argc, char *argv[]) {
  for (int i = 1; i < argc; i++) {
    if (putenv(argv[i]) < 0) {
      if (execvp(argv[i], argv + i) < 0) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[i]);
        return 1;
      } else {
        return 0;
      }
    }
  }
  for (int i = 0; environ[i] != NULL; i++) {
    printf("%s\n", environ[i]);
  }
  return 0;
}

/* 実行例

・コンパイル結果
以下よりコンパイルに問題はない。
kadai09-Daidesuu on master [!] via C v21.0.0-clang
❯ make
cc -D_GNU_SOURCE -Wall -std=c99 -o myenv myenv.c myputenv.c


・環境変数が変更されるか確認する
以下よりdateの表示(言語)が変わっているため環境変数LC_TIMEが変更されていることがわかる
kadai09-Daidesuu on master [!] via C v21.0.0-clang
❯ ./myenv LC_TIME=C date
Tue Jun 30 21:31:58 JST 2026

kadai09-Daidesuu on master [!] via C v21.0.0-clang
❯ date
2026年 6月30日 火曜日 21時32分02秒 JST


・複数の環境変数が同時に変更できるか確認する
以下よりdateの表示(言語とタイムゾーン)が変わっているため環境変数LC_TIMEとTZが変更されていることがわかる
kadai09-Daidesuu on master [!] via C v21.0.0-clang
❯ ./myenv LC_TIME=C TZ=UTC date
Wed Jul  1 11:04:19 UTC 2026

kadai09-Daidesuu on master [!] via C v21.0.0-clang
❯ date
2026年 7月 1日 水曜日 20時04分23秒 JST



・引数付きのコマンド実行
以下よりprintenvの引数となるTESTを認識していることがわかる
kadai09-Daidesuu on master [!] via C v21.0.0-clang
❯ ./myenv TEST=1 printenv TEST
1



・エラー発生時(存在しないコマンド)
kadai09-Daidesuu on master [!] via C v21.0.0-clang
❯ ./myenv TEST=1 hoge
./myenv: hoge: No such file or directory




*/
